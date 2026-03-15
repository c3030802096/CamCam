#ifndef SAVEIMAGETHREAD_H
#define SAVEIMAGETHREAD_H

#include <QObject>
#include <QThread>
#include <opencv2/opencv.hpp>
#include <chrono>
#include <sstream>
#include <iomanip>
#include "CammerWidget.h"
#include <filesystem>
#include "global.h"
//chrono(时间处理)、sstream(字符串流)、iomanip(格式化)、filesystem(文件系统操作)
class SaveImageThread : public QThread
{
    Q_OBJECT
public:
    explicit SaveImageThread(CFrameInfo frameInfo, PLType TPYE, QString img, std::string _time,QObject* parent = nullptr);

    CFrameInfo _frameInfo;//存储图像帧信息的自定义结构
    PLType _TYPE;//图像类型枚举
    QString _img;//图像相关的字符串信息
    std::string _time;


    //jpg
    bool saveImageToJpgWithOpenCV(const CFrameInfo &frameInfo,PLType TYPE);
    bool saveImageToJpgWithOpenCV(const CFrameInfo &frameInfo);
    // // 生成时间戳字符串
    // std::string generateTimestamp() {
    //     auto now = std::chrono::system_clock::now();
    //     auto in_time_t = std::chrono::system_clock::to_time_t(now);

    //     std::ostringstream oss;
    //     oss << std::put_time(std::localtime(&in_time_t), "%Y%m%d_%H%M%S");
    //     return oss.str();
    // }

protected:
    void run() override {
        // 执行保存图片的操作
        saveImageToJpgWithOpenCV(_frameInfo,_TYPE);

    }

signals:
};

#endif // SAVEIMAGETHREAD_H
