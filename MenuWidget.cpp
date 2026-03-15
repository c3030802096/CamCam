#include "MenuWidget.h"
#include "qsettings.h"
#include "ui_MenuWidget.h"
#include "widget.h"
#include <QDateTime> // 用于获取当前时间
#include "global.h"
#include <QMessageBox>
#include "QXlsx-master\QXlsx\header\xlsxdocument.h"
#include <QTextCodec>
#include <QProcess>
#include <opencv2/videoio.hpp>
bool isFirstRead = true; // 标志是否是首次读取


MenuWidget::MenuWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MenuWidget)
    ,m_statusChart(nullptr)
    ,m_statusSeries(nullptr)
{
    ui->setupUi(this);
    setWindowTitle("装备状态多模态视觉检测系统");
    backbtns = {ui->dBackBtn, ui->hBackBtn, ui->mBackBtn, ui->pBackBtn, ui->rBackBtn ,ui->lBackBtn, ui->settingbackBtn};
    camerbtns = {
                ui->dOpenBtn,ui->rOpenBtn,ui->mOpenBtn,ui->hOpenBtn,ui->pOpenBtn,ui->lOpenBtn,
                ui->rDetectBtn, ui->mDetectBtn, ui->hDetectBtn, ui->pDetectBtn, ui->dDetectBtn,ui->lDetectBtn,
                ui->pCamerBtn, ui->mCamerBtn , ui->hCamerBtn, ui->settingbackBtn, ui->fourBtn, ui->normalBtn,
                ui->dDT_Btn,ui->hDT_Btn,ui->mDT_Btn,ui->pDT_Btn,ui->rDT_Btn,ui->lDT_Btn};
    shouyebtns={ui->polarisBtn,ui->louyouBtn,ui->hyperspectralBtn,ui->multipleBtn,ui->recoverBtn};
    for(auto btn:shouyebtns){
        btn->setStyleSheet(BTNCLICKED_STY0);
    }

    for(auto btn : backbtns) {
        btn->setStyleSheet(BTNCLICKED_STY_back);
        connect(btn,&QPushButton::clicked,[=](){
            QPixmap nullPixmap;

            // 清空“偏振相机”页面的两个 PreviewLabel
            ui->pOpenLb->setPixmap(nullPixmap);
            ui->pDetectLb->setPixmap(nullPixmap);

            // 清空“多孔径”页面的两个 PreviewLabel
            ui->mOpenLb->setPixmap(nullPixmap);
            ui->mDetectLb->setPixmap(nullPixmap);

            // 清空“高光谱”页面的 PreviewLabel (hOpenLb 是光谱图，不需要清空)
            ui->hDetectLb->setPixmap(nullPixmap);

            // 清空“钢丝绳检测”页面的两个 PreviewLabel
            ui->rOpenLb->setPixmap(nullPixmap);
            ui->rDetectLb->setPixmap(nullPixmap);

            // 清空“缺陷检测”页面的两个 PreviewLabel
            ui->dOpenLb->setPixmap(nullPixmap);
            ui->dDetectLb->setPixmap(nullPixmap);

            // 清空“漏油检测”页面的两个 PreviewLabel
            ui->lOpenLb->setPixmap(nullPixmap);
            ui->lDetectLb->setPixmap(nullPixmap);

            ui->stackedWidget->setCurrentIndex(0);
        });
    }

    for(auto btn : camerbtns) {
        btn->setStyleSheet(BTNCLICKED_STY);
    }

    ui->stackedWidget->setCurrentIndex(0);


    // ui->hyperspectralBtn->hide();
    // ui->louyouBtn->hide();
    // ui->recoverBtn->hide();

    pCamer = new Widget();

    camer1 = new QProcess(this);
    camer2 = new QProcess(this);

    mCam = new QProcess(this);

    p = new QProcess(this);
    m = new QProcess(this);
    h = new QProcess(this);
    r = new QProcess(this);
    d = new QProcess(this);
    l = new QProcess(this);
    // 定义配置文件路径
    QString iniFilePath = QCoreApplication::applicationDirPath() + "/config.ini";

    // 创建 QSettings 对象
    QSettings settings(iniFilePath, QSettings::IniFormat);

    // 设置分组并提取字段值
    settings.beginGroup("polaris");  // 进入 [exe] 部分
    ppythonPath = settings.value("pythonPath").toString();
    pscriptPath = settings.value("scriptPath").toString();
    pixfile = settings.value("pixfile").toString();
    pfile = settings.value("infofile").toString();
    keyword = settings.value("keyword").toString();
    settings.endGroup();  // 退出 [exe] 部分

    settings.beginGroup("multiple");  // 进入 [exe] 部分
    mpythonPath = settings.value("pythonPath").toString();
    mscriptPath = settings.value("scriptPath").toString();
    pixfile1  = settings.value("pixfile").toString();
    mfile = settings.value("infofile").toString();
    settings.endGroup();  // 退出 [exe] 部分

    settings.beginGroup("hyper");  // 进入 [exe] 部分
    hpythonPath = settings.value("pythonPath").toString();
    hscriptPath = settings.value("scriptPath").toString();
    pixfile2  = settings.value("pixfile").toString();
    hfile = settings.value("infofile").toString();
    settings.endGroup();  // 退出 [exe] 部分

    settings.beginGroup("defect");  // 进入 [exe] 部分
    dpythonPath = settings.value("pythonPath").toString();
    dscriptPath = settings.value("scriptPath").toString();
    pixfile3  = settings.value("pixfile").toString();
    dfile = settings.value("infofile").toString();
    settings.endGroup();  // 退出 [exe] 部分

    settings.beginGroup("gangsi");  // 进入 [exe] 部分
    rpythonPath = settings.value("pythonPath").toString();
    rscriptPath = settings.value("scriptPath").toString();
    pixfile4  = settings.value("pixfile").toString();
    rfile = settings.value("infofile").toString();
    gwockpath = settings.value("workpath").toString();
    settings.endGroup();  // 退出 [exe] 部分

    settings.beginGroup("louyou");  // 进入 [exe] 部分
    lpythonPath = settings.value("pythonPath").toString();
    lscriptPath = settings.value("scriptPath").toString();
    pixfile5  = settings.value("pixfile").toString();
    lfile = settings.value("infofile").toString();
    settings.endGroup();  // 退出 [exe] 部分

    settings.beginGroup("mutilCam");  // 进入 [exe] 部分
    workPath = settings.value("workPath").toString();
    mCampythonPath = settings.value("pythonPath").toString();
    mCamscriptPath = settings.value("scriptPath").toString();
    mCampixfile = settings.value("pixfile").toString();
    // pixfile5  = settings.value("pixfile").toString();
    // lfile = settings.value("infofile").toString();
    settings.endGroup();  // 退出 [exe] 部分


    settings.beginGroup("img");  // 进入 [exe] 部分
    img_py = settings.value("pythonPath").toString();
    img_sc = settings.value("scriptPath").toString();
    settings.endGroup();  // 退出 [exe] 部分

    // settings.beginGroup("waringmessage");  // 进入 [exe] 部分
    // warningmsgPath = settings.value("path").toString();
    // filename = settings.value("name").toString();
    // settings.endGroup();  // 退出 [exe] 部分


    timer = new QTimer(this);
    timer->setInterval(1000);
    timer2 = new QTimer(this);
    timer2->setInterval(1000);
    // pixtimer = new QTimer(this);

    connect(timer,&QTimer::timeout,this,&MenuWidget::checkFile);
    connect(timer2,&QTimer::timeout,[=](){
        if(isred){
            ui->warningLb->setStyleSheet("background-color: black; border-radius: 15px;");
            isred = false;
        } else {
            ui->warningLb->setStyleSheet("background-color: red; border-radius: 15px;");
            isred = true;
        }
    });
    timer->start();

    ui->warningLb->setStyleSheet("background-color: green; border-radius: 15px;");



    // 设置分组并提取字段值
    settings.beginGroup("path");  // 进入 [exe] 部分
    auto n = settings.value("normal").toString();
    auto f = settings.value("four").toString();
    settings.endGroup();  // 退出 [exe] 部分

    ui->fourlb->setText(n);
    ui->normalLb->setText(f);

    folderWatcher = new QFileSystemWatcher(this);
    connect(folderWatcher, &QFileSystemWatcher::directoryChanged,[=](){

    });

    ui->polarisBtn->setCheckable(true);
    ui->hyperspectralBtn->setCheckable(true);
    ui->multipleBtn->setCheckable(true);
    ui->recoverBtn->setCheckable(true);
    ui->defectsBtn->setCheckable(true);
    ui->louyouBtn->setCheckable(true);


    ui->polarisBtn->setAutoExclusive(true);
    ui->hyperspectralBtn->setAutoExclusive(true);
    ui->multipleBtn->setAutoExclusive(true);
    ui->recoverBtn->setAutoExclusive(true);
    ui->defectsBtn->setAutoExclusive(true);
    ui->louyouBtn->setAutoExclusive(true);

    // ui->stackedWidget->widget(0)->setStyleSheet(
    //     "QWidget {"
    //     "    background-color: qlineargradient("
    //     "        spread: pad, "
    //     "        x1: 0, y1: 0, "
    //     "        x2: 1, y2: 0, "
    //     "        stop: 0 rgba(32, 32, 83, 244), "
    //     "        stop: 1 rgba(255, 255, 255, 255)"
    //     "    );"
    //     "}"
    //     );

    startMonitoring(pfile,ui->ptextBrowser);
    startMonitoring(rfile,ui->rtextBrowser);
    startMonitoring(hfile,ui->htextBrowser);
    startMonitoring(mfile,ui->mtextBrowser);
    startMonitoring(dfile,ui->dtextBrowser);
    startMonitoring(lfile,ui->ltextBrowser);

    // 创建图表视图
    chart = new QChart();
    chartView = new QChartView(chart);
    chartView = ui->graphicsView;
    chartView->setChart(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    // connect(ui->mCamerBtn, &QPushButton::clicked, this, &MenuWidget::toggleStream);

    ui->label_dkj_bd->setText("多孔径");

    ui->defectsBtn->hide();
    ui->settingBtn->hide();

    //graphicsView_2设置为透明的
    // ui->graphicsView_2->setStyleSheet("background:transparent");
    initStatusChart();
    updateCameraStatus();


}

MenuWidget::~MenuWidget()
{
    delete ui;
    delete pCamer;
}

void MenuWidget::checkFile()
{

    // CFlie(pfile,ui->ptextBrowser,lastContent,keyword);
    // monitorFolder(pfile,ui->ptextBrowser,keyword);
    // monitorFolder(rfile,ui->rtextBrowser,keyword);
    // monitorFolder(hfile,ui->htextBrowser,keyword);
    // monitorFolder(mfile,ui->mtextBrowser,keyword);
    // monitorFolder(dfile,ui->dtextBrowser,keyword);
    // CFlie(rfile,ui->rtextBrowser,lastContent1,"");
    // CFlie(hfile,ui->htextBrowser,lastContent2,"");
    // CFlie(mfile,ui->mtextBrowser,lastContent3,"");
    // CFlie(dfile,ui->dtextBrowser,lastContent4,"");

    setFolderPath(pixfile,ui->pDetectLb,2000);
    setFolderPath(pixfile1,ui->mDetectLb,2000);
    setFolderPath(pixfile2,ui->hDetectLb,2000);
    setFolderPath(pixfile3,ui->dDetectLb,2000);
    setFolderPath(pixfile4,ui->rDetectLb,2000);
    setFolderPath(pixfile5,ui->lDetectLb,2000);

    setFolderPath(mCampixfile,ui->mOpenLb,500);

}
//启动对指定文件夹的监控，并在文件夹内容发生变化时进行处理。
void MenuWidget::startMonitoring(const QString &folderPath, QTextBrowser *ptextBrowser) {
    QFileSystemWatcher *folderWatcher = new QFileSystemWatcher(this);
    folderWatcher->addPath(folderPath);

    // 当文件夹内容变化时更新监控
    connect(folderWatcher, &QFileSystemWatcher::directoryChanged, this, [=]() {
        monitorFolder(folderPath, ptextBrowser,keyword);
    });

    // 初次检查文件夹内容
    monitorFolder(folderPath, ptextBrowser,keyword);
}
//打开文件，读取全部内容（按行分割），如果有更新，则显示到ptextbrowser中
void MenuWidget::CFlie(QString filename, QTextBrowser *ptextBrowser,  QString& lastContent ,QString keyword)
{
    QFile file(filename);//是文件操作类，用于对文件读写等操作

    // 检查文件是否存在
    if (!file.exists()) {
        // qDebug() << "File does not exist. Creating:" << warningmsgPath;
        if (!file.open(QIODevice::WriteOnly)) {  // 创建文件
            // qDebug() << "Failed to create file:" << warningmsgPath;
            return;
        }
        file.close();  // 关闭文件，稍后以读写模式重新打开
    }

    if (file.open(QIODevice::ReadWrite | QIODevice::Text)) {
        QTextStream in(&file);//in读数据 out是写数据
        QString content = in.readAll(); // 读取所有内容

        if(isFirstRead){
            QStringList lines = content.split('\n');  // 按行分割文本
            for (const QString &line : lines) {
                // 添加到 textBrowser 显示
                QString formattedLine = "<span style='color:black'>" + line + "</span>";//<span style='color:black'>"：
                ptextBrowser->append(formattedLine);//HTML 中的 <span> 标签用于对部分文本应用样式，这里通过 style='color:black' 设置文本颜色为黑色
            }//最后的</span>是关闭</span>标签文件
            isFirstRead = false;
            lastContent = content;  // 更新上次读取的内容
        }else{
            // 如果文件内容有变化，打印新内容
            if (content != lastContent) {
                ptextBrowser->clear();

                QStringList lines = content.split('\n');  // 按行分割文本
                for (const QString &line : lines) {
                    // 检查是否包含指定关键词

                    if(keyword == "") {

                    }else{
                        if (line.contains(keyword, Qt::CaseInsensitive)) {
                            qDebug() << "Keyword found:" << keyword << "in line:" << line;
                            timer2->start();
                        }
                    }

                    // 添加到 textBrowser 显示
                    QString formattedLine = "<span style='color:black'>" + line + "</span>";
                    ptextBrowser->append(formattedLine);
                }
                lastContent = content;  // 更新上次读取的内容
            }
        }

    } else {
        qDebug() << "Failed to open file";
    }
}
//监控是否有新的txt文件，在最新的txt文件中实时监控是否有新的内容出现
void MenuWidget::monitorFolder(const QString &folderPath, QTextBrowser *ptextBrowser, QString keyword) {
    static QString lastFilePath; // 记录当前正在监控的文件路径
    static QFile *monitoredFile = nullptr; // 指向当前打开的文件
    static QTimer *fileReadTimer = nullptr; // 用于定时读取文件内容
    static QString lastContent; // 记录上次读取的内容

    QDir dir(folderPath);
    if (!dir.exists()) {
        qDebug() << "Directory does not exist:" << folderPath;
        return;
    }

    // 获取最新的 .txt 文件
    QStringList filters;
    filters << "*.txt";//只筛选扩展名为 .txt 的文本文件
    dir.setNameFilters(filters);
    dir.setSorting(QDir::Time | QDir::Reversed); // 按修改时间排序（最新文件排在最后）
    QFileInfoList fileList = dir.entryInfoList(QDir::Files);//获取指定目录中所有文件的信息列表

    if (fileList.isEmpty()) {
        qDebug() << "No .txt files found in folder:" << folderPath;
        return;
    }

    QString latestFilePath = fileList.last().absoluteFilePath(); // 获取最新文件路径

    // 如果检测到新文件，切换监控目标
    if (latestFilePath != lastFilePath) {
        qDebug() << "New file detected:" << latestFilePath;
        lastFilePath = latestFilePath;

        // 停止并清理旧的定时器和文件
        if (fileReadTimer) {
            fileReadTimer->stop();
            delete fileReadTimer;
            fileReadTimer = nullptr;
        }
        if (monitoredFile) {
            monitoredFile->close();
            delete monitoredFile;
            monitoredFile = nullptr;
        }

        // 打开新的文件
        monitoredFile = new QFile(latestFilePath);
        if (monitoredFile->open(QIODevice::ReadOnly | QIODevice::Text)) {
            lastContent.clear(); // 重置上次内容
            fileReadTimer = new QTimer(this);

            // 定时读取文件内容
            connect(fileReadTimer, &QTimer::timeout, this, [=]() {
                QTextStream in(monitoredFile);


                in.seek(0); // 回到文件开头读取
                QString currentContent = in.readAll();

                QString cleanedContent = currentContent.simplified(); // 去除多余空格和换行符
                if(keyword == ""){

                }else{
                    if (cleanedContent.contains(keyword, Qt::CaseInsensitive)) {
                        if(isred){
                            ui->warningLb->setStyleSheet("background-color: black; border-radius: 15px;");
                            isred = false;
                        } else {
                            ui->warningLb->setStyleSheet("background-color: red; border-radius: 15px;");
                            isred = true;
                        }
                    }
                }


                if (currentContent != lastContent) {
                    lastContent = currentContent;
                    ptextBrowser->clear(); // 清空之前内容
                    QTextCharFormat format;
                    format.setForeground(Qt::white);
                    ptextBrowser->setCurrentCharFormat(format);
                    ptextBrowser->setText(currentContent);
                }
            });

            fileReadTimer->start(500); // 每 500 毫秒读取一次文件内容
        } else {
            qDebug() << "Failed to open file:" << latestFilePath;
        }
    }
}

void MenuWidget::setFolderPath(const QString &folderPath, PreviewLabel  *lb , int time)
{
    // 获取文件夹中的图片
    QDir dir(folderPath);
    QStringList filters = {"*.jpg", "*.jpeg", "*.png", "*.bmp", "*.gif"};
    QFileInfoList files = dir.entryInfoList(filters, QDir::Files);

    if (files.isEmpty()) {
        // qDebug() << "No images found in folder:" << folderPath;
        return;
    }

    // 按修改时间排序
    std::sort(files.begin(), files.end(), [](const QFileInfo &a, const QFileInfo &b) {
        return a.lastModified() < b.lastModified();
    });

    sortedImages = files;
    currentIndex = 0;

    // 开始显示图片
    if (!sortedImages.isEmpty()) {
        showNextImage(lb , time);
    }
}
//dir操作和管理文件夹
//每次显示完一张图片后，会设置一个定时器，到期后移动图片并更新索引，而整个 showNextImage 函数的逻辑会重复执行，从而显示下一张图片
void MenuWidget::showNextImage(PreviewLabel  *lb, int time)
{
    if (sortedImages.isEmpty()) {
        // qDebug() << "No images to display.";
        return;
    }

    // 获取当前图片路径
    QString imagePath = sortedImages[currentIndex].absoluteFilePath();

    // 加载并显示图片
    QPixmap pixmap(imagePath);
    if (!pixmap.isNull()) {
        lb->setPixmap(pixmap);
    } else {
        // qDebug() << "Failed to load image:" << imagePath;
    }

    // 创建一个单次触发的定时器，2秒后移动图片
    QTimer::singleShot(time, this, [=]() {
        // 确保目标文件夹存在
        QString targetFolder = QFileInfo(imagePath).absolutePath() + "/Processed";
        QDir dir(targetFolder);
        if (!dir.exists()) {
            if (!dir.mkpath(".")) {
                // qDebug() << "Failed to create target folder:" << targetFolder;
                return;
            }
        }

        // 将一个图片文件移动（重命名）到目标目录   QFileInfo(imagePath).fileName()是提取文件的名字
        QString targetPath = dir.filePath(QFileInfo(imagePath).fileName());//结构dir的目标路径和和文件名，生成目标目录下的完整文件路径（即文件移动后的路径）
        //QFile::rename 函数在这里的作用是移动文件（从 imagePath 到 targetPath）
        if (!QFile::rename(imagePath, targetPath)) {
            if(dir.exists(targetPath)){
                QFile::remove(imagePath);
                qDebug()<<"del exist";
                // QFile::rename(imagePath, targetPath);
            }
        }

        // 更新索引到下一张图片
        currentIndex++;

        // 检查当前索引是否超出了图片列表的范围
        if (currentIndex >= sortedImages.size()) {
            // pixtimer->stop();
        }
    });
}



void MenuWidget::on_polarisBtn_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}


