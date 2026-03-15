#include "saveimagethread.h"



SaveImageThread::SaveImageThread(CFrameInfo frameInfo, PLType TPYE, QString img, std::string time, QObject *parent)
    : QThread(parent), _frameInfo(frameInfo),_TYPE(TPYE),_img(img),_time(time)
{

}

bool SaveImageThread::saveImageToJpgWithOpenCV(const CFrameInfo &frameInfo, PLType TYPE)

{
    // 获取图像宽高和数据
    int width = frameInfo.m_nWidth;
    int height = frameInfo.m_nHeight;
    unsigned char* pImageData = frameInfo.m_pImageBuf;  // 图像数据

    // 创建 OpenCV Mat 对象
    cv::Mat grayImage(height, width, CV_8UC1, pImageData);//表示每个像素的每个通道是8 位无符号整数  表示图像是单通道（灰度图）。指向图像原始数据缓冲区的指针
    //类似的还有 CV_8UC3（8 位无符号、3 通道，如 RGB 图）、CV_32FC1（32 位浮点、单通道）等。
    // 将单通道图像转换为三通道图像
    cv::Mat colorImage;
    cv::cvtColor(grayImage, colorImage, cv::COLOR_GRAY2BGR);

    std::string type;
    switch (_TYPE)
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


    std::string outputFolder = "output_img";
    if(Globals::FOURPATH == ""){
        if (!std::filesystem::exists(outputFolder)) {
            std::filesystem::create_directory(outputFolder);
        }
    }else {
        outputFolder = Globals::FOURPATH;
        if (!std::filesystem::exists(outputFolder)) {
            std::filesystem::create_directory(outputFolder);
        }
    }

    // 生成唯一的文件名
    // std::string timestamp = generateTimestamp();

    std::string filename = outputFolder + "/" + type + "_" + _time +"."+_img.toStdString();

    // 保存为选中格式
    if (cv::imwrite(filename, colorImage)) {
        std::cout << "Image saved successfully as " << filename << std::endl;
        return true;
    } else {
        std::cout << "Failed to save image!" << std::endl;
        return false;
    }
}

bool SaveImageThread::saveImageToJpgWithOpenCV(const CFrameInfo &frameInfo)
{
    // 获取图像宽高和数据
    int width = frameInfo.m_nWidth;
    int height = frameInfo.m_nHeight;
    unsigned char* pImageData = frameInfo.m_pImageBuf;  // 图像数据

    // 创建 OpenCV Mat 对象
    cv::Mat grayImage(height, width, CV_8UC1, pImageData);

    // 将单通道图像转换为三通道图像
    cv::Mat colorImage;
    cv::cvtColor(grayImage, colorImage, cv::COLOR_GRAY2BGR);

    // 创建output_img文件夹
    std::string outputFolder = "output_img";
    if(Globals::FOURPATH == ""){
        if (!std::filesystem::exists(outputFolder)) {
            std::filesystem::create_directory(outputFolder);
        }
    }else {
        outputFolder = Globals::FOURPATH;
        if (!std::filesystem::exists(outputFolder)) {
            std::filesystem::create_directory(outputFolder);
        }
    }


    // 生成统一的时间戳
    std::string timestamp = generateTimestamp();

    // 类型数组，表示四种角度
    std::vector<PLType> angles = {PLType::PL_TYPE_I0, PLType::PL_TYPE_I45, PLType::PL_TYPE_I90, PLType::PL_TYPE_I135};
    std::vector<std::string> angleStrings = {"0", "45", "90", "135"};

    // 循环保存四张图片
    for (size_t i = 0; i < angles.size(); ++i) {
        std::string filename = outputFolder + "/" + angleStrings[i] + "_" + timestamp + ".jpg";

        // 保存图片
        if (cv::imwrite(filename, colorImage)) {
            std::cout << "Image saved successfully as " << filename << std::endl;
        } else {
            std::cout << "Failed to save image: " << filename << std::endl;
        }
    }

    return true;
}
