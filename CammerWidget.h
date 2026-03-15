#ifndef CAMMERWIDGET_H
#define CAMMERWIDGET_H

#include <windows.h>
#include <process.h>
#include <QWidget>
#include "Media/VideoRender.h"
#include "MessageQue.h"
#include "IMVAPI/IMVApi.h"
#include <QElapsedTimer>
#include <QMutex>
#include <QThread>
#include "opencv2/opencv.hpp"
#include <chrono>
#include <sstream>
#include <iomanip>
#include "FiveImageDisplay.h"
#include "qtimer.h"
// 状态栏统计信息
// Status bar statistics
struct FrameStatInfo
{
	quint32     m_nFrameSize;       // 帧大小, 单位: 字节 | frame size ,length :byte
	qint64      m_nPassTime;         // 接收到该帧时经过的纳秒数 |  The number of nanoseconds passed when the frame was received
    FrameStatInfo(int nSize, qint64 nTime) : m_nFrameSize(nSize), m_nPassTime(nTime)
	{
	}
};

class DetectionWidget;
// 帧信息 
// frame imformation
class CFrameInfo
{
public:
	CFrameInfo()
	{
        m_pImageBuf = NULL;//缓冲区
        m_nBufferSize = 0;//大小
		m_nWidth = 0;
		m_nHeight = 0;
        m_ePixelType = gvspPixelMono8;//8位单通道格式
        m_nPaddingX = 0;//x，方向填充。填充像素用于内存对齐，不包含有效图像数据
		m_nPaddingY = 0;
		m_nTimeStamp = 0;
	}

	~CFrameInfo()
	{
	}

public:
    unsigned char*	m_pImageBuf; //缓冲区指针
	int				m_nBufferSize;
	int				m_nWidth;
	int				m_nHeight;
	IMV_EPixelType	m_ePixelType;
	int				m_nPaddingX;
	int				m_nPaddingY;
	uint64_t		m_nTimeStamp;
};

namespace Ui {
class CammerWidget;
}

class CammerWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CammerWidget(QWidget *parent = 0);
    ~CammerWidget();

	// 枚举触发方式
	// Enumeration trigger mode
	enum ETrigType
	{
        trigContinous = 0,	// 连续触发 | continue grabbing
		trigSoftware = 1,	// 软件触发 | software trigger
		trigLine = 2,		// 外部触发	| external trigger
	};

    // 回调函数 在整个项目中都可用
    static void FrameCallback(IMV_Frame *pFrame, void *pUser);
    // 打开相机
    // open cmaera
    bool CameraOpen(void);
    // 关闭相机
    // close camera
    bool CameraClose(void);
    // 开始采集
    // start grabbing
    bool CameraStart(void);
    // 停止采集
    // stop grabbing
    bool CameraStop(void);
    // 切换采集方式、触发方式 （连续采集、外部触发、软件触发）
	// Switch acquisition mode and triggering mode (continuous acquisition, external triggering and software triggering)
    bool CameraChangeTrig(ETrigType trigType = trigContinous);
    // 执行一次软触发        
	// Execute a soft trigger
    bool ExecuteSoftTrig(void);
	// 设置曝光
	// set exposuse time
	bool SetExposeTime(double dExposureTime);
	// 设置增益
	// set gain
	bool SetAdjustPlus(double dGainRaw);
	// 设置当前相机
	// set current camera
	void SetCamera(const QString& strKey);

	// 状态栏统计信息
	// Status bar statistics
	void recvNewFrame(quint32 frameSize);
    void resetStatistic();
	QString getStatistic();
	void updateStatistic();

    void display();

    bool GetImage(QString iff);
    bool SaveImage(IMV_Frame* frame, QString iff);


    // 获取曝光时间
    bool GetExposeTime(double& dExposureTime);

    // 获取增益
    bool GetAdjustPlus(double& dGainRaw);

    //获取采集速率
    bool GetAcquisitionFrameRate(double& rate);

    //获取降噪
    bool GetDenoising(int64_t& value);

    //设置自动曝光
    bool SetExposureAuto(uint64_t enumValue);

    //设置采集速率
    bool SetAcquisitionFrameRate(double& rate);

    //设置降噪
    bool SetDenoisingEnabled(uint64_t enumValue);

    //调节降噪
    bool SetDenoising(int64_t value);

    bool SetIP(QString ip,QString pSubnetMask,QString gateway);

    //检查属性是否可用
    bool TypePanding(const char* str){
        int ret = IMV_OK;
        ret = IMV_FeatureIsAvailable(m_devHandle,str);
        // 判断获取帧是否成功
        if (ret != IMV_OK) {
            printf("IMV_FeatureIsAvailable failed, ErrorCode[%d]\n", ret);
            return false;
        }
        return true;
    }

    // // 生成时间戳字符串
    // std::string generateTimestamp() {
    //     auto now = std::chrono::system_clock::now();
    //     auto in_time_t = std::chrono::system_clock::to_time_t(now);

    //     std::ostringstream oss;
    //     oss << std::put_time(std::localtime(&in_time_t), "%Y%m%d_%H%M%S");
    //     return oss.str();
    // }

    void setIsDisplay(bool bIsDisplay);
    // 设置显示弹出框
    bool SetDisplayWidget(FiveImageDisplay* pWidget);
    bool SetDetectionWidget(DetectionWidget* pWidget);
    // 保存四个不同角度以及四角度图 共五张图像
    void saveFiveImage(CFrameInfo frame, PLType TYPE);
    // 保存为BMP格式图像
    void saveBMPimage(IMV_HANDLE devHandle, CFrameInfo frame, uint8_t* widgetBuffer, int widgetBufferSize, PLType TYPE);
    //初始化图像内存
    void initializeBuffer(CFrameInfo frame, PLType TYPE);

    void saveImgTpye(PLType TYPE, QString img);
    void saveImgTpye(QString img);

    CFrameInfo TransformToCFrame(IMV_Frame* frame);

    void setWarningState(bool warningState)
    {
        //QMutexLocker locker(&detectionMutex);  // 加锁，确保线程安全
        isWarning = warningState;  // 修改 isWarning
    }


