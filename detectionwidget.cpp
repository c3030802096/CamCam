#include "detectionwidget.h"
#include "qtimer.h"
#include "ui_detectionwidget.h"
#include <QFile>
#include <QMessageBox>
#include <QDir>
#include <QSettings>
#include "global.h"

DetectionWidget::DetectionWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DetectionWidget)
{
    ui->setupUi(this);
    setWindowFlags(Qt::WindowStaysOnTopHint );
    // 设置窗口标题
    this->setWindowTitle("异常检测报警");
    this->setMinimumSize(400, 300);

    timer = new QTimer(this);
    timer->setInterval(33);
    connect(timer,&QTimer::timeout,this,&DetectionWidget::updateImage);

    timer2 = new QTimer(this);
    timer2->setInterval(1000);
    connect(timer2,&QTimer::timeout,this,&DetectionWidget::checkImage);

    timer3 = new QTimer(this);
    timer3->setInterval(1000);
    connect(timer3,&QTimer::timeout,this,&DetectionWidget::checkFile);

    timer->start();
    timer2->start();
    timer3->start();

    // 定义配置文件路径

    QString iniFilePath = QCoreApplication::applicationDirPath() + "/config.ini";

    // 创建 QSettings 对象
    QSettings settings(iniFilePath, QSettings::IniFormat);

    // 设置分组并提取字段值
    settings.beginGroup("fourimage");
    fourimgPath = settings.value("path").toString();
    settings.endGroup();

    settings.beginGroup("detectimage");
    detecetimgPath = settings.value("path").toString();
    settings.endGroup();

    // settings.beginGroup("waringmessage");
    // warningmsgPath = settings.value("path").toString();
    // settings.endGroup();

    // 设置分组并提取字段值
    settings.beginGroup("waringmessage");  // 进入 [exe] 部分
    QString name = settings.value("name").toString();
    QString path = settings.value("path").toString();
    warningmsgPath = path;
    filename = name;
    settings.endGroup();  // 退出 [exe] 部分

    // // 打印提取的路径
    // qDebug() << "Four Image Path:" << fourimgPath;
    // qDebug() << "Detect Image Path:" << detecetimgPath;
    // qDebug() << "Warning Message Path:" << warningmsgPath;


    this->hide();
}

DetectionWidget::~DetectionWidget()
{
    delete ui;
}

void DetectionWidget::setImg(const cv::Mat &mat)
{
    saveimg = mat.clone();
    ui->widget->setImage(mat);
}

void DetectionWidget::saveTextToFile()
{
    // 获取 QTextBrowser 中的纯文本内容
    QString content = ui->textBrowser->toPlainText();
    // 获取当前应用程序的路径
    QString currentDir = QDir::currentPath();
    // 构建目标文件夹路径
    QString folderPath = currentDir + "/logs";

    // 如果文件夹不存在，创建文件夹
    QDir dir;
    if (!dir.exists(folderPath)) {
        dir.mkpath(folderPath);  // 创建文件夹及其父文件夹
    }
    auto time = generateTimestamp();
    // 设置文件路径
    QString filePath = folderPath + "/" +QString::fromStdString(time) + ".txt";

    // 创建一个文件
    QFile file(filePath);

    // 打开文件，设置为写模式
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        // 创建 QTextStream 来写入文件
        QTextStream out(&file);

        // 将内容写入文件
        out << content;

        // 关闭文件
        file.close();

        // 显示保存成功的提示
        QMessageBox::information(this, "保存成功", "信息已成功保存到文件。");
    } else {
        // 如果文件打开失败，显示错误信息
        QMessageBox::warning(this, "保存失败", "无法打开文件进行写入。");
    }
}

