#ifndef PREVIEWLABEL_H
#define PREVIEWLABEL_H

#include <QLabel>
#include <QPixmap>
#include <QPainter>
#include <QDialog>
#include <QVBoxLayout>
#include <QDebug>
#include <QMouseEvent>
#include <QResizeEvent>

class PreviewLabel : public QLabel {
    Q_OBJECT

public:
    explicit PreviewLabel(QWidget *parent = nullptr);

    // 公共接口，用于设置要显示的原始图片
    void setPixmap(const QPixmap &pixmap);

protected:
    // 重写 paintEvent 来实现自定义的缩放和居中绘制
    void paintEvent(QPaintEvent *event) override;

    // 重写 resizeEvent 以便在窗口缩放时触发重绘
    void resizeEvent(QResizeEvent *event) override;

    // 重写双击事件以预览大图
    void mouseDoubleClickEvent(QMouseEvent *event) override;

private:
    // 存储未经缩放的、高质量的原始图片
    QPixmap originalPixmap;
};

#endif // PREVIEWLABEL_H
