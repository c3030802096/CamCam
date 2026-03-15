#include "widget.h"
#include "qdir.h"
#include "qsettings.h"
#include "ui_widget.h"
#include "Polarization/Polarization.h"
#include <QProcess>
#include "CammerWidget.h"
#include <QFileSystemWatcher>
#include <QProcess>


Widget::Widget(QWidget *parent)
    : QWidget(parent)//调用父类 QWidget 的构造函数，并将 parent 作为参数传入。这表示当前 Widget 窗口以 parent 为父窗口
    , ui(new Ui::Widget)//ui 是 Widget 类中指向 Ui::Widget 的指针
{
    ui->setupUi(this);



    btns = {ui->pushButton_Close,ui->pushButton_Cut ,ui->pushButton_FiveImage,
            ui->pushButton_Open ,ui->pushButton_Save,ui->pushButton_Start,
            ui->pushButton_Stop };

    for(QPushButton * btn : btns) {
        btn->setStyleSheet(BTNCLICKED_STY);
    }

    //初始化
    TWI_ExposeTime           = new QTableWidgetItem();//表格单元格项，用于显示和编辑文本  于配置相机的曝光时间
    TWI_Gain                 = new QTableWidgetItem();//用于配置相机的增益（图像亮度放大倍数）
    TWI_ExposeAuto           = new QComboBox();//（下拉选择框），用于设置相机的自动曝光模式
    TWI_AcquisitionFrameRate = new QTableWidgetItem();//用于配置相机的采集帧率（单位为帧 / 秒，fps）
    TWI_DenoisingEnabled     = new QComboBox();//用于控制相机的降噪功能开关
    TWI_Denoising            = new QTableWidgetItem();//用于配置降噪的强度参数
    m_pDisplayWidget         = new FiveImageDisplay;//创建一个用于显示多幅图像的自定义窗口实例
    // op                       = new DetectionWidget;

    //
    connect(&m_staticTimer, &QTimer::timeout, this, &Widget::onTimerStreamStatistic);
    connect(TWI_ExposeAuto, QOverload<int>::of(&QComboBox::currentIndexChanged),this,&Widget::setExposeAuto);//用户操作下拉框时的参数联动（自动曝光模式、降噪开关）
    connect(TWI_DenoisingEnabled, QOverload<int>::of(&QComboBox::currentIndexChanged),this,&Widget::setDenoisingEnabled);

    //  选择显示窗口
    ui->widget->SetDisplayWidget(m_pDisplayWidget);
    //ui->widget->SetDetectionWidget(op);
    // if(ui->widget->SetIP("192.168.0.66","255.255.255.0","192.168.0.1")){
    //     qDebug()<<"set ip:"<<"192.168.0.66"<<"255.255.255.0"<<"192.168.0.1";
    // }
    initUi();
}

Widget::~Widget()
{
    delete ui;
    delete op;
    delete m_pDisplayWidget;
}


void Widget::closeEvent(QCloseEvent* event)
{

}