void MenuWidget::on_hyperspectralBtn_clicked()
{
    // on_hCamerBtn_clicked();
    ui->stackedWidget->setCurrentIndex(3);
    // ui->louyouBtn->hide();
    // ui->recoverBtn->hide();
    // ui->hyperspectralBtn->hide();

    // ui->polarisBtn->show();
    // ui->multipleBtn->show();
    // ui->defectsBtn->show();

}
void MenuWidget::on_multipleBtn_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
}
void MenuWidget::on_recoverBtn_clicked()
{
    ui->stackedWidget->setCurrentIndex(4);
}
void MenuWidget::on_defectsBtn_clicked()
{
    // ui->stackedWidget->setCurrentIndex(5);

    // ui->hyperspectralBtn->show();
    ui->louyouBtn->show();
    ui->recoverBtn->show();
    ui->hyperspectralBtn->show();

    ui->polarisBtn->hide();
    ui->multipleBtn->hide();
    ui->defectsBtn->hide();


}
void MenuWidget::on_settingBtn_clicked()
{
    ui->stackedWidget->setCurrentIndex(7);
}
void MenuWidget::on_louyouBtn_clicked()
{
    ui->stackedWidget->setCurrentIndex(6);
}

void MenuWidget::on_pOpenBtn_clicked()
{
    combineImages(ui->pOpenLb);
}
void MenuWidget::on_rOpenBtn_clicked()
{
    openImage(ui->rOpenLb);
}
void MenuWidget::on_mOpenBtn_clicked()
{
    openImage(ui->mOpenLb);
}
void MenuWidget::on_hOpenBtn_clicked()
{
    // openImage(ui->hOpenLb);
    // 打开文件对话框
    QString fileName = QFileDialog::getOpenFileName(this, "打开文件", "", "Excel 文件 (*.xlsx)");
    if (fileName.isEmpty()) {
        return;
    }

    // 读取Excel文件
    QXlsx::Document xlsx(fileName);
    if (!xlsx.load()) {
        QMessageBox::critical(this, "错误", "无法打开文件");
        return;
    }

    // // 读取波长和反射率数据
    // QVector<double> wavelengths;
    // QVector<double> reflectances;

    // for (int row = 2; row <= xlsx.dimension().lastRow(); ++row) {
    //     double wavelength = xlsx.read(row, 1).toDouble(); // 第一列是波长
    //     double reflectance = xlsx.read(row, 2).toDouble(); // 第二列是反射率
    //     wavelengths.append(wavelength);
    //     reflectances.append(reflectance);
    // }
    // 读取波长数据（第一列）
    QVector<double> wavelengths;
    for (int row = 2; row <= 36; ++row) { // 假设波长数据在第2到36行
        double wavelength = xlsx.read(row, 1).toDouble();
        wavelengths.append(wavelength);
    }

    // 读取反射率数据（第2到16列，每组35个值）
    QVector<QVector<double>> allReflectances; // 存储15组反射率数据
    for (int col = 2; col <= 16; ++col) {
        QVector<double> reflectances;
        for (int row = 2; row <= 36; ++row) { // 每组反射率数据有35个值
            double reflectance = xlsx.read(row, col).toDouble();
            reflectances.append(reflectance);
        }
        allReflectances.append(reflectances);
    }

    // 绘制光谱曲线
    plotSpectrum(wavelengths, allReflectances);
}
void MenuWidget::on_dOpenBtn_clicked()
{
    openImage(ui->dOpenLb);
}
void MenuWidget::on_lOpenBtn_clicked()
{
    openImage(ui->lOpenLb);
}



