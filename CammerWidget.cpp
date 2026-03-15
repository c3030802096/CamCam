#include "CammerWidget.h"
#include "opencv2/highgui.hpp"
#include "qtimer.h"
#include "ui_cammerwidget.h"
#include "saveimagethread.h"
#include <chrono> // 用于计时
#include "detectionwidget.h"
#include <QSettings>

#define DEFAULT_SHOW_RATE (30) // 默认显示帧率 | defult display frequency
#define DEFAULT_ERROR_STRING ("N/A") //当某些数据无法获取或出错时，作为默认的错误提示文本
#define MAX_FRAME_STAT_NUM (50)  //最大帧统计数量
#define MIN_LEFT_LIST_NUM (2)  //列表最少剩余数量
#define MAX_STATISTIC_INTERVAL (5000000000) // List的更新时与最新一帧的时间最大间隔 |  The maximum time interval between the update of list and the latest frame

// 显示线程
// display thread  void* pUser接收线程数
static unsigned int __stdcall displayThread(void* pUser)
{
	CammerWidget* pCammerWidget = (CammerWidget*)pUser;
	if (!pCammerWidget)
	{
		printf("pCammerWidget is NULL!");
		return -1;
	}

	pCammerWidget->display();

	return 0;
}

CammerWidget::CammerWidget(QWidget* parent) :
	QWidget(parent)
	, ui(new Ui::CammerWidget)
	, m_currentCameraKey("")
	, m_devHandle(NULL)
	, m_nDisplayInterval(0)
	, m_nFirstFrameTime(0)
	, m_nLastFrameTime(0)
	, m_handler(NULL)
	, m_bNeedUpdate(true)
	, m_nTotalFrameCount(0)
	, m_isExitDisplayThread(false)
	, m_threadHandle(NULL)
	, m_nSizeSave(0)
{
	ui->setupUi(this);

    m_hWnd = (VR_HWND)this->winId();//返回winID原生窗口句柄 HWND->VR_HWND

	// 默认显示30帧
	// defult display 30 frames 
	setDisplayFPS(DEFAULT_SHOW_RATE);
	m_isFiveAngleDisplay = false;
	m_elapsedTimer.start();

    // 启动显示线程
    //_beginthreadex用于创建线程的函数
    // /*
    // 第 1 个参数 NULL：线程安全属性（默认使用进程的安全设置）。
    // *第 2 个参数 0：线程栈大小（0 表示使用默认大小）。
    // *第 3 个参数 displayThread：线程入口函数（即线程启动后执行的函数，之前分析过的 displayThread）。
    // *第 4 个参数 this：传递给线程函数的参数（这里是当前 CammerWidget 对象的指针，线程函数将通过它调用 display() 方法）。
    // *第 5 个参数 CREATE_SUSPENDED：线程创建后处于挂起状态（不立即执行，需手动启动）。
    // *第 6 个参数 NULL：用于接收线程 ID 的变量地址（这里不需要，传 NULL）。
    //


	m_threadHandle = (HANDLE)_beginthreadex(NULL,
		0,
		displayThread,
		this,
		CREATE_SUSPENDED,
		NULL);

	if (!m_threadHandle)
	{
		printf("Failed to create display thread!\n");
	}
	else
	{
        ResumeThread(m_threadHandle);//线程开始执行 displayThread 函数

		m_isExitDisplayThread = false;
	}

	InitializeCriticalSection(&m_saveImagelock);

    //detection线程
    //m_workerThread = std::thread(&CammerWidget::processQueue, this);

    // 定义配置文件路径
    QString iniFilePath = QCoreApplication::applicationDirPath() + "/config.ini";//返回当前执行程序的路径

    // 创建 QSettings 对象
    QSettings settings(iniFilePath, QSettings::IniFormat);//指定配置文件格式为 ini（Windows 常用的键值对配置格式，以分组和键值对组织）

    // 设置分组并提取字段值
    settings.beginGroup("fourimage");
    fourimgPath = settings.value("path").toString();
    settings.endGroup();


}

CammerWidget::~CammerWidget()
{

	m_isExitWorkerThread = true;
    if (m_workerThread.joinable())//检查线程是否可join
	{
        m_workerThread.join();  // 阻塞当前线程，等待处理队列的线程结束
	}

	// 关闭显示线程
	// close display thread
	m_isExitDisplayThread = true;
    WaitForSingleObject(m_threadHandle, INFINITE);// 等待显示线程结束
	CloseHandle(m_threadHandle);
	m_threadHandle = NULL;
    DeleteCriticalSection(&m_saveImagelock);//解锁
	delete ui;
}

// 取流回调函数
// get frame callback function
void CammerWidget::FrameCallback(IMV_Frame* pFrame, void* pUser)
{
	CammerWidget* pCammerWidget = (CammerWidget*)pUser;
	if (!pCammerWidget)
	{
		printf("pCammerWidget is NULL!");
		return;
	}

	CFrameInfo frameInfo;
	frameInfo.m_nWidth = (int)pFrame->frameInfo.width;
	frameInfo.m_nHeight = (int)pFrame->frameInfo.height;
	frameInfo.m_nBufferSize = (int)pFrame->frameInfo.size;
	frameInfo.m_nPaddingX = (int)pFrame->frameInfo.paddingX;
	frameInfo.m_nPaddingY = (int)pFrame->frameInfo.paddingY;
	frameInfo.m_ePixelType = pFrame->frameInfo.pixelFormat;
	frameInfo.m_pImageBuf = (unsigned char*)malloc(sizeof(unsigned char) * frameInfo.m_nBufferSize);
	frameInfo.m_nTimeStamp = pFrame->frameInfo.timeStamp;

	// 内存申请失败，直接返回
	// memory application failed, return directly
	if (frameInfo.m_pImageBuf != NULL)
	{
		memcpy(frameInfo.m_pImageBuf, pFrame->pData, frameInfo.m_nBufferSize);

		if (pCammerWidget->m_qDisplayFrameQueue.size() > 16)
		{
			CFrameInfo frameOld;
			if (pCammerWidget->m_qDisplayFrameQueue.get(frameOld))
			{
                free(frameOld.m_pImageBuf);//取出最早的帧
				frameOld.m_pImageBuf = NULL;
			}
		}

		pCammerWidget->m_qDisplayFrameQueue.push_back(frameInfo);
	}

    pCammerWidget->recvNewFrame(pFrame->frameInfo.size);//向 pCammerWidget 这个相机窗口对象发送 “新帧到达” 的通知，并传递当前新帧的数据大小
}


//设置自动曝光
bool CammerWidget::SetExposureAuto(uint64_t enumValue)
{
	int ret = IMV_OK;

	ret = IMV_SetEnumFeatureValue(m_devHandle, "ExposureAuto", enumValue);
	if (IMV_OK != ret)
	{
		printf("set ExposureAuto fail, ErrorCode[%d]\n", ret);
		return false;
	}

	return true;
}


