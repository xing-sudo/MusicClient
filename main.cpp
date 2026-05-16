#if _MSC_VER >= 1600
#pragma execution_character_set("utf-8")
#endif

#include "music.h"

#include <QApplication>// Qt5 兼容；Qt6 下此头已移除，需确保 .pro 中 CODECFORTR = UTF-8

int main(int argc, char *argv[])
{
    // 确保字符串字面量和本地 8 位编码都使用 UTF-8
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
#endif
    QApplication a(argc, argv);
    QSharedMemory sharedmemory("client");
    if(sharedmemory.attach())
    {
        QMessageBox::information(nullptr,"client","client has runing");
        return 0;
    }
    sharedmemory.create(1);
    Music w;
    w.show();
    return QCoreApplication::exec();
}