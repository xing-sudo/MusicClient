QT += widgets multimedia sql
DEFINES+=QT_NO_DEBUG_OUTPUT
CONFIG += c++17

# 确保源文件以 UTF-8 编码编译，解决中文乱码
CODECFORTR = UTF-8

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    btform.cpp \
    commonpage.cpp \
    listitem.cpp \
    lyrics.cpp \
    main.cpp \
    music.cpp \
    musiclist.cpp \
    musicslider.cpp \
    recbox.cpp \
    recboxitem.cpp \
    song.cpp \
    volumntool.cpp

HEADERS += \
    btform.h \
    commonpage.h \
    listitem.h \
    lyrics.h \
    music.h \
    musiclist.h \
    musicslider.h \
    recbox.h \
    recboxitem.h \
    song.h \
    volumntool.h

FORMS += \
    btform.ui \
    commonpage.ui \
    listitem.ui \
    lyrics.ui \
    music.ui \
    musicslider.ui \
    recbox.ui \
    recboxitem.ui \
    volumntool.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    Resoures.qrc