// 设置曝光
// set exposeTime
bool CammerWidget::SetExposeTime(double dExposureTime)
{
	int ret = IMV_OK;

	ret = IMV_SetDoubleFeatureValue(m_devHandle, "ExposureTime", dExposureTime);
	if (IMV_OK != ret)
	{
		printf("set ExposureTime value = %0.2f fail, ErrorCode[%d]\n", dExposureTime, ret);
		return false;
	}

	return true;
}

// 设置增益
// set gain
bool CammerWidget::SetAdjustPlus(double dGainRaw)
{
	int ret = IMV_OK;

	ret = IMV_SetDoubleFeatureValue(m_devHandle, "GainRaw", dGainRaw);
	if (IMV_OK != ret)
	{
		printf("set GainRaw value = %0.2f fail, ErrorCode[%d]\n", dGainRaw, ret);
		return false;
	}

	return true;
}

// 打开相机
// open camera
bool CammerWidget::CameraOpen(void)
{
	int ret = IMV_OK;

	if (m_currentCameraKey.length() == 0)
	{
		printf("open camera fail. No camera.\n");
		return false;
	}

	if (m_devHandle)
	{
		printf("m_devHandle is already been create!\n");
		return false;
	}
    QByteArray cameraKeyArray = m_currentCameraKey.toLocal8Bit();//字符串转字节数组
    char* cameraKey = cameraKeyArray.data();//字节数组转 C 风格字符串（char*）
    //参数一：输出句柄  参数二：链接模式  参数三：相机唯一标识
	ret = IMV_CreateHandle(&m_devHandle, modeByCameraKey, (void*)cameraKey);
	if (IMV_OK != ret)
	{
		printf("create devHandle failed! cameraKey[%s], ErrorCode[%d]\n", cameraKey, ret);
		return false;
	}

	// 打开相机 
	// Open camera 
	ret = IMV_Open(m_devHandle);
	if (IMV_OK != ret)
	{
		printf("open camera failed! ErrorCode[%d]\n", ret);
		IMV_DestroyHandle(m_devHandle);
		m_devHandle = nullptr;
		return false;
	}

	return true;
}

// 关闭相机
// close camera
bool CammerWidget::CameraClose(void)
{
	int ret = IMV_OK;

	if (!m_devHandle)
	{
		printf("close camera fail. No camera.\n");
		return false;
	}

	if (false == IMV_IsOpen(m_devHandle))
	{
		printf("camera is already close.\n");
		return false;
	}

	ret = IMV_Close(m_devHandle);
	if (IMV_OK != ret)
	{
		printf("close camera failed! ErrorCode[%d]\n", ret);
		return false;
	}

	ret = IMV_DestroyHandle(m_devHandle);
	if (IMV_OK != ret)
	{
		printf("destroy devHandle failed! ErrorCode[%d]\n", ret);
		return false;
	}

	m_devHandle = NULL;

	return true;
}

// 开始采集
// start grabbing
bool CammerWidget::CameraStart()
{
	int ret = IMV_OK;

	if (IMV_IsGrabbing(m_devHandle))
	{
		printf("camera is already grebbing.\n");
		return false;
	}

	//注册帧数据回调函数
	ret = IMV_AttachGrabbing(m_devHandle, FrameCallback, this);
	if (IMV_OK != ret)
	{
		printf("Attach grabbing failed! ErrorCode[%d]\n", ret);
		return false;
	}

	ret = IMV_StartGrabbing(m_devHandle);
	if (IMV_OK != ret)
	{
		printf("start grabbing failed! ErrorCode[%d]\n", ret);
		return false;
	}

	return true;
}

// 停止采集
// stop grabbing
bool CammerWidget::CameraStop()
{
	int ret = IMV_OK;
	if (!IMV_IsGrabbing(m_devHandle))
	{
		printf("camera is already stop grebbing.\n");
		return false;
	}

	ret = IMV_StopGrabbing(m_devHandle);
	if (IMV_OK != ret)
	{
		printf("Stop grabbing failed! ErrorCode[%d]\n", ret);
		return false;
	}

	// 清空显示队列 
	// clear display queue
	CFrameInfo frameOld;
	while (m_qDisplayFrameQueue.get(frameOld))
	{
		free(frameOld.m_pImageBuf);
		frameOld.m_pImageBuf = NULL;
	}

	m_qDisplayFrameQueue.clear();

	return true;
}

// 切换采集方式、触发方式 （连续采集、外部触发、软件触发）
// Switch acquisition mode and triggering mode (continuous acquisition, external triggering and software triggering)
bool CammerWidget::CameraChangeTrig(ETrigType trigType)
{
	int ret = IMV_OK;

	if (trigContinous == trigType)
	{
		// 设置触发模式
		// set trigger mode
		ret = IMV_SetEnumFeatureSymbol(m_devHandle, "TriggerMode", "Off");
		if (IMV_OK != ret)
		{
			printf("set TriggerMode value = Off fail, ErrorCode[%d]\n", ret);
			return false;
		}
	}
	else if (trigSoftware == trigType)
	{
		// 设置触发器
		// set trigger
		ret = IMV_SetEnumFeatureSymbol(m_devHandle, "TriggerSelector", "FrameStart");
		if (IMV_OK != ret)
		{
			printf("set TriggerSelector value = FrameStart fail, ErrorCode[%d]\n", ret);
			return false;
		}

		// 设置触发模式
		// set trigger mode
		ret = IMV_SetEnumFeatureSymbol(m_devHandle, "TriggerMode", "On");
		if (IMV_OK != ret)
		{
			printf("set TriggerMode value = On fail, ErrorCode[%d]\n", ret);
			return false;
		}

		// 设置触发源为软触发
		// set triggerSource as software trigger
		ret = IMV_SetEnumFeatureSymbol(m_devHandle, "TriggerSource", "Software");
		if (IMV_OK != ret)
		{
			printf("set TriggerSource value = Software fail, ErrorCode[%d]\n", ret);
			return false;
		}
	}
	else if (trigLine == trigType)
	{
		// 设置触发器
		// set trigger
		ret = IMV_SetEnumFeatureSymbol(m_devHandle, "TriggerSelector", "FrameStart");
		if (IMV_OK != ret)
		{
			printf("set TriggerSelector value = FrameStart fail, ErrorCode[%d]\n", ret);
			return false;
		}

		// 设置触发模式
		// set trigger mode
		ret = IMV_SetEnumFeatureSymbol(m_devHandle, "TriggerMode", "On");
		if (IMV_OK != ret)
		{
			printf("set TriggerMode value = On fail, ErrorCode[%d]\n", ret);
			return false;
		}

		// 设置触发源为Line1触发
		// set trigggerSource as Line1 trigger 
		ret = IMV_SetEnumFeatureSymbol(m_devHandle, "TriggerSource", "Line1");
		if (IMV_OK != ret)
		{
			printf("set TriggerSource value = Line1 fail, ErrorCode[%d]\n", ret);
			return false;
		}
	}

	return true;
}