void DetectionWidget::saveImg()
{
    // 获取当前应用程序的路径
    QString currentDir = QDir::currentPath();
    // 构建目标文件夹路径
    QString folderPath = currentDir + "/logs";

    // 如果文件夹不存在，创建文件夹
    QDir dir;
    if (!dir.exists(folderPath)) {
        dir.mkpath(folderPath);  // 创建文件夹及其父文件夹
    }
    auto time = generateTimestamp();
    // 设置文件路径
    QString filePath = folderPath + "/" +QString::fromStdString(time) + "_warningPix" + ".jpg";

    // // 保存为 JPG 格式
    // if(!saveimg.empty()){
    //     if (cv::imwrite(filePath.toStdString(), saveimg)) {
    //         qDebug()<<"true";
    //     } else {
    //         qDebug()<<"err0";
    //     }
    // }

    if (pix.save(filePath)) {
        qDebug() << "Image saved successfully to:" << filePath;
    } else {
        qDebug() << "Failed to save image to:" << filePath;
    }

}

void DetectionWidget::setTextBrowser(QString str)
{
    ui->textBrowser->append(str);
}

void DetectionWidget::checkFile()
{
    // 打开文件，添加新的警告信息
    QFile file(warningmsgPath + "/" + filename);

    // 检查文件是否存在
    if (!file.exists()) {
        qDebug() << "File does not exist. Creating:" << warningmsgPath;
        if (!file.open(QIODevice::WriteOnly)) {  // 创建文件
            qDebug() << "Failed to create file:" << warningmsgPath;
            return;
        }
        file.close();  // 关闭文件，稍后以读写模式重新打开
    }


    if (file.open(QIODevice::ReadWrite | QIODevice::Text)) {
        QTextStream in(&file);
            QString content = in.readAll(); // 读取所有内容

            // 如果文件内容有变化，打印新内容
            if (content != lastContent) {
                qDebug() << "New content in file:";
                qDebug() << content;
                ui->textBrowser->clear();

                QStringList lines = content.split('\n');  // 按行分割文本
                for (const QString &line : lines) {
                    QString formattedLine = "<span style='color:black'>" + line + "</span>";
                    ui->textBrowser->append(formattedLine);  // 将每行内容添加到 textBrowser
                }
                lastContent = content;  // 更新上次读取的内容
            }
        } else {
            //qDebug() << "Failed to open file";
        }

        //二次检测删除图片,最大留存5S内的待检测图片
        manageFolderImages(fourimgPath,5*120);

}

void DetectionWidget::updateImage()
{
    //打开文件，更新最新一张图片
    QDir dir(detecetimgPath);
    if (!dir.exists(detecetimgPath)) {
        dir.mkpath(detecetimgPath);  // 创建文件夹及其父文件夹
    }
    QStringList images = dir.entryList(QStringList() << "*.png" << "*.jpg" << "*.jpeg" << "*.bmp", QDir::Files);

    if (!images.isEmpty()) {
        // Sort images by modification time
        if(this->isHidden()){
            this->show();
            this->raise();
        }

        std::sort(images.begin(), images.end(), [this, &dir](const QString &a, const QString &b) {
            return QFileInfo(dir.filePath(a)).lastModified() < QFileInfo(dir.filePath(b)).lastModified();
        });

        QString imagePath = dir.filePath(images.first());

        // Display image
        QImage pixmap(imagePath);
        pix = pixmap.copy();
        ui->widget->set2label(pixmap);

        // Delete the image after displaying
        //safeRemove(imagePath, 5, 1);
        safeMove(imagePath,warningmsgPath);
    }
}

//报警检测二次检测最新图片
void DetectionWidget::checkImage()
{
    QDir dir(detecetimgPath);
    if (!dir.exists(detecetimgPath)) {
        dir.mkpath(detecetimgPath);  // 创建文件夹及其父文件夹
    }
    QStringList images = dir.entryList(QStringList() << "*.png" << "*.jpg" << "*.jpeg" << "*.bmp", QDir::Files);
    if (!images.isEmpty()) {
        if(this->isHidden()) {
            this->show();
            this->raise();
        }
    }

    if(isred){
        ui->label->setStyleSheet("background-color: black; border-radius: 10px;");
        isred = false;
    } else {
        ui->label->setStyleSheet("background-color: red; border-radius: 10px;");
        isred = true;
    }
}
//保存图片，文件
void DetectionWidget::on_SaveBtn_clicked()
{
    saveTextToFile();
    saveImg();
}