void MenuWidget::on_pDetectBtn_clicked()
{
    // p->start(ppythonPath, QStringList() << pscriptPath);
    // if(p->waitForFinished()){
    // }
    img_send();
}
void MenuWidget::on_mDetectBtn_clicked()
{
    // m->start(mpythonPath, QStringList() << mscriptPath);
    // if(m->waitForFinished()){
    // }
    img_send();
}
void MenuWidget::on_hDetectBtn_clicked()
{
    // h->start(hpythonPath, QStringList() << hscriptPath);
    // if(h->waitForFinished()){
    // }

    img_send();

}
void MenuWidget::on_dDetectBtn_clicked()
{
    // d->start(dpythonPath, QStringList() <<dscriptPath);
    // if(d->waitForFinished()){
    // }
    img_send();
}
void MenuWidget::on_lDetectBtn_clicked()
{
    // l->start(lpythonPath, QStringList() <<lscriptPath);
    // if(l->waitForFinished()){
    // }
    img_send();
}

void MenuWidget::on_rDetectBtn_clicked()
{
    // r->start(rpythonPath, QStringList() << rscriptPath);
    // if(r->waitForFinished()){
    // }
    // 设置外部程序的路径，例如 "notepad.exe" 或其他外部可执行文件路径
    // QString basePath = QCoreApplication::applicationDirPath();
    // QString programPath = basePath + "/anktech/client/AQCWin.exe"; // 替换为目标程序的路径
    // r->setWorkingDirectory(rpythonPath);
    // // 启动外部程序
    // r->start(rscriptPath);

    // // 检查启动是否成功
    // if (!r->waitForStarted()) {
    //     qDebug() << "Failed to start the program.";
    // } else {
    //     qDebug() << "Program started successfully.";
    // }

    img_send();

}