// 执行一次软触发
// execute one software trigger
bool CammerWidget::ExecuteSoftTrig(void)
{
	int ret = IMV_OK;

	ret = IMV_ExecuteCommandFeature(m_devHandle, "TriggerSoftware");
	if (IMV_OK != ret)
	{
		printf("ExecuteSoftTrig fail, ErrorCode[%d]\n", ret);
		return false;
	}

	printf("ExecuteSoftTrig success.\n");
	return true;
}

// 设置当前相机  
// set current camera
void CammerWidget::SetCamera(const QString& strKey)
{
	m_currentCameraKey = strKey;
}

// 显示
// diaplay
bool CammerWidget::ShowImage(unsigned char* pRgbFrameBuf, int nWidth, int nHeight, IMV_EPixelType nPixelFormat)
{
	if (NULL == pRgbFrameBuf ||
		nWidth == 0 ||
		nHeight == 0)
	{
		printf("%s image is invalid.\n");
		return false;
	}
    //如果渲染器尚未初始化
	if (NULL == m_handler)
	{
        // 调用自定义函数打开渲染器
		openRender(nWidth, nHeight);
        // 若打开失败（句柄仍为NULL）
		if (NULL == m_handler)
		{
			return false;
		}
	}

	uint32_t width = (uint32_t)nWidth;
	uint32_t height = (uint32_t)nHeight;
	if (m_params.nWidth != width || m_params.nHeight != height)
	{
        closeRender();// 关闭当前渲染器
        openRender(width, height);// 用新尺寸重新打开渲染器
	}

    VR_FRAME_S renderParam = { {0} };//初始化渲染参数结构体（清零）
    renderParam.data[0] = pRgbFrameBuf;// 图像像素数据的内存地址
    renderParam.stride[0] = nWidth;//图像的“步长”（一行像素的字节数，这里简化为宽度）
	renderParam.nWidth = nWidth;
	renderParam.nHeight = nHeight;
	if (nPixelFormat == gvspPixelMono8)
	{
        renderParam.format = VR_PIXEL_FMT_MONO8;// 灰度图格式
	}
	else
	{
        renderParam.format = VR_PIXEL_FMT_RGB24;// RGB彩色图格式
	}
    //调用底层库渲染图像
    if (VR_SUCCESS == VR_RenderFrame(m_handler, &renderParam, NULL))//渲染器负责 “怎么显示”（全局配置），而 renderParam 负责 “显示什么”
	{
		return true;
	}
	return false;
}

// 显示线程
// display thread
void CammerWidget::display()
{

    //m_isExitDisplayThread是否退出的标志
	while (!m_isExitDisplayThread)
	{
		CFrameInfo frameInfo;

		if (false == m_qDisplayFrameQueue.get(frameInfo))
		{
			Sleep(1);
			continue;
		}
		// 判断是否要显示。超过显示上限（30帧），就不做转码、显示处理
        //判断是否到了显示下一帧的时间
        if (!isTimeToDisplay())
		{
			// 释放内存
			// release memory
			free(frameInfo.m_pImageBuf);
			continue;
		}

		// mono8格式可不做转码，直接显示，其他格式需要经过转码才能显示
		// mono8 format can be displayed directly without transcoding. Other formats can be displayed only after transcoding
		if (gvspPixelMono8 == frameInfo.m_ePixelType)
		{
            // 在主线程中显示图像，并显示线程中发送显示信号，
            if (false == ShowImage(frameInfo.m_pImageBuf, (int)frameInfo.m_nWidth, (int)frameInfo.m_nHeight, frameInfo.m_ePixelType))
			{
				printf("_render.display failed.\n");
			}


			if (m_pDisplayWidget)
			{
				initializeBuffer(frameInfo, PL_TYPE_I0);  // 仅初始化，不保存
				m_pDisplayWidget->displayImage(PL_TYPE_I0, m_pRGBbuffer, m_nSizeSave, frameInfo.m_nWidth, frameInfo.m_nHeight, gvspPixelMono8);
			}

			if (m_pDisplayWidget)
			{
				initializeBuffer(frameInfo, PL_TYPE_I45);  // 仅初始化，不保存
				m_pDisplayWidget->displayImage(PL_TYPE_I45, m_pRGBbuffer, m_nSizeSave, frameInfo.m_nWidth, frameInfo.m_nHeight, gvspPixelMono8);
			}

			if (m_pDisplayWidget)
			{
				initializeBuffer(frameInfo, PL_TYPE_I90);  // 仅初始化，不保存
				m_pDisplayWidget->displayImage(PL_TYPE_I90, m_pRGBbuffer, m_nSizeSave, frameInfo.m_nWidth, frameInfo.m_nHeight, gvspPixelMono8);
			}

			if (m_pDisplayWidget)
			{
				initializeBuffer(frameInfo, PL_TYPE_I135);  // 仅初始化，不保存
				m_pDisplayWidget->displayImage(PL_TYPE_I135, m_pRGBbuffer, m_nSizeSave, frameInfo.m_nWidth, frameInfo.m_nHeight, gvspPixelMono8);
			}

			if (m_pDisplayWidget)
			{
				initializeBuffer(frameInfo, PL_TYPE_2x2);  // 仅初始化，不保存
				m_pDisplayWidget->displayImage(PL_TYPE_2x2, m_pRGBbuffer, m_nSizeSave, frameInfo.m_nWidth, frameInfo.m_nHeight, gvspPixelMono8);
			}
			// 释放内存
			// release memory
			free(frameInfo.m_pImageBuf);
		}
		else
		{
			// 转码
			unsigned char* pRGBbuffer = NULL;
			int nRgbBufferSize = 0;
			nRgbBufferSize = frameInfo.m_nWidth * frameInfo.m_nHeight * 3;
			pRGBbuffer = (unsigned char*)malloc(nRgbBufferSize);
			if (pRGBbuffer == NULL)
			{
				// 释放内存
				// release memory
				free(frameInfo.m_pImageBuf);
				printf("RGBbuffer malloc failed.\n");
				continue;
			}

			IMV_PixelConvertParam stPixelConvertParam;
			stPixelConvertParam.nWidth = frameInfo.m_nWidth;
			stPixelConvertParam.nHeight = frameInfo.m_nHeight;
			stPixelConvertParam.ePixelFormat = frameInfo.m_ePixelType;
			stPixelConvertParam.pSrcData = frameInfo.m_pImageBuf;
			stPixelConvertParam.nSrcDataLen = frameInfo.m_nBufferSize;
			stPixelConvertParam.nPaddingX = frameInfo.m_nPaddingX;
			stPixelConvertParam.nPaddingY = frameInfo.m_nPaddingY;
			stPixelConvertParam.eBayerDemosaic = demosaicNearestNeighbor;
			stPixelConvertParam.eDstPixelFormat = gvspPixelBGR8;
			stPixelConvertParam.pDstBuf = pRGBbuffer;
			stPixelConvertParam.nDstBufSize = nRgbBufferSize;

			int ret = IMV_PixelConvert(m_devHandle, &stPixelConvertParam);
			if (IMV_OK != ret)
			{
				// 释放内存
				// release memory
				printf("image convert to BGR failed! ErrorCode[%d]\n", ret);
				free(frameInfo.m_pImageBuf);
				free(pRGBbuffer);
				continue;
			}

			// 释放内存
			// release memory
			free(frameInfo.m_pImageBuf);

			// 显示
			// display
			if (false == ShowImage(pRGBbuffer, stPixelConvertParam.nWidth, stPixelConvertParam.nHeight, stPixelConvertParam.eDstPixelFormat))
			{
				printf("_render.display failed.");
			}
			free(pRGBbuffer);
		}
	}
}