private:

	// 设置显示频率，默认一秒钟显示30帧
	// Set the display frequency to display 30 frames in one second by default
	void setDisplayFPS(int nFPS);

	// 计算该帧是否显示
	// Calculate whether the frame is displayed
	bool isTimeToDisplay();
	
	// 窗口关闭响应函数
	// Window close response function
	void closeEvent(QCloseEvent * event);
	
    // 显示一帧图像
	// display a frame image 
	bool ShowImage(unsigned char* pRgbFrameBuf, int nWidth, int nHeight, IMV_EPixelType nPixelFormat);

	// VedioRender相关函数 
	// VedioRender relative function
	bool openRender(int width, int height);
    bool closeRender();

    // 保存bmp图像
    // save image to bmp
    bool saveImageToBmpWithOpenCV(IMV_Frame* frame);
    //mmp
    bool saveImageToMmp(IMV_HANDLE devHandle, IMV_Frame* pFrame);

    //jpg
    bool saveImageToJpgWithOpenCV(IMV_Frame* frame);

    //png
    bool saveImageToPngWithOpenCV(IMV_Frame* frame);

    bool WarningDetection(CFrameInfo frame);

    // bool WarningDetectionFour(std::vector<cv::Mat> four_img);

    //像素格式转换
    bool convertImageFormat(IMV_Frame* frame, IMV_EPixelType targetPixelFormat, unsigned char*& pImageBuf);

    cv::Mat transformCFrame(CFrameInfo frame) {
        // 获取图像宽高和数据
        int width = frame.m_nWidth;
        int height = frame.m_nHeight;
        unsigned char* pImageData = frame.m_pImageBuf;  // 图像数据

        // 创建 OpenCV Mat 对象
        cv::Mat grayImage(height, width, CV_8UC1, pImageData);

        // 将单通道图像转换为三通道图像
        cv::Mat colorImage;
        cv::cvtColor(grayImage, colorImage, cv::COLOR_GRAY2BGR);

        return colorImage;
    }


    void saveImagesToFolder(const std::vector<cv::Mat>& images, const std::string& folderPath);

public:
    bool isWarning = false;
	TMessageQue<CFrameInfo>				m_qDisplayFrameQueue;		// 显示队列      | diaplay queue
    DetectionWidget * opw = nullptr;

    std::vector<cv::Mat> fourimg;

    QString fourimgPath;

    bool iscut = false;

private:
    Ui::CammerWidget *ui;
	
	QString								m_currentCameraKey;			// 当前相机key | current camera key
	IMV_HANDLE							m_devHandle;				// 相机句柄 | camera handle

    // 控制显示帧率   | Control display frame rate
	QMutex								m_mxTime;
	int									m_nDisplayInterval;         // 显示间隔 | diaplay time internal
	uint64_t							m_nFirstFrameTime;          // 第一帧的时间戳 | Time stamp of the first frame
    uint64_t							m_nLastFrameTime;           // 上一帧的时间戳 | Timestamp of previous frame
	QElapsedTimer						m_elapsedTimer;				// 用来计时，控制显示帧率 | Used to time and control the display frame rate

	// 状态栏统计信息 
	// Status bar statistics	
	typedef std::list<FrameStatInfo> FrameList;
	FrameList   m_listFrameStatInfo;
	QMutex      m_mxStatistic;
	quint64     m_nTotalFrameCount;		// 收到的总帧数 | recieve all frames
    QString     m_strStatistic;			// 统计信息, 不包括错误  | Statistics, excluding errors
	bool		m_bNeedUpdate;
	
	// VedioRender相关 
	VR_HANDLE          m_handler;           // 绘图句柄 | draw inco handle
	VR_OPEN_PARAM_S    m_params;            // 显示参数 | display parmeters
	VR_HWND			m_hWnd;             // 显示窗口句柄 | display window handle

    bool			m_isExitDisplayThread;//显示线程
    bool            m_isExitWorkerThread; //检测线程
	HANDLE			m_threadHandle;
    std::thread     m_workerThread;

    bool        m_isFiveAngleDisplay;    // 标志位，是否显示五张图
    FiveImageDisplay*  m_pDisplayWidget;				    // 指向输出五张图的窗口

    unsigned char* m_pRGBbuffer = nullptr;					// 记录保存图像的内存块大小
    unsigned int m_nSizeSave;								// 存放保存图像的内存块

    CRITICAL_SECTION m_saveImagelock;						// 临界区 锁


signals:
    void frameForDetection(CFrameInfo frameInfo);
    void showWindowSignal(const cv::Mat& colorImage);
    void closeWindowSignal();
};

#endif // CAMMERWIDGET_H
