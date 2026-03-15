#include "previewlabel.h"

PreviewLabel::PreviewLabel(QWidget *parent)
    : QLabel(parent) {
    // 构造函数
}

void PreviewLabel::setPixmap(const QPixmap &pixmap) {
    // 保存原始的、高分辨率的图片
    originalPixmap = pixmap;

    // 请求一次完整的重绘
    update();
}

// 核心：重写paintEvent，实现自定义绘制
void PreviewLabel::paintEvent(QPaintEvent *event) {
    // 如果没有图片，就执行基类的默认行为
    if (originalPixmap.isNull()) {
        QLabel::paintEvent(event);
        return;
    }

    QPainter painter(this);
    // 开启抗锯齿和高质量缩放，让图片更平滑
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    // 1. 将原始大图(originalPixmap)缩放到适合当前控件的尺寸(this->size())
    //    同时保持图片的原始宽高比 (Qt::KeepAspectRatio)
    QPixmap scaledPixmap = originalPixmap.scaled(this->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);

    // 2. 计算坐标，使得缩放后的图片能在控件内居中显示
    int x = (this->width() - scaledPixmap.width()) / 2;
    int y = (this->height() - scaledPixmap.height()) / 2;

    // 3. 将缩放后(scaledPixmap)的图片绘制到计算好的居中坐标上
    painter.drawPixmap(x, y, scaledPixmap);
}

// 当控件尺寸变化时，触发重绘
void PreviewLabel::resizeEvent(QResizeEvent *event) {
    QLabel::resizeEvent(event);
    // 调用 update() 会间接触发 paintEvent, 从而使用新的尺寸重新缩放和绘制图片
    update();
}

// 双击事件，用于弹窗显示原始大图
void PreviewLabel::mouseDoubleClickEvent(QMouseEvent *event) {
    if (originalPixmap.isNull()) {
        return;
    }

    QDialog *previewDialog = new QDialog(this->window());
    previewDialog->setAttribute(Qt::WA_DeleteOnClose);
    previewDialog->setWindowTitle("Image Preview");
    previewDialog->resize(800, 600);

    QLabel *previewImage = new QLabel(previewDialog);
    previewImage->setPixmap(originalPixmap.scaled(previewDialog->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    previewImage->setAlignment(Qt::AlignCenter);

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(previewImage);
    previewDialog->setLayout(layout);

    previewDialog->show();
}