bool CammerWidget::isTimeToDisplay()
{
	m_mxTime.lock();

    // 不显示
	if (m_nDisplayInterval <= 0)
	{
		m_mxTime.unlock();
        return false;//间隔无效，返回“不显示”
	}

	// 第一帧必须显示
	// the frist frame must be displayed
	if (m_nFirstFrameTime == 0 || m_nLastFrameTime == 0)
	{
        m_nFirstFrameTime = m_elapsedTimer.nsecsElapsed(); // 记录第一帧的时间戳，（自启动后累计的纳秒数）
        m_nLastFrameTime = m_nFirstFrameTime;// 最后一帧时间初始化为第一帧时间

		m_mxTime.unlock();
		return true;
	}

	// 当前帧和上一帧的间隔如果大于显示间隔就显示
    uint64_t nCurTimeTmp = m_elapsedTimer.nsecsElapsed();
	uint64_t nAcquisitionInterval = nCurTimeTmp - m_nLastFrameTime;
	if (nAcquisitionInterval > m_nDisplayInterval)
	{
		m_nLastFrameTime = nCurTimeTmp;
		m_mxTime.unlock();
		return true;
	}

	// 当前帧相对于第一帧的时间间隔
    uint64_t nPre = (m_nLastFrameTime - m_nFirstFrameTime) % m_nDisplayInterval;
	if (nPre + nAcquisitionInterval > m_nDisplayInterval)
	{
		m_nLastFrameTime = nCurTimeTmp;
		m_mxTime.unlock();
		return true;
	}

	m_mxTime.unlock();
	return false;
}

// 设置显示频率
// set display frequency
void CammerWidget::setDisplayFPS(int nFPS)
{
	m_mxTime.lock();
	if (nFPS > 0)
	{
		m_nDisplayInterval = 1000 * 1000 * 1000.0 / nFPS;
	}
	else
	{
		m_nDisplayInterval = 0;
	}
	m_mxTime.unlock();
}

// 窗口关闭响应函数
// window close response function
void CammerWidget::closeEvent(QCloseEvent* event)
{
	IMV_DestroyHandle(m_devHandle);
	m_devHandle = NULL;
}

// 状态栏统计信息 开始
// Status bar statistics begin
void CammerWidget::resetStatistic()
{
	QMutexLocker locker(&m_mxStatistic);
	m_nTotalFrameCount = 0;
    m_listFrameStatInfo.clear();//m_listFrameStatInfo，存储帧统计信息（每帧的大小、时间戳）的列表
    m_bNeedUpdate = true;//统计数据已重置，需要刷新显示
}
QString CammerWidget::getStatistic()
{
	if (m_mxStatistic.tryLock(30))
	{
		if (m_bNeedUpdate)
		{
			updateStatistic();
		}

		m_mxStatistic.unlock();
		return m_strStatistic;
	}
	return "";
}
void CammerWidget::updateStatistic()
{
    size_t nFrameCount = m_listFrameStatInfo.size();// 获取帧统计信息列表的长度（当前缓存的帧数）
    QString strFPS = DEFAULT_ERROR_STRING;// 初始化FPS字符串为默认错误值
    QString strSpeed = DEFAULT_ERROR_STRING; // 初始化速度字符串为默认错误值

	if (nFrameCount > 1)
	{
		quint64 nTotalSize = 0;
		FrameList::const_iterator it = m_listFrameStatInfo.begin();

		if (m_listFrameStatInfo.size() == 2)
		{
			nTotalSize = m_listFrameStatInfo.back().m_nFrameSize;
		}
		else
		{
			for (++it; it != m_listFrameStatInfo.end(); ++it)
			{
				nTotalSize += it->m_nFrameSize;
			}
		}

		const FrameStatInfo& first = m_listFrameStatInfo.front();
		const FrameStatInfo& last = m_listFrameStatInfo.back();

		qint64 nsecs = last.m_nPassTime - first.m_nPassTime;

		if (nsecs > 0)
		{
			double dFPS = (nFrameCount - 1) * ((double)1000000000.0 / nsecs);
			double dSpeed = nTotalSize * ((double)1000000000.0 / nsecs) / (1000.0) / (1000.0) * (8.0);
			strFPS = QString::number(dFPS, 'f', 2);
			strSpeed = QString::number(dSpeed, 'f', 2);
		}
	}

	m_strStatistic = QString("Stream: %1 images   %2 FPS   %3 Mbps")
		.arg(m_nTotalFrameCount)
		.arg(strFPS)
		.arg(strSpeed);
	m_bNeedUpdate = false;
}
void CammerWidget::recvNewFrame(quint32 frameSize)
{
	QMutexLocker locker(&m_mxStatistic);
    if (m_listFrameStatInfo.size() >= MAX_FRAME_STAT_NUM)//大于最大帧数统计
	{
		m_listFrameStatInfo.pop_front();
	}
    m_listFrameStatInfo.push_back(FrameStatInfo(frameSize, m_elapsedTimer.nsecsElapsed()));//添加新的统计信息大小和时间戳
    ++m_nTotalFrameCount;// 总接收帧数加1
    // 若最新帧与最早帧的时间差超过最大统计间隔，持续移除最早的帧
    if (m_listFrameStatInfo.size() > MIN_LEFT_LIST_NUM)//// 列表长度超过最小保留帧数
	{
		FrameStatInfo infoFirst = m_listFrameStatInfo.front();
		FrameStatInfo infoLast = m_listFrameStatInfo.back();
		while (m_listFrameStatInfo.size() > MIN_LEFT_LIST_NUM && infoLast.m_nPassTime - infoFirst.m_nPassTime > MAX_STATISTIC_INTERVAL)
		{
			m_listFrameStatInfo.pop_front();
			infoFirst = m_listFrameStatInfo.front();
		}
	}

    m_bNeedUpdate = true;//  置位“需要更新统计”标志
}
// 状态栏统计信息 end 
// Status bar statistics ending
// VedioRender显示相关 start 
// VedioRender releative display start
bool CammerWidget::openRender(int width, int height)
{
	if (NULL != m_handler ||
		0 == width ||
		0 == height)
	{
		return false;
	}

	memset(&m_params, 0, sizeof(m_params));
    m_params.eVideoRenderMode = VR_MODE_GDI;// 设置渲染模式为 GDI（Windows 图形设备接口）
    m_params.hWnd = m_hWnd;// 绑定显示窗口句柄（指定图像显示的窗口）
    m_params.nWidth = width;// 设置渲染器支持的图像宽度
    m_params.nHeight = height;// 设置渲染器支持的图像高度

	VR_ERR_E ret = VR_Open(&m_params, &m_handler);
    if (ret == VR_NOT_SUPPORT)//若返回“不支持”错误
	{
        printf("%s cant't display YUV on this computer", __FUNCTION__);// 打印错误信息（__FUNCTION__ 是当前函数名）
		return false;
	}

    printf("%s open failed. error code[%d]", __FUNCTION__, ret);//打印失败信息及错误码
	return false;
}