void MenuWidget::toggleStream()
{
    // if (!streaming) {
    //     thread = new VideoThread(this);
    //     thread->setUrl("rtmp://ns8.indexforce.com/home/mystream");  // or RTSP URL
    //     connect(thread, &VideoThread::frameReady, this, &MenuWidget::updateFrame);
    //     qDebug()<<"tread";
    //     thread->start();
    //     ui->mCamerBtn->setText("Stop Stream");
    //     streaming = true;
    // } else {
    //     if (thread) {
    //         thread->stop();
    //         thread->wait();
    //         delete thread;
    //         thread = nullptr;
    //     }
    //     ui->mOpenLb->setText("Video stopped");
    //     ui->mCamerBtn->setText("Start Stream");
    //     streaming = false;
    // }
}

void MenuWidget::updateFrame(const QImage &img)
{
    qDebug()<<"imhg:"<<img;
    ui->mOpenLb->setPixmap(QPixmap::fromImage(img).scaled(ui->mOpenLb->size(), Qt::KeepAspectRatio));
}
//绘制多条绘制多条光谱曲线
void MenuWidget::plotSpectrum(const QVector<double> &wavelengths, const QVector<QVector<double>> &allReflectances)
{
    // // 清除旧数据
    // chart->removeAllSeries();

    // // 创建新的曲线
    // series = new QLineSeries();
    // for (int i = 0; i < wavelengths.size(); ++i) {
    //     series->append(wavelengths[i], reflectances[i]);
    // }

    // // 添加到图表
    // chart->addSeries(series);
    // chart->createDefaultAxes();
    // chart->setTitle("光谱曲线");
    // chart->axisX()->setTitleText("波长");
    // chart->axisY()->setTitleText("反射率");

    // 清除旧数据
    chart->removeAllSeries();

    // 为每组反射率数据绘制一条曲线
    for (int i = 0; i < allReflectances.size(); ++i) {
        QLineSeries *series = new QLineSeries();
        series->setName(QString("曲线 %1").arg(i + 1)); // 设置曲线名称

        for (int j = 0; j < wavelengths.size(); ++j) {
            series->append(wavelengths[j], allReflectances[i][j]); // 添加点
        }

        chart->addSeries(series); // 将曲线添加到图表
    }

    // 设置图表标题和坐标轴
    chart->createDefaultAxes();
    chart->setTitle("光谱曲线");
    chart->axisX()->setTitleText("波长");
    chart->axisY()->setTitleText("反射率");

    // 显示图例
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
}




