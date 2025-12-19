QT += core gui sql widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# 源文件
SOURCES += \
    main.cpp \
    databasemanager.cpp \
    departmentview.cpp \
    doctorview.cpp \
    loginview.cpp \
    masterview.cpp \
    patienteditview.cpp \
    patientview.cpp \
    welcomeview.cpp \
    registerview.cpp  # 添加注册界面

# 头文件
HEADERS += \
    databasemanager.h \
    departmentview.h \
    doctorview.h \
    loginview.h \
    masterview.h \
    patienteditview.h \
    patientview.h \
    welcomeview.h \
    registerview.h  # 添加注册界面

# 界面文件
FORMS += \
    departmentview.ui \
    doctorview.ui \
    loginview.ui \
    masterview.ui \
    patienteditview.ui \
    patientview.ui \
    welcomeview.ui \
    registerview.ui  # 添加注册界面

# 包含路径
INCLUDEPATH += .

# 构建输出目录
OBJECTS_DIR = .obj
MOC_DIR = .moc
UI_DIR = .uic
RCC_DIR = .rcc

# 可执行文件输出
DESTDIR = .
TARGET = lab4