void Widget::initUi()
{
    int ret = IMV_OK;

    ui->label_Statistic->setText("");// 连接相机之前不显示状态栏 | Don't show status bar before connecting camera

    ret = IMV_EnumDevices(&m_deviceInfoList, interfaceTypeAll);//IMV_EnumDevices专门用于枚举可用的相机设备，m_deviceInfoList是一个指向设备信息列表结构体的指针，interfaceTypeAll指定要枚举的相机接口类型
    if (IMV_OK != ret)
    {
        printf("Enumeration devices failed! ErrorCode[%d]\n", ret);
        return;
    }
    if (m_deviceInfoList.nDevNum < 1)//在未检测到可用相机时，禁用界面上的相机选择下拉框和 “打开相机” 按钮
    {
        ui->comboBox->setEnabled(false);
        ui->pushButton_Open->setEnabled(false);
    }
    else
    {
        ui->comboBox->setEnabled(true);
        ui->pushButton_Open->setEnabled(true);

        for (unsigned int i = 0; i < m_deviceInfoList.nDevNum; i++)
        {
            ui->comboBox->addItem(m_deviceInfoList.pDevInfo[i].cameraKey);//cameraKey：结构体中的成员，通常是相机的唯一标识符（如序列号、设备 ID 等），用于唯一区分不同相机。
        }

        ui->widget->SetCamera(m_deviceInfoList.pDevInfo[0].cameraKey);
    }


    ui->pushButton_Close    ->setEnabled(false);
    ui->pushButton_Start    ->setEnabled(false);
    ui->pushButton_Stop     ->setEnabled(false);
    ui->pushButton_FiveImage->setEnabled(false);
    ui->pushButton_Save     ->setEnabled(false);
    ui->pushButton_Cut      ->setEnabled(false);

    ui->tableWidget->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
    //  水平表头（列）调整模式：拉伸填充表格宽度
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    // 自动调整行高
    ui->tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // 第0行第0列：添加曝光时间输入框（QTableWidgetItem）
    ui->tableWidget->setItem(0,0,TWI_ExposeTime);

    // 第1行第0列：添加自动曝光模式下拉框（QComboBox）
    ui->tableWidget->setCellWidget(1,0,TWI_ExposeAuto);

    // 第2行第0列：添加增益输入框
    ui->tableWidget->setItem(2,0,TWI_Gain);

    // 第3行第0列：添加采集帧率输入框
    ui->tableWidget->setItem(3,0,TWI_AcquisitionFrameRate);

    // 第4行第0列：添加降噪开关下拉框
    ui->tableWidget->setCellWidget(4,0,TWI_DenoisingEnabled);

    // 第5行第0列：添加降噪强度输入框
    ui->tableWidget->setItem(5,0,TWI_Denoising);

    //添加选项
    //TWI_ExposeAuto
    TWI_ExposeAuto->addItem("Off");//关闭自动曝光
    TWI_ExposeAuto->addItem("Once");//一次自动曝光
    TWI_ExposeAuto->addItem("Continuous");//连续自动曝光


    //TWI_DenoisingEnabled
    TWI_DenoisingEnabled->addItem("Off");
    TWI_DenoisingEnabled->addItem("On");
}

void Widget::initCameraSetting()
{
    ui->widget->GetExposeTime(_ExposeTime);
    ui->widget->GetAdjustPlus(_Gain);//用于配置相机的增益（图像亮度放大倍数）
    ui->widget->GetAcquisitionFrameRate(_AcquisitionFrameRate);//获取采样速率


    TWI_ExposeTime          ->setText(QString::number(_ExposeTime));
    TWI_Gain                ->setText(QString::number(_Gain));
    TWI_AcquisitionFrameRate->setText(QString::number(_AcquisitionFrameRate));

}

void Widget::on_comboBox_currentIndexChanged(int index)
{
    ui->widget->SetCamera(m_deviceInfoList.pDevInfo[index].cameraKey);
}

//连接/打开相机
void Widget::on_pushButton_Open_clicked()
{
    if (!ui->widget->CameraOpen())
    {
        return;
    }

    ui->pushButton_Open ->setEnabled(false);  // 禁用"打开"按钮（已连接，无需重复打开）
    ui->pushButton_Close->setEnabled(true);   // 启用"关闭"按钮（允许断开连接）
    ui->pushButton_Start->setEnabled(true);   // 启用"启动"按钮（允许开始采集图像）
    ui->pushButton_Stop ->setEnabled(false);  // 禁用"停止"按钮（尚未开始采集，无需停止）
    ui->comboBox        ->setEnabled(false);  // 禁用相机选择下拉框（已连接，禁止切换设备）

    ui->widget->resetStatistic();  // 重置统计数据（如帧率、采集帧数等为0）
    QString strStatic = ui->widget->getStatistic();  // 获取初始统计信息字符串
    ui->label_Statistic->setText(strStatic);  // 在界面标签上显示统计信息

    initCameraSetting();
}


void Widget::on_pushButton_Close_clicked()
{
    //停止采集
    on_pushButton_Stop_clicked();
    //断开连接
    ui->widget->CameraClose();
    //
    ui->label_Statistic->setText("");// 断开相机以后不显示状态栏 | Do not display the status bar after disconnecting the camera

    ui->pushButton_Open ->setEnabled(true);
    ui->pushButton_Close->setEnabled(false);
    ui->pushButton_Start->setEnabled(false);
    ui->pushButton_Stop ->setEnabled(false);
    ui->comboBox        ->setEnabled(true);
}


void Widget::on_pushButton_Start_clicked()
{
    // 设置连续拉流
    // set continue grabbing
    // ui->widget->CameraChangeTrig(CammerWidget::trigContinous);

    ui->widget->CameraStart();

    ui->pushButton_Start    ->setEnabled(false);
    ui->pushButton_Stop     ->setEnabled(true);
    ui->pushButton_FiveImage->setEnabled(true);
    ui->pushButton_Cut      ->setEnabled(true);
    ui->pushButton_Save     ->setEnabled(true);

    ui->widget->resetStatistic();
    m_staticTimer.start(100);
}