bool CammerWidget::closeRender()
{
	if (m_handler != NULL)
	{
		VR_Close(m_handler);
		m_handler = NULL;
	}
	return true;
}




bool CammerWidget::saveImageToMmp(IMV_HANDLE devHandle, IMV_Frame* frame)
{
    int width = frame->frameInfo.width;
    int height = frame->frameInfo.height;
    unsigned char* pImageData = frame->pData;

    // 需要转换到的目标像素格式
    IMV_EPixelType targetPixelFormat = gvspPixelRGB8;  // 选择你需要的目标格式
    unsigned char* pImageBuf = nullptr; // 声明图像数据指针

    // 检查当前像素格式是否需要转换
    if (!convertImageFormat(frame, targetPixelFormat, pImageBuf)) {
        qDebug() << "格式转换失败";
        return false; // 转换失败
    }

    // 创建 OpenCV Mat 对象
    cv::Mat image(height, width, CV_8UC3);
    memcpy(image.data, pImageBuf, width * height * 3);
    // 创建output_img文件夹
    std::string outputFolder = Globals::NORMALPATH;
    if (!std::filesystem::exists(outputFolder)) {
        std::filesystem::create_directory(outputFolder);
    }
    // 生成唯一的文件名
    std::string timestamp = generateTimestamp();
    std::string filename = outputFolder + "/output_image_normal_" + timestamp + ".ppm";

    if (cv::imwrite(filename, image)) {
        std::cout << "Image saved successfully!" << std::endl;
        if (frame->frameInfo.pixelFormat != targetPixelFormat) {
            delete[] pImageBuf; // 释放转换后的内存
        }
        return true;
    }
    else {
        std::cout << "Failed to save image!" << std::endl;
        if (frame->frameInfo.pixelFormat != targetPixelFormat) {
            delete[] pImageBuf; // 释放转换后的内存
        }
        return false;
    }
}

//保存为jpg
bool CammerWidget::saveImageToJpgWithOpenCV(IMV_Frame* frame)
{
	int width = frame->frameInfo.width;
	int height = frame->frameInfo.height;
	unsigned char* pImageData = frame->pData;

	// 需要转换到的目标像素格式
	IMV_EPixelType targetPixelFormat = gvspPixelRGB8;  // 选择你需要的目标格式
	unsigned char* pImageBuf = nullptr; // 声明图像数据指针

	// 检查当前像素格式是否需要转换
	if (!convertImageFormat(frame, targetPixelFormat, pImageBuf)) {
		qDebug() << "格式转换失败";
		return false; // 转换失败
	}

	// 创建 OpenCV Mat 对象
	cv::Mat image(height, width, CV_8UC3);
	memcpy(image.data, pImageBuf, width * height * 3);
    // 创建output_img文件夹
    std::string outputFolder = Globals::NORMALPATH;
    if (!std::filesystem::exists(outputFolder)) {
        std::filesystem::create_directory(outputFolder);
    }
	// 生成唯一的文件名
	std::string timestamp = generateTimestamp();
    std::string filename = outputFolder + "/output_image_normal_" + timestamp + ".jpg";

	// 保存为 JPG 格式
	if (cv::imwrite(filename, image)) {
		std::cout << "Image saved successfully!" << std::endl;
		if (frame->frameInfo.pixelFormat != targetPixelFormat) {
			delete[] pImageBuf; // 释放转换后的内存
		}
		return true;
	}
	else {
		std::cout << "Failed to save image!" << std::endl;
		if (frame->frameInfo.pixelFormat != targetPixelFormat) {
			delete[] pImageBuf; // 释放转换后的内存
		}
		return false;
	}
}


//png
bool CammerWidget::saveImageToPngWithOpenCV(IMV_Frame* frame)
{
	unsigned char* pImageBuf = nullptr;
	IMV_EPixelType targetPixelFormat = gvspPixelRGB8; // 目标像素格式

	// 调用封装的转换函数
	if (!convertImageFormat(frame, targetPixelFormat, pImageBuf)) {
		return false; // 转换失败
	}

	// 创建 OpenCV Mat 对象
	cv::Mat image(frame->frameInfo.height, frame->frameInfo.width, CV_8UC3);
	memcpy(image.data, pImageBuf, frame->frameInfo.width * frame->frameInfo.height * 3);

    // 创建output_img文件夹
    std::string outputFolder = Globals::NORMALPATH;
    if (!std::filesystem::exists(outputFolder)) {
        std::filesystem::create_directory(outputFolder);
    }
	// 生成唯一的文件名
	std::string timestamp = generateTimestamp();
    std::string filename = outputFolder+ "/output_image_normal_" + timestamp + ".png";

	// 保存为 PNG 格式
	if (cv::imwrite(filename, image)) {
		std::cout << "Image saved successfully as " << filename << "!" << std::endl;
	}
	else {
		std::cout << "Failed to save image!" << std::endl;
	}

	// 释放转换后的内存（如果有转换）
	if (frame->frameInfo.pixelFormat != targetPixelFormat) {
		delete[] pImageBuf;
	}

	return true; // 成功完成
}
//
bool CammerWidget::WarningDetection(CFrameInfo frame)
{

    fourimg.clear();

    // 处理方向 PL_TYPE_I0
    initializeBuffer(frame, PL_TYPE_I0);
    cv::Mat colorImage = transformCFrame(frame);
    fourimg.push_back(colorImage.clone()); // 添加第一张图像

    // 处理方向 PL_TYPE_I45
    initializeBuffer(frame, PL_TYPE_I45);
    cv::Mat colorImage1 = transformCFrame(frame);
    fourimg.push_back(colorImage1.clone()); // 添加第二张图像

    // 处理方向 PL_TYPE_I90
    initializeBuffer(frame, PL_TYPE_I90);
    cv::Mat colorImage2 = transformCFrame(frame);
    fourimg.push_back(colorImage2.clone()); // 添加第三张图像

    // 处理方向 PL_TYPE_I135
    initializeBuffer(frame, PL_TYPE_I135);
    cv::Mat colorImage3 = transformCFrame(frame);
    fourimg.push_back(colorImage3.clone()); // 添加第四张图像


    saveImagesToFolder(fourimg,fourimgPath.toStdString());

	return false;
}

