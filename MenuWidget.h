#ifndef MENUWIDGET_H
#define MENUWIDGET_H

#include "qlabel.h"
#include "qpainter.h"
#include "qtextbrowser.h"
#include <QWidget>
#include <QFileDialog>
#include <QVBoxLayout>
#include <QPixmap>
#include <QProcess>
#include <QTimer>
#include <QFileSystemWatcher>
#include <QMessageBox>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts>
#include "previewlabel.h"
//饼图相关的头文件
#include <QtCharts/QChartView>
#include<QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include"IMVAPI/IMVApi.h"
QT_BEGIN_NAMESPACE
namespace name {
class QChart;
}
QT_END_NAMESPACE

class Widget;
namespace Ui {
class MenuWidget;
}

class MenuWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MenuWidget(QWidget *parent = nullptr);
    ~MenuWidget();
    QFileSystemWatcher *folderWatcher;
    QVector<QPushButton*> backbtns;
    QVector<QPushButton*> camerbtns;
    QVector<QPushButton*> shouyebtns;
    bool isred = false;
    Widget* pCamer;
    QTimer * timer;
    QTimer * timer2;
    // QTimer * pixtimer;
    QProcess * camer1;
    QProcess * camer2;
    QProcess * p;
    // 设置 Python 解释器和脚本路径
    QString ppythonPath = "";
    QString pscriptPath = "";

    QProcess * img_p;
    QString img_py = "";
    QString img_sc = "";

    QProcess * h;
    QString hpythonPath = "";
    QString hscriptPath = "";

    QProcess * m;
    QString mpythonPath = "";
    QString mscriptPath = "";

    QProcess * d;
    QString dpythonPath = "";
    QString dscriptPath = "";

    QProcess * r;
    QString rpythonPath = "";
    QString rscriptPath = "";

    QProcess * l;
    QString lpythonPath = "";
    QString lscriptPath = "";
    QString gwockpath = "";

    QProcess *mCam;
    QString workPath = "";
    QString mCampythonPath = "";
    QString mCamscriptPath = "";
    QString mCampixfile = "";


    QString warningmsgPath;
    QString keyword;
    QString pfile;
    QString rfile = "pfile.txt";
    QString mfile = "mfile.txt";
    QString hfile = "hfile.txt";
    QString dfile = "dfile.txt";
    QString lfile = "lfile.txt";

    QString lastContent;  // 存储文件的上次内容
    QString lastContent1;  // 存储文件的上次内容
    QString lastContent2;  // 存储文件的上次内容
    QString lastContent3;  // 存储文件的上次内容
    QString lastContent4;  // 存储文件的上次内容
    QString lastContent5;  // 存储文件的上次内容

    QString pixfile;
    QString pixfile1;
    QString pixfile2;
    QString pixfile3;
    QString pixfile4;
    QString pixfile5;

    void checkFile();
    void CFlie(QString filename,QTextBrowser* ptextBrowser, QString& lastContent, QString keyword);
    void monitorFolder(const QString &folderPath, QTextBrowser *ptextBrowser, QString keyword);
    void startMonitoring(const QString &folderPath, QTextBrowser *ptextBrowser);
    QFileInfoList sortedImages;
    int currentIndex;

    void setFolderPath(const QString &folderPath , PreviewLabel  * lb ,int time);



    void showNextImage(PreviewLabel *lb, int time);

    void combineImages(PreviewLabel *displayLabel) {
        // 打开文件对话框选择四张图片
        QStringList filePaths = QFileDialog::getOpenFileNames(
            this, "Select Four Images", QString(), "Images (*.png *.jpg *.jpeg *.bmp)");

        if (filePaths.size() != 4) {
            QMessageBox::warning(this, "错误", "请选则四张图片");
            return;
        }

        // 加载四张图片
        QVector<QPixmap> pixmaps;
        for (const QString &filePath : filePaths) {
            QPixmap pixmap(filePath);
            if (!pixmap.isNull()) {
                pixmaps.append(pixmap);
            } else {
                // qDebug() << "Failed to load image:" << filePath;
                return;
            }
        }

        // 计算拼接后的图片尺寸（假设每张图片大小相同）
        int width = pixmaps[0].width();
        int height = pixmaps[0].height();
        QPixmap combinedPixmap(width * 2, height * 2); // 2x2 拼接
        combinedPixmap.fill(Qt::white); // 背景填充为白色

        // 使用 QPainter 绘制图片
        QPainter painter(&combinedPixmap);
        painter.drawPixmap(0, 0, pixmaps[0]);                  // 第一张图（左上）
        painter.drawPixmap(width, 0, pixmaps[1]);              // 第二张图（右上）
        painter.drawPixmap(0, height, pixmaps[2]);             // 第三张图（左下）
        painter.drawPixmap(width, height, pixmaps[3]);         // 第四张图（右下）
        painter.end();

        // 将拼接后的图片设置到 QLabel 显示
        // displayLabel->setPixmap(combinedPixmap.scaled(displayLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        // qDebug() << "Combined image displayed.";
        displayLabel->setPixmap(combinedPixmap);
    }


    void img_send(){
        // 1. 选择文件夹
        QString folderPath = QFileDialog::getExistingDirectory(
            this,
            "选择文件夹",
            QDir::homePath(),
            QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
            );

        if (folderPath.isEmpty()) {
            qDebug() << "用户取消了选择";
            return;
        }

        QProcess process;
        QString pythonPath = img_py;  // 或指定完整路径如 "C:/Python39/python.exe"
        QString scriptPath = img_sc;  // 确保脚本在可执行文件同级目录或使用绝对路径

        // 3. 启动进程
        process.start(pythonPath, QStringList() << scriptPath <<"-ld"<< folderPath);

        // 4. 等待进程完成
        if (!process.waitForFinished()) {
            qDebug() << "执行失败:" << process.errorString();
            return;
        }

        // 5. 获取输出
        QByteArray output = process.readAllStandardOutput();
        QByteArray error = process.readAllStandardError();

        qDebug() << "Python脚本输出:\n" << output;
        if (!error.isEmpty()) {
            qDebug() << "错误信息:" << error;
        }
    };

