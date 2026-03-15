#ifndef GLOBAL_H
#define GLOBAL_H

#include <QObject>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <filesystem>


// 生成时间戳字符串
std::string generateTimestamp();


namespace Globals {
extern std::string FOURPATH;
extern std::string NORMALPATH;
}

#endif // GLOBAL_H