// bool CammerWidget::WarningDetectionFour(std::vector<cv::Mat> four_img)
// {
//     if (opw)
//     {
//         opw->setImg(fourimg[0]);  // 将图像传递给 OpenCVWidget
//         qDebug()<<"size:"<<fourimg.size();
//         qDebug()<<fourimg[0].size;
//     }
//     fourimg.clear();

//     return true;
// }



//格式转换
bool CammerWidget::convertImageFormat(IMV_Frame* frame, IMV_EPixelType targetPixelFormat, unsigned char*& pImageBuf)
{
	// 获取图像宽度和高度
	int width = frame->frameInfo.width;
	int height = frame->frameInfo.height;

	// 检查当前像素格式是否需要转换
	if (frame->frameInfo.pixelFormat != targetPixelFormat) {
		// 准备转换参数
		IMV_PixelConvertParam convertParam = {};
		convertParam.nWidth = width;
		convertParam.nHeight = height;
		convertParam.ePixelFormat = frame->frameInfo.pixelFormat; // 源格式
		convertParam.pSrcData = frame->pData; // 源数据指针
		convertParam.nSrcDataLen = frame->frameInfo.size; // 源数据长度
		convertParam.nPaddingX = 0; // 填充X
		convertParam.nPaddingY = 0; // 填充Y
		convertParam.eBayerDemosaic = demosaicNotSupport; // 如果是Bayer格式，选择合适的解码算法
		convertParam.eDstPixelFormat = targetPixelFormat; // 目标格式

		// 计算目标数据大小（宽 * 高 * 每个像素的字节数）
		size_t dstDataSize = width * height * 3; // RGB 3 字节
		convertParam.pDstBuf = new unsigned char[dstDataSize]; // 分配内存
		convertParam.nDstBufSize = dstDataSize; // 设置目标缓冲区大小

		// 执行像素格式转换
		int result = IMV_PixelConvert(m_devHandle, &convertParam);
		if (result != IMV_OK) {
			printf("Pixel conversion failed with error code: %d\n", result);
			delete[] convertParam.pDstBuf; // 释放内存
			return false;
		}

		// 更新指针为转换后的数据
		pImageBuf = convertParam.pDstBuf;
	}
	else {
		pImageBuf = frame->pData; // 不需要转换，使用原始数据
	}

	return true; // 转换成功
}

void CammerWidget::saveImagesToFolder(const std::vector<cv::Mat> &images, const std::string &folderPath)
{
    // 确保目标文件夹存在
    std::filesystem::create_directories(folderPath);

    // 获取当前时间并格式化为字符串
    auto currentTime = std::chrono::steady_clock::now();
    auto timeSinceEpoch = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime.time_since_epoch()).count();
    std::ostringstream oss;
    oss << timeSinceEpoch;

    // 遍历图像并保存
    for (size_t i = 0; i < images.size(); ++i) {
        std::ostringstream filename;
        filename << folderPath << "/image_" << oss.str() << "_" << i << ".jpg";

        // 保存图像
        if (!images[i].empty()) {
            cv::imwrite(filename.str(), images[i]);
            //std::cout << "Saved: " << filename.str() << std::endl;
        } else {
            std::cerr << "Warning: Image " << i << " is empty and will not be saved." << std::endl;
        }
    }

}

//获取一帧图像/拍照
bool CammerWidget::GetImage(QString iff)
{
	IMV_Frame* frame = new IMV_Frame();
	memset(frame, 0, sizeof(IMV_Frame));  // 初始化frame

	// 设定超时时间，例如5000毫秒
	int timeoutMS = 5000;
	int ret = IMV_GetFrame(m_devHandle, frame, timeoutMS);

	// 判断获取帧是否成功
	if (ret != IMV_OK) {
		printf("IMV_GetFrame failed, ErrorCode[%d]\n", ret);
		return false;
	}

	printf("IMV_GetFrame success, Width[%d] Height[%d] Size[%d]\n",
		frame->frameInfo.width,
		frame->frameInfo.height,
		frame->frameInfo.size);
	printf("Pixel Format: %d\n", frame->frameInfo.pixelFormat);

	if (SaveImage(frame, iff)) {
		qDebug() << "save img success";
	}
	else {
		qDebug() << "save fail";
		return false;
	}

	return true;  // 返回成功标志
}


//保存图片
bool CammerWidget::SaveImage(IMV_Frame* frame, QString iff)
{
	// 打印像素格式
	//printf("Pixel Format: %d\n", frame.frameInfo.pixelFormat);

	if (iff == "bmp") {
		saveImageToBmpWithOpenCV(frame);
	}
	else if (iff == "ppm") {
		saveImageToMmp(m_devHandle, frame);
	}
	else if (iff == "jpg") {
		saveImageToJpgWithOpenCV(frame);
	}
	else if (iff == "png") {
		saveImageToPngWithOpenCV(frame);
	}

	// 释放图像缓存
	IMV_ReleaseFrame(m_devHandle, frame);
	delete frame;
	return true;
}

//设置曝光时间
bool CammerWidget::GetExposeTime(double& dExposureTime)
{
	int ret = IMV_OK;

	ret = IMV_GetDoubleFeatureValue(m_devHandle, "ExposureTime", &dExposureTime);
	if (IMV_OK != ret)
	{
		printf("get ExposureTime fail, ErrorCode[%d]\n", ret);
		return false;
	}

	return true;
}

//设置增益
bool CammerWidget::GetAdjustPlus(double& dGainRaw)
{
	int ret = IMV_OK;

	ret = IMV_GetDoubleFeatureValue(m_devHandle, "GainRaw", &dGainRaw);
	if (IMV_OK != ret)
	{
		printf("get GainRaw fail, ErrorCode[%d]\n", ret);
		return false;
	}

	return true;
}