private slots:
    void on_polarisBtn_clicked();

    void on_hyperspectralBtn_clicked();

    void on_multipleBtn_clicked();

    void on_recoverBtn_clicked();

    void on_defectsBtn_clicked();

    void on_pOpenBtn_clicked();

    void on_pDetectBtn_clicked();

    void on_pCamerBtn_clicked();

    void on_hCamerBtn_clicked();

    void on_mCamerBtn_clicked();

    void on_mOpenBtn_clicked();

    void on_mDetectBtn_clicked();

    void on_hOpenBtn_clicked();

    void on_hDetectBtn_clicked();

    void on_dOpenBtn_clicked();

    void on_dDetectBtn_clicked();

    void on_rOpenBtn_clicked();

    void on_rDetectBtn_clicked();

    void on_fourBtn_clicked();

    void on_settingBtn_clicked();

    void on_normalBtn_clicked();


    void on_louyouBtn_clicked();

    void on_lOpenBtn_clicked();


    void on_lDetectBtn_clicked();

    void toggleStream();
    void updateFrame(const QImage &img);

    void on_hDT_Btn_clicked();

    void on_mDT_Btn_clicked();

    void on_rDT_Btn_clicked();

    void on_dDT_Btn_clicked();

    void on_lDT_Btn_clicked();

    void on_pDT_Btn_clicked();

