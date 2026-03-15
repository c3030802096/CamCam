#include "qsettings.h"
#include "widget.h"
#include <QApplication>
#include <codecvt>
#include "MenuWidget.h"
#include <global.h>

int main(int argc, char *argv[])
{

    QApplication a(argc, argv);

    // 设置全局样式表
    a.setStyleSheet(R"(
        * {
            color: white;         /* 设置全局字体颜色为白色 */
        }
        QTableWidget {
            background-color: #2d2d2d; /* 表格背景色 */
            color: white;             /* 表格字体颜色 */
            gridline-color: #444444;  /* 网格线颜色 */
        }
        QHeaderView::section {
            background-color: #444444; /* 标题背景色 */
            color: white;              /* 标题字体颜色 */
            padding: 4px;
            border: 1px solid #2d2d2d; /* 边框颜色 */
        }
        QTableCornerButton::section {
            background-color: #444444; /* 左上角按钮背景色 */
            border: 1px solid #2d2d2d; /* 左上角按钮边框 */
        }
        QMessageBox QLabel {
        color: black; /* 只把QMessageBox里的文字颜色设为黑色 */
        }



    QMessageBox QPushButton:hover {
        background-color: #e1e1e1;       /* 鼠标悬停时颜色变深一点 */
    }

    QMessageBox QPushButton:pressed {
        background-color: #d4d4d4;       /* 鼠标按下时颜色再深一点 */
    }


    )");

    // 定义配置文件路径
    QString iniFilePath = QCoreApplication::applicationDirPath() + "/config.ini";

    // 创建 QSettings 对象
    QSettings settings(iniFilePath, QSettings::IniFormat);

    // 设置分组并提取字段值
    settings.beginGroup("path");  // 进入 [exe] 部分
    Globals::NORMALPATH = settings.value("normal").toString().toStdString();
    Globals::FOURPATH = settings.value("four").toString().toStdString();
    settings.endGroup();  // 退出 [exe] 部分


    MenuWidget w;
    w.show();
    return a.exec();
}
// 主程序

