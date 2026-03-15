#include "global.h"

std::string generateTimestamp()
{
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);//转换为时间戳（秒级）

    std::ostringstream oss; // 字符串流，用于格式化时间
    oss << std::put_time(std::localtime(&in_time_t), "%Y%m%d_%H%M%S");
    return oss.str();// 返回格式化后的时间字符串
}

namespace Globals {
std::string FOURPATH = "output_img";
std::string NORMALPATH = "normal";
}
