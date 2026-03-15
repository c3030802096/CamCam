#ifndef DETECTIONWIDGET_H
#define DETECTIONWIDGET_H

#include "qdir.h"
#include "qthread.h"
#include <QWidget>
#include <filesystem>
#include <opencv2/opencv.hpp>
#include <QFile>

namespace Ui {
class DetectionWidget;
}

class DetectionWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DetectionWidget(QWidget *parent = nullptr);
    ~DetectionWidget();

    QString fourimgPath;
    QString detecetimgPath;
    QString warningmsgPath;
    QString filename;

    QTimer * timer;
    QTimer* timer2;
    QTimer* timer3;

    QString filePath = "";
    QString lastContent;  // 存储文件的上次内容
    bool isred = true;
    cv::Mat saveimg;
    QImage pix;
    void setImg(const cv::Mat &mat);

    void saveTextToFile();

    void saveImg();
    void setTextBrowser(QString str);


    void safeRemove(const QString &imagePath, int retries = 5, int waitTime = 1) {
        int attempt = 0;
        while (attempt < retries) {
            QFile file(imagePath);
            if (file.exists()) {
                if (file.remove()) {
                    return;
                } else {
                    attempt++;
                    QThread::sleep(waitTime);  // Wait for a while before retrying
                }
            } else {
                qDebug() << "File does not exist:" << imagePath;
                return;
            }
        }
        qDebug() << "Failed to remove file after" << retries << "attempts:" << imagePath;
    }

    void safeMove(const QString &sourcePath, const QString &destDir, int retries = 5, int waitTime = 1) {
        int attempt = 0;
        QFile file(sourcePath);

        // 确保目标文件夹存在
        QDir dir(destDir);
        if (!dir.exists()) {
            if (!dir.mkpath(".")) {  // 创建目标文件夹
                qDebug() << "Failed to create destination directory:" << destDir;
                return;
            }
        }

        // 构建目标路径
        QString destPath = dir.filePath(QFileInfo(file).fileName());

        while (attempt < retries) {
            if (!file.exists()) {
                qDebug() << "Source file does not exist:" << sourcePath;
                return;
            }

            // 检查目标路径是否存在同名文件
            if (QFile::exists(destPath)) {
                qDebug() << "Target file already exists, removing:" << destPath;
                if (!QFile::remove(destPath)) {  // 删除同名文件
                    qDebug() << "Failed to remove existing file:" << destPath;
                    return;
                }
            }

            // 尝试移动文件
            if (file.rename(destPath)) {
                qDebug() << "Successfully moved file to:" << destPath;
                return;
            } else {
                attempt++;
                qDebug() << "Failed to move file. Attempt" << attempt << "of" << retries;
                QThread::sleep(waitTime);  // 等待指定时间后重试
            }
        }

        qDebug() << "Failed to move file after" << retries << "attempts:" << sourcePath << "to" << destPath;
    }

    void manageFolderImages(const QString &folderPath, int maxImages) {
        QDir dir(folderPath);

        // 仅匹配图片文件类型
        QStringList filters;
        filters << "*.jpg" << "*.jpeg" << "*.png" << "*.bmp" << "*.tiff";
        dir.setNameFilters(filters);

        // 获取文件列表，并按修改时间排序
        QFileInfoList fileList = dir.entryInfoList(QDir::Files, QDir::Time);

        // 检查图片数量
        if (fileList.size() > maxImages) {
            int filesToDelete = fileList.size() - maxImages;

            // 删除最早的文件
            for (int i = 0; i < filesToDelete; ++i) {
                QFile file(fileList.last().absoluteFilePath());
                if (file.remove()) {
                    qDebug() << "Deleted file:" << file.fileName();
                } else {
                    qDebug() << "Failed to delete file:" << file.fileName();
                }
                fileList.removeLast(); // 更新列表
            }
        }
    }

    void checkFile();

    void updateImage();

    void checkImage();

private slots:
    void on_SaveBtn_clicked();

private:
    Ui::DetectionWidget *ui;
};

#endif // DETECTIONWIDGET_H