//设置采集速率
bool CammerWidget::SetAcquisitionFrameRate(double& rate)
{
	int ret = IMV_OK;

    ret = IMV_SetBoolFeatureValue(m_devHandle, "AcquisitionFrameRateEnable", true);
    if (IMV_OK != ret)
    {
        printf("set AcquisitionFrameRate fail, ErrorCode[%d]\n", ret);
        return false;
    }


    ret = IMV_SetDoubleFeatureValue(m_devHandle, "AcquisitionFrameRate", rate);
	if (IMV_OK != ret)
	{
		printf("set AcquisitionFrameRate fail, ErrorCode[%d]\n", ret);
		return false;
	}

	return true;
}

//设置降噪
bool CammerWidget::SetDenoisingEnabled(uint64_t enumValue)
{
	int ret = IMV_OK;

	ret = IMV_SetEnumFeatureValue(m_devHandle, "DenoisingEnabled", enumValue);
	if (IMV_OK != ret)
	{
		printf("set DenoisingEnabled fail, ErrorCode[%d]\n", ret);
		return false;
	}

	return true;
}
//设置降噪数值
bool CammerWidget::SetDenoising(int64_t value)
{
	int ret = IMV_OK;

	ret = IMV_SetIntFeatureValue(m_devHandle, "Denoising", value);
	if (IMV_OK != ret)
	{
		printf("set Denoising fail, ErrorCode[%d]\n", ret);
		return false;
	}

	return true;
}

bool CammerWidget::SetIP(QString ip, QString pSubnetMask, QString gateway)
{
    auto _ip = ip.toUtf8().constData();
    auto _pSubnetMask = pSubnetMask.toUtf8().constData();
    auto _gateway = gateway.toUtf8().constData();
    auto ret = IMV_GIGE_ForceIpAddress(m_devHandle,_ip,_pSubnetMask,_gateway);
    return ret;
}

//保存为bmp
bool CammerWidget::saveImageToBmpWithOpenCV(IMV_Frame* frame)
{
	int width = frame->frameInfo.width;
	int height = frame->frameInfo.height;
	unsigned char* pImageData = frame->pData;

	// 需要转换到的目标像素格式
	IMV_EPixelType targetPixelFormat = gvspPixelRGB8;  // 选择你需要的目标格式
	unsigned char* pImageBuf = nullptr; // 声明图像数据指针

	// 检查当前像素格式是否需要转换
	if (!convertImageFormat(frame, targetPixelFormat, pImageBuf)) {
		qDebug() << "格式转换失败";
		return false; // 转换失败
	}

	// 创建 OpenCV Mat 对象
	cv::Mat image(height, width, CV_8UC3);
	memcpy(image.data, pImageBuf, width * height * 3);

    // 创建output_img文件夹
    std::string outputFolder = Globals::NORMALPATH;
    if (!std::filesystem::exists(outputFolder)) {
        std::filesystem::create_directory(outputFolder);
    }
	// 生成唯一的文件名
	std::string timestamp = generateTimestamp();
    std::string filename = outputFolder + "/" +"output_image_normal_" + timestamp + ".bmp";


	// 保存为 BMP 格式
	if (cv::imwrite(filename, image)) {
		std::cout << "Image saved successfully!" << std::endl;
		if (frame->frameInfo.pixelFormat != targetPixelFormat) {
			delete[] pImageBuf; // 释放转换后的内存
		}
		return true;
	}
	else {
		std::cout << "Failed to save image!" << std::endl;
		if (frame->frameInfo.pixelFormat != targetPixelFormat) {
			delete[] pImageBuf; // 释放转换后的内存
		}
		return false;
	}
}


//获取采集速率
bool CammerWidget::GetAcquisitionFrameRate(double& rate)
{
	int ret = IMV_OK;

	ret = IMV_GetDoubleFeatureValue(m_devHandle, "AcquisitionFrameRate", &rate);
	if (IMV_OK != ret)
	{
		printf("get AcquisitionFrameRate fail, ErrorCode[%d]\n", ret);
		return false;
	}

	return true;
}

bool CammerWidget::GetDenoising(int64_t& value)
{
	int ret = IMV_OK;

	ret = IMV_GetIntFeatureValue(m_devHandle, "Denoising", &value);
	if (IMV_OK != ret)
	{
		printf("get Denoising fail, ErrorCode[%d]\n", ret);
		return false;
	}

	return true;
}


void CammerWidget::setIsDisplay(bool bIsDisplay)
{
	m_isFiveAngleDisplay = bIsDisplay;
}

// 设置弹出框
bool CammerWidget::SetDisplayWidget(FiveImageDisplay* pWidget)
{
	m_pDisplayWidget = pWidget;
	if (m_pDisplayWidget != nullptr)
		return true;
	else
		return false;
}

bool CammerWidget::SetDetectionWidget(DetectionWidget* pWidget)
{
    opw = pWidget;
    if (opw != nullptr)
        return true;
    else
        return false;
}

void CammerWidget::saveBMPimage(IMV_HANDLE devHandle, CFrameInfo frame, uint8_t* widgetBuffer, int widgetBufferSize, PLType TYPE)
{
	// 保存图像结构体
	IMV_SaveImageToFileParam saveImageToFileParam;
	memset(&saveImageToFileParam, 0, sizeof(saveImageToFileParam));
	EnterCriticalSection(&m_saveImagelock);					// 临界区锁
	saveImageToFileParam.eImageType = typeSaveBmp;
	saveImageToFileParam.nWidth = frame.m_nWidth;
	saveImageToFileParam.nHeight = frame.m_nHeight;
	saveImageToFileParam.ePixelFormat = gvspPixelMono8;     // 图片格式 默认mono8格式
	saveImageToFileParam.pSrcData = widgetBuffer;
	saveImageToFileParam.nSrcDataLen = widgetBufferSize;
	saveImageToFileParam.eBayerDemosaic = demosaicNearestNeighbor;    // 默认 最邻近算法
	saveImageToFileParam.pImagePath = new char[256];

	std::string type;
	switch (TYPE)
	{
	case PLType::PL_TYPE_I0:
		type = "0";
		break;
	case PLType::PL_TYPE_I45:
		type = "45";
		break;
	case PLType::PL_TYPE_I90:
		type = "90";
		break;
	case PLType::PL_TYPE_I135:
		type = "135";
		break;
	case PLType::PL_TYPE_2x2:
		type = "2x2";
		break;
	default:
		break;
	}

	memset(saveImageToFileParam.pImagePath, 0, 256);
	std::ostringstream oss;
	oss << "Image_w" << saveImageToFileParam.nWidth
		<< "_h" << saveImageToFileParam.nHeight
		<< "_Angle" << type << "dgree"
		<< "_fn" << frame.m_nTimeStamp
		<< ".bmp";
	// 将格式化后的字符串赋给 pImagePath
	std::strcpy(saveImageToFileParam.pImagePath, oss.str().c_str());

	// 保存图片
	bool ret = IMV_SaveImageToFile(devHandle, &saveImageToFileParam);
	if (IMV_OK != ret)
	{
		std::cout << "Save" << type << "dgree image failed! ErrorCode[" << ret << "]" << std::endl;
		LeaveCriticalSection(&m_saveImagelock);
	}
	LeaveCriticalSection(&m_saveImagelock);
	delete[] saveImageToFileParam.pImagePath;
	std::cout << type << "degree image saved to BMP successfully! nDstDataLen (" << widgetBufferSize << ")\n";
}

