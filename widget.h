#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QTimer>
#include "IMVAPI/IMVApi.h"
#include "qcombobox.h"
#include <QTableWidgetItem>
#include "FiveImageDisplay.h"
#include "qprocess.h"
#include <opencv2/opencv.hpp>
#include "detectionwidget.h"
#include "qpushbutton.h"
#include <QProcess>

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

    DetectionWidget * op = nullptr;

    // // 设置 Python 解释器和脚本路径
    // QString pythonPath = ""; // 或者 "python3" 根据你的系统配置
    // QString scriptPath = "";

private slots:
    void on_comboBox_currentIndexChanged(int index);

    void on_pushButton_Open_clicked();

    void on_pushButton_Close_clicked();

    void on_pushButton_Start_clicked();

    void on_pushButton_Stop_clicked();

    void on_pushButton_Cut_clicked();

    void onTimerStreamStatistic();
    void on_tableWidget_cellChanged(int row, int column);

    //设置自动曝光
    void setExposeAuto(int index);
    //设置降噪
    void setDenoisingEnabled(int index);

    void on_pushButton_FiveImage_clicked();

    void on_pushButton_Save_clicked();

    // void on_carmer1Btn_clicked();

    // void on_carmer2Btn_clicked();

    // void on_detectBtn_clicked();

private:
    Ui::Widget *ui;
    IMV_DeviceList m_deviceInfoList;	// 发现的相机列表 | List of cameras found
    QTimer         m_staticTimer;				// 定时器，定时刷新状态栏信息 | Timer, refresh status bar information regularly
    QList<QPushButton*> btns;
    QTableWidgetItem* TWI_ExposeTime;
    QComboBox       * TWI_ExposeAuto;
    QTableWidgetItem* TWI_Gain;
    QTableWidgetItem* TWI_AcquisitionFrameRate;
    QComboBox       * TWI_DenoisingEnabled;
    QTableWidgetItem* TWI_Denoising;

    double _ExposeTime;
    double _Gain;
    double _AcquisitionFrameRate;
    int64_t    _DenoisingValue;

    FiveImageDisplay*  m_pDisplayWidget; // 指向输出五角度图的弹出

    // QProcess *carmer1;  // 用于启动外部程序的 QProcess 对象
    // QProcess *carmer2;
    // QProcess *detection;

    QString BTNCLICKED_STY =
        "QPushButton {"
        "    background-color: rgb(50, 170, 255);"  // 正常状态
        "    border: 2px solid rgb(30, 150, 240);"  // 可选：边框
        "    border-radius: 5px;"                  // 可选：圆角
        "    color: white;"                        // 可选：文字颜色
        "}"
        "QPushButton:pressed {"
        "    background-color: rgb(30, 50, 255);"  // 按下状态
        "}"
        "QPushButton:disabled {"
        "    background-color: rgb(200, 200, 200);" // 禁用状态
        "    color: gray;"                           // 禁用文字颜色
        "    border: 2px solid rgb(150, 150, 150);"  // 禁用状态边框
        "}";


private:
    void  initUi();
    void  initCameraSetting();

protected:
    void closeEvent(QCloseEvent* event) override;

};
#endif // WIDGET_H