void MenuWidget::on_pCamerBtn_clicked()
{
    pCamer->show();
}


void MenuWidget::on_hCamerBtn_clicked()
{
    QString basePath = QCoreApplication::applicationDirPath();//applicationDirPath获取当前应用程序（你正在编写的 Qt 程序）的可执行文件所在目录路径。
    QString programPath = basePath + "/SHIS/WHSHIS.exe";
    camer2->setWorkingDirectory(basePath + "/SHIS");
    camer2->start(programPath);

    // QString s1 = "C:\\Program Files\\Google\\Chrome\\Application\\";
    // // QString basePath = QCoreApplication::applicationDirPath();
    // QString programPath = s1 + "chrome.exe";
    // camer2->setWorkingDirectory(s1);
    // camer2->start(programPath);

    if (!camer2->waitForStarted()) {
        QMessageBox::warning(this, "错误", "打开失败，请检测相机是否连接或用管理员权限运行程序！");
    } else {
        qDebug() << "Program started successfully.";
    }
}


void MenuWidget::on_mCamerBtn_clicked()
{
    // // 设置外部程序的路径，例如 "notepad.exe" 或其他外部可执行文件路径
    // QString basePath = QCoreApplication::applicationDirPath();
    // QString programPath = basePath + "/anktech/client/AQCWin.exe"; // 替换为目标程序的路径
    // camer1->setWorkingDirectory(basePath + "/anktech");
    // // 启动外部程序
    // camer1->start(programPath);

    // // 检查启动是否成功
    // if (!camer1->waitForStarted()) {
    //     QMessageBox::warning(this, "错误", "打开失败，请检测相机是否连接或用管理员权限运行程序！");
    // }


    static bool isRunning = false;

    if (!isRunning) {
        // 设置工作目录
        mCam->setWorkingDirectory(workPath);
        mCam->start(mCampythonPath, QStringList() << mCamscriptPath);
        ui->mCamerBtn->setText("停止采集");
    } else {
        if (mCam && mCam->state() == QProcess::Running) {
            mCam->kill();       // 强制终止进程
            // mCam->waitForFinished();
        }
        ui->mCamerBtn->setText("开始采集");
    }

    isRunning = !isRunning;
}