void Widget::on_pushButton_Stop_clicked()
{
    m_staticTimer.stop();

    ui->widget->CameraStop();

    ui->pushButton_Start->setEnabled(true);
    ui->pushButton_Stop->setEnabled(false);
}

//拍照
void Widget::on_pushButton_Cut_clicked()
{
    // 软触发拍照
    ui->widget->ExecuteSoftTrig();//用于发送软件触发信号给相机

    QString img = ui->comboBox_img->currentText();
    // 获取一帧图像（同步获取）
    if (ui->widget->GetImage(img)) {  // 传递 frame  调用相机组件的图像获取函数，传入用户选择的图像格式（img），尝试获取刚拍摄的一帧图像数据。
    } else {
        printf("Failed to get image!\n");
    }

}


void Widget::onTimerStreamStatistic()
{
    QString strStatic = ui->widget->getStatistic();
    ui->label_Statistic->setText(strStatic);
}

//设置属性|监听表格参数值的变化 → 验证输入有效性 → 根据行号匹配参数类型 → 调用对应接口同步到相机。
void Widget::on_tableWidget_cellChanged(int row, int column)
{
    qDebug()<<"1";
    if (column == 0) { // 确保只处理值列
        bool d_ok;
        bool i_ok;
        bool f_ok;

        double f_value  = ui->tableWidget->item(row, column)->text().toFloat(&f_ok);
        double d_value  = ui->tableWidget->item(row, column)->text().toDouble(&d_ok);
        int64_t i_value = ui->tableWidget->item(row, column)->text().toInt(&i_ok);

        if (!d_ok || !i_ok) {
            // 如果用户输入无效，恢复原始值或提示错误
            qDebug()<<("Invalid value entered!\n");
            return;
        }

        // 根据行号更新相应的属性
        if (row == 0) { // 曝光时间
            if (ui->widget->SetExposeTime(d_value)) {
                qDebug()<<"Exposure time set to:"<<d_value;
            }
        } else if (row == 2) { // 增益
            if (ui->widget->SetAdjustPlus(d_value)) {
                qDebug()<<"Gain set to:"<<d_value;
            }
        } else if (row == 3) { // 采集速率
            if (ui->widget->SetAcquisitionFrameRate(d_value)) {
                qDebug()<<"AcquisitionFrameRate set to:"<<d_value;
            }
        } else if(row == 5) { //降噪
            if (ui->widget->SetDenoising(i_value)) {
                qDebug()<<"SetDenoising set to:"<<i_value;
        }
            }
    }
}


//设置自动曝光使能
void Widget::setExposeAuto(int index)
{
    uint64_t enumValue;//用于存储传递给相机 SDK 的枚举值（对应不同曝光模式）

    switch (index) {
    case 0: // Off
        enumValue = 0;
        //更新当前状态  // 允许用户手动编辑曝光时间
        TWI_ExposeTime->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
        // 读取当前相机的曝光时间，更新到输入框
        ui->widget->GetExposeTime(_ExposeTime);
        TWI_ExposeTime->setText(QString::number(_ExposeTime));
        break;
    case 1: // Once
        enumValue = 1;
        // 禁用曝光时间输入框（自动模式下无需手动输入）
        TWI_ExposeTime->setFlags(Qt::NoItemFlags);
        break;
    case 2: // Continuous
        enumValue = 2;
        // 禁用曝光时间输入框
        TWI_ExposeTime->setFlags(Qt::NoItemFlags);
        break;
    default:
        // 处理未知的 index
        enumValue = 0; // 或者其他合适的默认值
        break;
    }
    //向相机设置自动曝光模式
    if(ui->widget->SetExposureAuto(enumValue)) {

        qDebug()<<"SetExposureAuto:"<<enumValue;
    }

}

//设置降噪使能
void Widget::setDenoisingEnabled(int index)
{
    uint64_t enumValue;

    switch (index) {
    case 0: // Off
        enumValue = 0;
        TWI_Denoising->setFlags(Qt::NoItemFlags);
        break;
    case 1: // On
        enumValue = 1;
        //更新当前状态
        TWI_Denoising->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
        ui->widget->GetDenoising(_DenoisingValue);
        TWI_Denoising->setText(QString::number(_DenoisingValue));
        break;
    default:
        // 处理未知的 index
        enumValue = 0; // 或者其他合适的默认值
        break;
    }

    ui->widget->SetDenoisingEnabled(enumValue);

}

