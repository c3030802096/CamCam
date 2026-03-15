#ifndef FIVEIMAGEDISPLAY_H
#define FIVEIMAGEDISPLAY_H

#include <QWidget>
#include "GenICam/Frame.h"
#include "Polarization/Polarization.h"
#include "IMVAPI/IMVApi.h"
#include "Media/VideoRender.h"
#include <QMouseEvent>

namespace Ui {
	class FiveImageDisplay;
}

class FiveImageDisplay : public QWidget
{
	Q_OBJECT

public:
	explicit FiveImageDisplay(QWidget *parent = 0);
	~FiveImageDisplay();
	
	bool displayImage(PLType TYPE
		, unsigned char* pFrameBuf
		, unsigned int	nBufferSize
		, int			nWidth
		, int			nHeight
		, _IMV_EPixelType    ePixelForamt);

private slots:

private:
	// VedioRender���غ��� 
	// VedioRender relative function
	bool openRender(int i, int width, int height);
	bool closeRender(int i);
	// ��ʾһ֡ͼ��
	// display a frame image 
	bool ShowImage(int i, unsigned char* pRgbFrameBuf, int nWidth, int nHeight, IMV_EPixelType nPixelFormat);


    bool isInEdgeRange(const QPoint &pos)
    {
        // 判断鼠标点击的位置是否在窗口的边缘范围内
        int x = pos.x();
        int y = pos.y();
        int w = width();
        int h = height();

        return (x <= edgeDistance || x >= w - edgeDistance || y <= edgeDistance || y >= h - edgeDistance);
    }

private:
	Ui::FiveImageDisplay *ui;

	VR_HANDLE         m_handler[5];           // ��ͼ���� | draw inco handle
	VR_OPEN_PARAM_S    m_params[5];            // ��ʾ���� | display parmeters
	VR_HWND			  m_hWnd[5];             // ��ʾ���ھ��� | display window handle

    bool canDragWindow{false};
    QPoint clickPos{};
    int edgeDistance = 50;
protected:
    void mousePressEvent(QMouseEvent *e) override
    {
        if (e->button() == Qt::LeftButton)
        {
            // 检查鼠标是否点击在窗口边缘范围内
            if (isInEdgeRange(e->pos()))
            {
                clickPos = e->pos();
                canDragWindow = true;  // 允许拖动窗口
            }
        }
    }

    void mouseReleaseEvent(QMouseEvent *e) override
    {
        // 松开鼠标时，重置拖动状态
        if (e->button() == Qt::LeftButton)
        {
            canDragWindow = false;
        }
    }

    void mouseMoveEvent(QMouseEvent *e) override
    {

        // 只有在左键按下且在边缘范围内点击时才能拖动窗口
        if (e->buttons() & Qt::LeftButton && canDragWindow)
        {
            move(e->pos() + pos() - clickPos);
        }
    }

    void closeEvent(QCloseEvent *event) override
    {
        this->hide();  // 隐藏窗口而不是关闭
        event->ignore();  // 忽略关闭事件，防止窗口销毁
    }

};

#endif // FOURANGLEDISPLAYWIDGET_H