void MenuWidget::on_fourBtn_clicked()
{
    // 打开文件夹选择对话框
    QString folderPath = QFileDialog::getExistingDirectory(this, "Select Folder", QString());

    // 检查用户是否选择了文件夹
    if (!folderPath.isEmpty()) {
        qDebug() << "Selected folder:" << folderPath;
        ui->fourlb->setText(folderPath);  // 将路径设置到 QLabel 上
        Globals::FOURPATH = folderPath.toStdString();

        // 更新配置文件
        QSettings settings("config.ini", QSettings::IniFormat);
        settings.beginGroup("path");
        settings.setValue("four", folderPath);
        settings.endGroup();

    } else {
        qDebug() << "No folder selected";
    }
}


void MenuWidget::on_normalBtn_clicked()
{
    // 打开文件夹选择对话框
    QString folderPath = QFileDialog::getExistingDirectory(this, "Select Folder", QString());

    // 检查用户是否选择了文件夹
    if (!folderPath.isEmpty()) {
        qDebug() << "Selected folder:" << folderPath;
        ui->normalLb->setText(folderPath);  // 将路径设置到 QLabel 上
        Globals::NORMALPATH = folderPath.toStdString();

        // 更新配置文件
        QSettings settings("config.ini", QSettings::IniFormat);
        settings.beginGroup("path");
        settings.setValue("normal", folderPath);
        settings.endGroup();
    } else {
        qDebug() << "No folder selected";
    }
}