//打开一个专门用于显示多幅图像的窗口
void Widget::on_pushButton_FiveImage_clicked()
{
    if (m_pDisplayWidget != nullptr)
        m_pDisplayWidget->show();

    ui->widget->setIsDisplay(true);
}


void Widget::on_pushButton_Save_clicked()
{
    QString img = ui->comboBox_img->currentText();//获取用户在下拉框（comboBox_img）中选择的图像格式
    ui->widget->saveImgTpye(img);//调用相机控制组件的 saveImgTpye 方法，传入选中的格式，执行图像保存操作
    // ui->widget->saveImgTpye(PLType::PL_TYPE_I45,img);
    // ui->widget->saveImgTpye(PLType::PL_TYPE_I90,img);
    // ui->widget->saveImgTpye(PLType::PL_TYPE_I135,img);
}


// void Widget::on_carmer1Btn_clicked()
// {
//     // 设置外部程序的路径，例如 "notepad.exe" 或其他外部可执行文件路径
//     QString basePath = QCoreApplication::applicationDirPath();
//     QString programPath = basePath + "/anktech/client/AQCWin.exe"; // 替换为目标程序的路径
//     carmer1->setWorkingDirectory(basePath + "/anktech");
//     // 启动外部程序
//     carmer1->start(programPath);

//     // 检查启动是否成功
//     if (!carmer1->waitForStarted()) {
//         qDebug() << "Failed to start the program.";
//     } else {
//         qDebug() << "Program started successfully.";
//     }
//     // ui->widget->setWarningState(true);
//     // if (op != nullptr)
//     //     op->setTextBrowser("警告信息:");
//     // if(!ui->widget->iscut) {
//     //     ui->widget->iscut = true;
//     // }else {
//     //     ui->widget->iscut = false;
//     // }

// }


// void Widget::on_carmer2Btn_clicked()
// {
//     // ui->widget->setWarningState(false);
//     // if (op != nullptr)
//     //     op->show();

//     // ui->widget->setIsDisplay(true);

//     QString basePath = QCoreApplication::applicationDirPath();
//     QString programPath = basePath + "/SHIS/WHSHIS.exe";
//     carmer2->setWorkingDirectory(basePath + "/SHIS");
//     carmer2->start(programPath);

//     if (!carmer2->waitForStarted()) {
//         qDebug() << "Failed to start the program.";
//         qDebug() << "Error:" << carmer2->errorString();
//     } else {
//         qDebug() << "Program started successfully.";
//     }


// }




// void Widget::on_detectBtn_clicked()
// {

//     // 在 Windows 上通过 cmd 启动控制台窗口
//     QStringList arguments;
//     arguments << "/c" << pythonPath << scriptPath;  // "/c" 表示执行命令后关闭窗口

//     // 启动进程
//     detection->start("cmd.exe", arguments);

//     // 等待进程执行完成
//     detection->waitForFinished();

//     // 获取退出状态和退出码
//     int exitCode = detection->exitCode();
//     QProcess::ExitStatus exitStatus = detection->exitStatus();

//     if (exitStatus == QProcess::NormalExit && exitCode == 0) {
//         qDebug() << "Python script ran successfully!";
//     } else {
//         qDebug() << "Python script failed with exit code:" << exitCode;
//         if (exitStatus == QProcess::CrashExit) {
//             qDebug() << "Process crashed!";
//         }
//     }

//     // 获取标准输出和错误输出
//     QByteArray output = detection->readAllStandardOutput();
//     QByteArray errorOutput = detection->readAllStandardError();

//     // 将输出保存到文件
//     QFile outputFile("script_output.txt");
//     if (outputFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
//         QTextStream out(&outputFile);
//         out << "Standard Output:\n" << output << "\n";
//         out << "Standard Error:\n" << errorOutput;
//         outputFile.close();
//     } else {
//         qDebug() << "Failed to open file for writing!";
//     }
//     // 如果需要显示输出
//     qDebug() << "Standard Output:" << output;
//     qDebug() << "Standard Error:" << errorOutput;
//     // detection->start(pythonPath, QStringList() << scriptPath);
// }