private:
    Ui::MenuWidget *ui;

    QChart *m_statusChart;
    QPieSeries *m_statusSeries;
    //初始化图表和更新图标的方法
    void initStatusChart();
    void updateCameraStatus();

    //检查各个相机的在线状态的方法
    bool isPolarizationCameraOnline();
    bool isMultiApertureCameraOnline();
    bool isHyperspectralCameraOnline();



    QChartView *chartView;
    QChart *chart;
    QLineSeries *series;

    void plotSpectrum(const QVector<double> &wavelengths, const QVector<QVector<double>> &allReflectances);



    void openImage(PreviewLabel  * label) {
        // 打开文件对话框选择图片
        QString filePath = QFileDialog::getOpenFileName(
            this,
            "选择图片",
            QDir::currentPath(),
            "图片文件 (*.png *.jpg *.bmp)"
            );

        // 如果用户选择了文件，则加载并显示
        if (!filePath.isEmpty()) {
            QPixmap pixmap(filePath);
            if (!pixmap.isNull()) {
                // 这里的 label 已经是 PreviewLabel* 类型
                // 它会正确调用我们重写的 setPixmap 方法，触发 paintEvent
                label->setPixmap(pixmap);
            } else {
                // 注意：因为我们重写的 setPixmap 不处理文本，所以这里需要调用基类的方法来显示错误文本
                label->setText("无法加载图片");
            }
        }
    }
    QString BTNCLICKED_STY0 =
        "QPushButton {"
        "    /* --- 正常状态 (浅蓝色) --- */"
        "    background-color: #77b0e1;"    /* 一个清爽、现代的浅蓝色 */
        "    border-radius: 5px;"
        "    color: white;"
        "    padding: 5px;"                           /* 增加一点内边距，让文字不贴边 */
        "}"
        "QPushButton:hover {"
        "    /* --- 悬停状态 (更亮的蓝色) --- */"
        "    background-color: #3899ee;"
        "}"
        "QPushButton:pressed {"
        "    /* --- 按下状态 (最亮的蓝色) --- */"
        "    background-color:#198bef ;"
        "}"
        "QPushButton:disabled {"
        "    /* --- 禁用状态 (灰色) --- */"
        "    background-color: rgb(200, 200, 200);"
        "    border: 1px solid rgb(180, 180, 180);"
        "    color: rgb(128, 128, 128);"
        "}";


        QString BTNCLICKED_STY_back =
        "QPushButton {"
        "    border-image: url(:/images/imgs/back.png);" /* 替换为你的正常状态图片路径 */
        "    border: none;"
        "}"
        "QPushButton:hover {"
        "border-image: url(:/images/imgs/back_hoven.png);" /* 替换为你的悬停状态图片路径 */
        "}"
        "QPushButton:pressed {"
        "border-image: url(:/images/imgs/back_pressed.png);" /* 替换为你的按下状态图片路径 */
        "}";
    QString BTNCLICKED_STY =
        "QPushButton {"
        "    border-image: url(:/images/imgs/btn.png);"
        "    border: none;"
        // "    min-width: 50px;"    /* 目标宽度 */
        // "    max-width: 50px;"
        // "    min-height: 80px;"   /* 目标高度 */
        // "    max-height: 80px;"
        "    color: white;"
        "    font-size: 13pt;"     /* **重要：为小按钮调整字体大小** */
        "    padding: 0px;"       /* 通常为0，除非你想微调文字和边缘的距离 */
        "}"
        "QPushButton:hover {"
        "    border-image: url(:/images/imgs/btn_hover.png);" /* 替换为你的正常状态图片路径 */
        "}"
        "QPushButton:pressed {"
        "    border-image: url(:/images/imgs/btn_pressed.png);" /* 替换为你的正常状态图片路径 */
        "}"
        "QPushButton:disabled {"
        "    background-image: url(:/images/imgs/btn.png);" /* 替换为你的禁用状态图片路径 */
        "    color: grey;"
        "}";


        // "QPushButton {"
        // "    background-color: rgb(0, 147, 221);"  // 正常状态
        // "    border: 2px solid rgb(30, 150, 240);"  // 可选：边框
        // "    border-radius: 5px;"                  // 可选：圆角
        // "    color: white;"                        // 可选：文字颜色
        // "}"
        // "QPushButton:pressed {"
        // "    background-color: rgb(0, 107, 160);"  // 按下状态
        // "}"
        // "QPushButton:disabled {"
        // "    background-color: rgb(200, 200, 200);" // 禁用状态
        // "    color: gray;"                           // 禁用文字颜色
        // "    border: 2px solid rgb(150, 150, 150);"  // 禁用状态边框
        // "}";


    // QString BTNCLICKED_STY1 =
    //     "QPushButton {"
    //     "    background-color: rgb(50, 170, 255);"  // 正常状态
    //     "    border: 2px solid rgb(30, 150, 240);"  // 可选：边框
    //     "    border-radius: 5px;"                  // 可选：圆角
    //     "    color: white;"                        // 可选：文字颜色
    //     "}"
    //     "QPushButton:pressed {"
    //     "    background-color: rgb(30, 50, 255);"  // 按下状态
    //     "}"
    //     "QPushButton:disabled {"
    //     "    background-color: rgb(200, 200, 200);" // 禁用状态
    //     "    color: gray;"                           // 禁用文字颜色
    //     "    border: 2px solid rgb(150, 150, 150);"  // 禁用状态边框
    //     "}";


};

#endif // MENUWIDGET_H
