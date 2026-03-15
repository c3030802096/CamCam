#include "FiveImageDisplay.h"
#include "ui_FiveImageDisplay.h"

FiveImageDisplay::FiveImageDisplay(QWidget *parent) :
QWidget(parent),
ui(new Ui::FiveImageDisplay)
{
	ui->setupUi(this);

    //setWindowFlags(Qt::FramelessWindowHint); // 无边框窗口
	m_handler[0] = NULL;
	m_handler[1] = NULL;
	m_handler[2] = NULL;
	m_handler[3] = NULL;
	m_handler[4] = NULL;

    m_hWnd[0] = (VR_HWND)ui->widget0->winId();//winId其功能是返回房前窗口部件对应的系统原生窗口句柄 ，winid是qt窗口部件与操作系统交互的桥梁
    m_hWnd[1] = (VR_HWND)ui->widget45->winId();//通过它可以获取操作系统原生的窗口标识。
    m_hWnd[2] = (VR_HWND)ui->widget90->winId();//VR_HWND是某个图像渲染库（这里是 VR 系列库）定义的窗口句柄类型
	m_hWnd[3] = (VR_HWND)ui->widget135->winId();
	m_hWnd[4] = (VR_HWND)ui->widget2X2->winId();

    this->setStyleSheet("background-color: rgb(33, 37, 43);");

}

FiveImageDisplay::~FiveImageDisplay()
{
	delete ui;
}

bool FiveImageDisplay::displayImage(
    PLType TYPE,                  // 图像类型（枚举）
    unsigned char* pFrameBuf,     // 图像数据缓冲区指针
    unsigned int nBufferSize,     // 缓冲区大小（字节）
    int nWidth,                   // 图像宽度
    int nHeight,                  // 图像高度
    _IMV_EPixelType ePixelForamt  // 像素格式（如RGB、Mono8等）
    )
{
	bool ret;
	switch (TYPE)
	{
	case PLType::PL_TYPE_I0:
		if (ui->widget0)
		{
			ret = ShowImage(0, pFrameBuf, nWidth, nHeight, ePixelForamt);
		}
		break;
	case PLType::PL_TYPE_I45:
		if (ui->widget45)
		{
			ret = ShowImage(1, pFrameBuf, nWidth, nHeight, ePixelForamt);
		}
		break;
	case PLType::PL_TYPE_I90:
		if (ui->widget90)
		{
			ret = ShowImage(2, pFrameBuf, nWidth, nHeight, ePixelForamt);
		}
		break;
	case PLType::PL_TYPE_I135:
		if (ui->widget135)
		{
			ret = ShowImage(3, pFrameBuf, nWidth, nHeight, ePixelForamt);
		}
		break;
	case PLType::PL_TYPE_2x2:
		if (ui->widget2X2)
		{
			ret = ShowImage(4, pFrameBuf, nWidth, nHeight, ePixelForamt);
		}
		break;
	}

	return ret;
}

bool FiveImageDisplay::openRender(int i, int width, int height)
{
    //句柄为空说明说明已经初始化了，0 == width说明无法初始化渲染器
	if (NULL != m_handler[i] ||
		0 == width ||
		0 == height)
	{
		return false;
	}

    memset(&m_params[i], 0, sizeof(VR_OPEN_PARAM_S));  // 将参数结构体清零初始化
    m_params[i].eVideoRenderMode = VR_MODE_GDI;        // 设置渲染模式为GDI
    m_params[i].hWnd = m_hWnd[i];                      // 绑定目标窗口句柄
    m_params[i].nWidth = width;                        // 设置渲染宽度
    m_params[i].nHeight = height;                      // 设置渲染高度

    VR_ERR_E ret = VR_Open(&m_params[i], &m_handler[i]);//m_params[i]是渲染器的配置参数结构体
	if (ret == VR_NOT_SUPPORT)
	{
		printf("%s cant't display YUV on this computer", __FUNCTION__);
		return false;
	}

    printf("%s open failed. error code[%d]", __FUNCTION__, ret);//__FUNCTION__是编译器宏，会被替换为当前函数名
	return false;
}

bool FiveImageDisplay::closeRender(int i)
{
	if (m_handler[i] != NULL)
	{
		VR_Close(m_handler[i]);
		m_handler[i] = NULL;
	}
	return true;
}

// 显示
// diaplay
bool FiveImageDisplay::ShowImage(int i, unsigned char* pRgbFrameBuf, int nWidth, int nHeight, IMV_EPixelType nPixelFormat)
{
    // 图像有效性校验
	if (NULL == pRgbFrameBuf ||
		nWidth == 0 ||
		nHeight == 0)
	{
		printf("%s image is invalid.\n");
		return false;
	}

    // 渲染器初始化检查
	if (NULL == m_handler[i])
	{
        //如果第i个窗口的渲染器句柄（m_handler[i]）为空，说明尚未初始化
        bool ret = openRender(i,nWidth, nHeight);//调用openRender函数初始化渲染器，传入窗口索引和图像尺寸
        if (NULL == m_handler[i])
		{
			return false;
		}
	}
    // 图像尺寸适配检查 比较当前图像尺寸与渲染器保存的尺寸
	if (m_params[i].nWidth != nWidth || m_params[i].nHeight != nHeight)
	{
		closeRender(i);
        bool ret = openRender(i, nWidth, nHeight);

	}

    //配置渲染参数
    VR_FRAME_S renderParam = { 0 };  // 初始化渲染参数结构体
    renderParam.data[0] = pRgbFrameBuf;  // 图像数据缓冲区指针
    renderParam.stride[0] = nWidth;      // 图像行跨度（一行像素的字节数）
    renderParam.nWidth = nWidth;         // 图像宽度
    renderParam.nHeight = nHeight;       // 图像高度

    // 设置像素格式
    if (nPixelFormat == gvspPixelMono8)
    {
        renderParam.format = VR_PIXEL_FMT_MONO8;  // 单色8位格式
    }
    else
    {
        renderParam.format = VR_PIXEL_FMT_RGB24;  // RGB24格式（默认）
    }


    //执行图像渲染
    if (VR_SUCCESS == VR_RenderFrame(m_handler[i], &renderParam, NULL))
    {
        return true;// 渲染成功
    } else {
        qDebug()<<renderParam.data;
        qDebug()<<renderParam.format;
        qDebug()<<renderParam.nHeight;
        qDebug()<<renderParam.nWidth;
        qDebug()<<renderParam.stride;
    }
    // int ret = VR_RenderFrame(m_handler[i], &renderParam, NULL);
    // qDebug()<<"ret"<<ret;

	return false;
}


