#include "qlabel.h"
#include <QWidget>
#include <QPainter>
#include <opencv2/opencv.hpp>
#include <QImage>
#include <QTextBrowser>
class OpenCVWidget : public QWidget
{
    Q_OBJECT

public:
    OpenCVWidget(QWidget* parent = nullptr);

    void setImage(const cv::Mat& mat);

    void set2label(const QImage& img) {
        m_image = img;
        update();
    }

protected:
    void paintEvent(QPaintEvent* event) override;

    void resizeEvent(QResizeEvent* event) override
    {
        // 当窗口大小变化时，调用父类的 resizeEvent
        QWidget::resizeEvent(event);

        // 触发重新绘制图像（窗口大小变化时，图像会自动重新缩放）
        update();
    }

private:
    QImage m_image;
    QLabel *m_infoLabel;  // 用于显示信息的标签
    QTextBrowser *m_textBrowser;
    QImage matToQImage(const cv::Mat& mat);
};
