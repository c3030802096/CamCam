#include "opencvwidget.h"
#include <QLayout>
OpenCVWidget::OpenCVWidget(QWidget *parent)
    : QWidget{parent}
{

}

void OpenCVWidget::setImage(const cv::Mat &mat)
{
    // 确保图像是有效的
    if (mat.empty()) {
        qWarning() << "Empty image passed to OpenCVWidget";
        return;
    }


    // 将 OpenCV 的 Mat 转换为 QImage
    QImage img = matToQImage(mat);
    m_image = img;  // 将图像保存到类的成员变量中
    update();  // 请求重绘
}

void OpenCVWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    if (!m_image.isNull())
    {
        // 计算窗口大小
        int widgetWidth = width();
        int widgetHeight = height();

        // 缩放图像以适应窗口
        QImage scaledImage = m_image.scaled(widgetWidth, widgetHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        // int x = (widgetWidth - scaledImage.width()) / 2;
        // int y = (widgetHeight - scaledImage.height()) / 2;
        // 在窗口上绘制缩放后的图像
        painter.drawImage(0, 0, scaledImage);//左上角对齐
    }else
    {
        qWarning() << "No image to display!";
    }
}

QImage OpenCVWidget::matToQImage(const cv::Mat &mat)
{
    if (mat.empty())
    {
        qWarning() << "Empty Mat passed to matToQImage";
        return QImage();
    }

    if (mat.channels() == 1)  // 单通道灰度图
    {
        // data,指向 OpenCV 图像数据的原始内存地址（uchar*类型）。step图像每行的总字节数（步长）
        return QImage(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_Grayscale8);
    }
    else if (mat.channels() == 3)  // 三通道彩色图
    {
        return QImage(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_RGB888).rgbSwapped();
    }
    else
    {
        qWarning() << "Unsupported image format";
        return QImage();
    }
}

