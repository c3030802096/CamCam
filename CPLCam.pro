QT       += core gui charts core5compat

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    CammerWidget.cpp \
    FiveImageDisplay.cpp \
    MenuWidget.cpp \
    detectionwidget.cpp \
    global.cpp \
    main.cpp \
    opencvwidget.cpp \
    previewlabel.cpp \
    saveimagethread.cpp \
    widget.cpp

HEADERS += \
    CammerWidget.h \
    FiveImageDisplay.h \
    MenuWidget.h \
    MessageQue.h \
    detectionwidget.h \
    global.h \
    opencvwidget.h \
    previewlabel.h \
    saveimagethread.h \
    widget.h
FORMS += \
    FiveImageDisplay.ui \
    MenuWidget.ui \
    cammerwidget.ui \
    detectionwidget.ui \
    widget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


LIBS += $$PWD/lib/MVSDKmd.lib
#contains检查编译器是否定义了 _WIN64 宏，以判断当前是否是 64 位 Windows 编译环境
#DESTDIR是设置输出目录，-lMVSDKmd意思是连接MVSDKmd.lib
#-L 后面跟的是 库文件所在的目录
#-l 后面跟的是 库的名称
DEPENDPATH += $$PWD/cv/include
Debug {
    contains(QMAKE_COMPILER_DEFINES, _WIN64) {
        LIBS += -L$$PWD/Depends/x64/vs2013shared -lMVSDKmd
        LIBS += -L$$PWD/Depends/x64/vs2013shared -lVideoRender
        LIBS += -L$$PWD/Depends/x64/vs2013shared -lPolarization64
        LIBS += $$PWD/cv/lib/opencv_world490d.lib
        DESTDIR = $$PWD/Bin/x64
    }
    else {
        LIBS += -L$$PWD/Depends/win32/vs2013shared -lMVSDKmd
        LIBS += -L$$PWD/Depends/win32/vs2013shared -lVideoRender
        LIBS += -L$$PWD/Depends/win32/vs2013shared -lPolarization64
        DESTDIR = $$PWD/Bin/win32
    }
}
else {
    contains(QMAKE_COMPILER_DEFINES, _WIN64) {
        LIBS += -L$$PWD/Depends/x64/vs2013shared -lMVSDKmd
        LIBS += -L$$PWD/Depends/x64/vs2013shared -lVideoRender
        LIBS += -L$$PWD/Depends/x64/vs2013shared -lPolarization64
        LIBS += $$PWD/cv/lib/opencv_world490.lib
        DESTDIR = $$PWD/Bin/x64
    }
    else {
        LIBS += -L$$PWD/Depends/win32/vs2013shared -lMVSDKmd
        LIBS += -L$$PWD/Depends/win32/vs2013shared -lVideoRender
        LIBS += -L$$PWD/Depends/win32/vs2013shared -lPolarization64
        DESTDIR = $$PWD/Bin/win32
    }
}

INCLUDEPATH = $$PWD/Include
INCLUDEPATH += $$PWD/onnxruntime/include
#引入另一个 .pri 文件（通常是子项目的配置或库的配置），以便复用其中的变量、路径、编译选项等设置。
include($$PWD/QXlsx-master/QXlsx/QXlsx.pri)

# Include directory for OpenCV
INCLUDEPATH += $$PWD/cv/include


# Dependency path for OpenCV  添加依赖项搜索路径，帮助 qmake 检测文件依赖关系一般和include是一致的，新版本去除了
# DEPENDPATH += $$PWD/cv/include
# Link OpenCV libraries
# LIBS += $$PWD/cv/lib/opencv_world490d.lib
# LIBS += $$PWD/cv/lib/opencv_world490.lib

# DEPENDPATH += $$PWD/onnxruntime/include



# LIBS += $$PWD/onnxruntime/lib/onnxruntime.lib
# LIBS += $$PWD/onnxruntime/lib/onnxruntime_providers_shared.lib

RESOURCES += \
    imgs.qrc