void CammerWidget::saveFiveImage(CFrameInfo frame, PLType TYPE)
{
	int nRgbBufferSize = 0;
	enum _IMV_EPixelType ePixType = gvspPixelMono8;    // 默认mono8格式
	nRgbBufferSize = frame.m_nWidth * frame.m_nHeight;

	// 申请内存
	if (m_nSizeSave < nRgbBufferSize)
	{
		delete[] m_pRGBbuffer;
		m_pRGBbuffer = nullptr;
		m_nSizeSave = 0;
		m_pRGBbuffer = new unsigned char[nRgbBufferSize];
		if (nullptr == m_pRGBbuffer)
		{
			//std::cout << "Memory allocation failed." << std::endl;
			return;
		}
		m_nSizeSave = nRgbBufferSize;
	}

	if (0 != polarization(frame.m_pImageBuf, frame.m_nHeight, frame.m_nWidth, TYPE, m_pRGBbuffer))
	{
		// 释放内存
		std::cout << "IMGCNV_ConvertToBGR24 failed.\n";
		return;
	}

	saveBMPimage(m_devHandle, frame, m_pRGBbuffer, nRgbBufferSize, TYPE);    // 保存BMP图像
}

//
void CammerWidget::saveImgTpye(PLType TYPE, QString img)
{
	IMV_Frame* frame = new IMV_Frame();
	memset(frame, 0, sizeof(IMV_Frame));  // 初始化 frame
	//EnterCriticalSection(&m_saveImagelock);					// 临界区锁
	auto frameInfo = TransformToCFrame(frame);

	initializeBuffer(frameInfo, TYPE);
    std::string timestamp = generateTimestamp();
	// 启动保存图像的线程
    SaveImageThread* saveThread = new SaveImageThread(frameInfo, TYPE, img, timestamp);

	connect(saveThread, &QThread::finished, saveThread, &QObject::deleteLater);
	saveThread->start();

	// 释放图像缓存
	IMV_ReleaseFrame(m_devHandle, frame);
	// 释放内存
	delete frame; // 确保释放 IMV_Frame 内存
}

void CammerWidget::saveImgTpye(QString img)
{
    IMV_Frame* frame = new IMV_Frame();
    memset(frame, 0, sizeof(IMV_Frame));  // 初始化 frame

    // 临界区锁可以根据需求重新打开
    //EnterCriticalSection(&m_saveImagelock);

    // 获取原始图像信息
    auto frameInfo = TransformToCFrame(frame);

    // 类型数组，表示四种角度
    std::vector<PLType> angles = {PLType::PL_TYPE_I0, PLType::PL_TYPE_I45, PLType::PL_TYPE_I90, PLType::PL_TYPE_I135};

    // 统一时间戳
    std::string timestamp = generateTimestamp();

    // 启动四个保存图像的线程
    for (size_t i = 0; i < angles.size(); ++i) {
        // 每次使用不同的类型初始化缓存
        initializeBuffer(frameInfo, angles[i]);

        // 创建保存图像的线程
        SaveImageThread* saveThread = new SaveImageThread(frameInfo, angles[i], img, timestamp);

        // 设置线程结束时自动清理
        connect(saveThread, &QThread::finished, saveThread, &QObject::deleteLater);

        // 启动线程保存图片
        saveThread->start();
    }

    // 释放图像缓存
    IMV_ReleaseFrame(m_devHandle, frame);

    // 释放内存
    delete frame; // 确保释放 IMV_Frame 内存
}

CFrameInfo CammerWidget::TransformToCFrame(IMV_Frame* frame)
{

	// 设定超时时间，例如5000毫秒
	int timeoutMS = 5000;
	EnterCriticalSection(&m_saveImagelock);  // 锁住采集部分
	int ret = IMV_GetFrame(m_devHandle, frame, timeoutMS);
	LeaveCriticalSection(&m_saveImagelock);  // 解锁采集部分

	// 判断获取帧是否成功
	if (ret != IMV_OK) {
		printf("IMV_GetFrame failed, ErrorCode[%d]\n", ret);
		delete frame; // 确保释放内存
		return {};  // 返回空的 CFrameInfo
	}

	// 输出获取的帧信息
	printf("IMV_GetFrame success, Width[%d] Height[%d] Size[%d]\n",
		frame->frameInfo.width,
		frame->frameInfo.height,
		frame->frameInfo.size);
	printf("Pixel Format: %d\n", frame->frameInfo.pixelFormat);

	// 填充 CFrameInfo 结构体
	CFrameInfo frameInfo;
	frameInfo.m_nHeight = frame->frameInfo.height;   // 从 IMV_Frame 提取高度
	frameInfo.m_nWidth = frame->frameInfo.width;     // 从 IMV_Frame 提取宽度
	frameInfo.m_pImageBuf = frame->pData;            // 指向图像数据

	return frameInfo;
}

// 新增初始化函数，用于分配和填充图像数据
void CammerWidget::initializeBuffer(CFrameInfo frame, PLType TYPE)
{
	int nRgbBufferSize = frame.m_nWidth * frame.m_nHeight;

	// 如果缓冲区大小不足，重新分配
	if (m_nSizeSave < nRgbBufferSize) {
		delete[] m_pRGBbuffer;
		m_pRGBbuffer = nullptr;
		m_pRGBbuffer = new unsigned char[nRgbBufferSize];
		if (nullptr == m_pRGBbuffer) {
			std::cerr << "Memory allocation failed." << std::endl;
			return;
		}
		m_nSizeSave = nRgbBufferSize;
	}

	// 填充图像数据
	if (0 != polarization(frame.m_pImageBuf, frame.m_nHeight, frame.m_nWidth, TYPE, m_pRGBbuffer)) {
		std::cerr << "Image processing failed.\n";
		return;
	}
}
// VedioRender显示相关 end 
// VedioRender releative display end