void MenuWidget::on_hDT_Btn_clicked()
{
    //h 是一个 QProcess 类型的对象（用于管理外部进程）
    h->start(hpythonPath, QStringList() << hscriptPath);
    if(h->waitForFinished()){
    }
    // 阻塞当前线程，等待外部 Python 脚本执行完成
}


void MenuWidget::on_mDT_Btn_clicked()
{
    m->start(mpythonPath, QStringList() << mscriptPath);
    if(m->waitForFinished()){
    }
}


void MenuWidget::on_rDT_Btn_clicked()
{
    r->setWorkingDirectory(gwockpath);
    r->start(rpythonPath, QStringList() << rscriptPath);
    if(r->waitForFinished()){
    }
}


void MenuWidget::on_dDT_Btn_clicked()
{
    d->start(dpythonPath, QStringList() <<dscriptPath);
    if(d->waitForFinished()){
    }
}


void MenuWidget::on_lDT_Btn_clicked()
{
    // 3. 启动进程
    l->start(lpythonPath, QStringList() <<lscriptPath);
    if(l->waitForFinished()){
    }
}


void MenuWidget::on_pDT_Btn_clicked()
{
    p->start(ppythonPath, QStringList() << pscriptPath);
    if(p->waitForFinished()){
    }
}
void MenuWidget::initStatusChart()
{
    //1.创建饼图序列
    m_statusSeries=new QPieSeries();
    m_statusSeries->setHoleSize(0.35);

    //添加三个扇区，代表三个相机
    m_statusSeries->append("偏振相机",1);
    m_statusSeries->append("多孔相机",1);
    m_statusSeries->append("高光谱相机", 1);
    m_statusSeries->setPieStartAngle(30);
    m_statusSeries->setPieEndAngle(390);
    m_statusSeries->slices().at(0)->setLabel("偏振<br>相机");
    // m_statusSeries->slices().at(2)->setLabel("高光谱相机");

    QFont font;
    font.setPointSize(10);
    font.setBold(true);

    // 遍历系列中的每一个扇区 (Slice) 并单独设置其标签字体
    for(QPieSlice *slice : m_statusSeries->slices()) {
        slice->setLabelFont(font);
    }

    //2.设置扇区的初始化外观（离线）
    for(QPieSlice *slice : m_statusSeries->slices()){
        slice->setLabelVisible(true);//显示标签
        slice->setLabelPosition(QPieSlice::LabelOutside);//标签在外部
        slice->setLabelColor(Qt::white);//设置标签
        slice->setBorderWidth(1);
        slice->setBorderColor(Qt::white);
    }
    m_statusSeries->slices().at(0)->setColor(QColor(137,127,144));
    m_statusSeries->slices().at(1)->setColor(QColor(137,127,144));
    m_statusSeries->slices().at(2)->setColor(QColor(137,127,144));

    // 3. 创建图表对象
    m_statusChart = new QChart();
    m_statusChart->addSeries(m_statusSeries);

    m_statusChart->setMargins(QMargins(0,0,0,0));

    m_statusChart->setTitle("相机在线状态");
    m_statusChart->setTitleFont(QFont("Arial", 18, QFont::Bold));
    m_statusChart->setTitleBrush(QBrush(Qt::white));
    m_statusChart->setAnimationOptions(QChart::SeriesAnimations);
    m_statusChart->legend()->hide(); // 隐藏图例，因为标签已足够清晰
    m_statusChart->setBackgroundVisible(false); // 图表背景透明
    // 4. 将图表设置到 QChartView 控件中
    ui->graphicsView_2->setChart(m_statusChart);
    ui->graphicsView_2->setRenderHint(QPainter::Antialiasing); // 设置抗锯齿，使图表更平滑
}


void MenuWidget::updateCameraStatus()
{
    // 定义在线和离线颜色
    const QColor polarisOnColor("#8199F5"); // 亮蓝色
    const QColor polarisOffColor(137,127,144);    // 暗蓝色

    const QColor multiApertureOnColor("#97E9BA"); // 亮橙色
    const QColor multiApertureOffColor(137,127,144);   // 暗橙色

    const QColor hyperOnColor("#1693ff"); // 亮绿色
    const QColor hyperOffColor(40, 100, 60);     // 暗绿色

    // 更新偏振相机状态
    if (isPolarizationCameraOnline()) {
        m_statusSeries->slices().at(0)->setColor(polarisOnColor);
    } else {
        m_statusSeries->slices().at(0)->setColor(polarisOffColor);
    }

    // 更新多孔相机状态
    if (isMultiApertureCameraOnline()) {
        m_statusSeries->slices().at(1)->setColor(multiApertureOnColor);
    } else {
        m_statusSeries->slices().at(1)->setColor(multiApertureOffColor);
    }

    // 更新高光谱相机状态
    if (isHyperspectralCameraOnline()) {
        m_statusSeries->slices().at(2)->setColor(hyperOnColor);
    } else {
        m_statusSeries->slices().at(2)->setColor(hyperOffColor);
    }
}
// 检查偏振相机状态
bool MenuWidget::isPolarizationCameraOnline()
{
    IMV_DeviceList deviceList;
    // 调用SDK枚举设备
    if (IMV_EnumDevices(&deviceList, interfaceTypeAll) == IMV_OK) {
        if (deviceList.nDevNum > 0) {
            return true; // 如果能找到至少一个设备，则认为在线
        }
    }
    return false;
}

bool MenuWidget::isMultiApertureCameraOnline()
{
    // 这个函数执行一次快速的“连接-检查-释放”操作来判断RTSP流当前是否可达。
    cv::VideoCapture cap;

    // 从您的Python脚本中获取的RTSP地址
    std::string rtsp_url = "rtsp://192.168.12.102:8554/stream";

    // 尝试打开RTSP流，OpenCV内部有超时机制，不会无限期阻塞
    if (cap.open(rtsp_url)) {
        // 如果能成功打开，说明流是可访问的
        bool isOpened = cap.isOpened();
        cap.release();

        return isOpened;
    }

    // 如果连 open() 都失败了，说明流不可访问
    return false;
}


// 检查高光谱相机状态（EXE进程）
bool MenuWidget::isHyperspectralCameraOnline()
{
    // 此方法通过检查 WHSHIS.exe 进程是否存在来判断相机是否在线
#ifdef Q_OS_WIN
    QProcess process;
    process.start("tasklist", QStringList() << "/FI" << "IMAGENAME eq WHSHIS.exe");
    process.waitForFinished();
    QString output = QString::fromLocal8Bit(process.readAllStandardOutput());

    if (output.contains("WHSHIS.exe")) {
        return true;
    }
#else
    // 在Linux或macOS上的实现会不同，这里做预留
#endif
    return false;
}
