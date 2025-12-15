#include "ip.h"
#include <QHBoxLayout>
#include <QMenuBar>
#include <QFileDialog>
#include <QDebug>
IP::IP(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle (QStringLiteral("影像處理"));
    central =new QWidget();
    QHBoxLayout *mainLayout = new QHBoxLayout (central);
    imgWin = new QLabel();
    QPixmap *initPixmap = new QPixmap (300,200);
    initPixmap->fill(QColor (255, 255, 200));
    imgWin->resize (300,200);
    imgWin->setScaledContents(true);
    imgWin->setPixmap(*initPixmap);
    mainLayout->addWidget (imgWin);
    setCentralWidget (central);
    createActions();
    createMenus();
    createToolBars();
}

IP::~IP() {}

void IP::createActions()
{
    openFileAction = new QAction (QStringLiteral("開啟檔案&0"),this);
    openFileAction->setShortcut (tr("Ctrl+0"));
    openFileAction->setStatusTip (QStringLiteral("開啟影像檔案"));
    connect (openFileAction, SIGNAL (triggered()), this, SLOT (showOpenFile()));

    exitAction = new QAction (QStringLiteral("結束&Q"),this);
    exitAction->setShortcut (tr("Ctrl+Q"));
    exitAction->setStatusTip (QStringLiteral("退出程式"));
    connect (exitAction, SIGNAL (triggered()), this, SLOT (close()));

    ZoomIn = new QAction(QStringLiteral("放大"), this);
    ZoomIn->setShortcut(tr("Ctrl+["));
    connect(ZoomIn, SIGNAL(triggered()), this, SLOT(zoomin()));

    ZoomOut = new QAction(QStringLiteral("縮小"), this);
    ZoomOut->setShortcut(tr("Ctrl+]"));
    connect(ZoomOut, SIGNAL(triggered()), this, SLOT(zoomout()));
}
void IP::createMenus()
{
    fileMenu =menuBar()->addMenu (QStringLiteral ("檔案&F"));
    fileMenu->addAction (openFileAction);
    fileMenu->addAction(exitAction);
    fileMenu =menuBar()->addMenu (QStringLiteral ("工具&T"));
    fileMenu->addAction(ZoomIn);
    fileMenu->addAction(ZoomOut);
}
void IP::createToolBars()
{
    fileTool = addToolBar("file");
    fileTool->addAction (openFileAction);
    fileTool->addAction (ZoomIn);
    fileTool->addAction (ZoomOut);
}
void IP::loadFile (QString filename)
{
    qDebug() <<QString("file name: %1").arg (filename);
    QByteArray ba=filename.toLatin1();
    printf("FN:%s\n", (char *) ba.data());
    img.load(filename);
    imgWin->setPixmap (QPixmap:: fromImage(img));
}
void IP::showOpenFile()
{
    filename = QFileDialog::getOpenFileName (this,
                                            QStringLiteral("開啟影像"),
                                            tr("."),
                                            "bmp(*.bmp);;png(*.png)"
                                            ";; Jpeg (*.jpg)");
    if (!filename.isEmpty())
    {
        if (img.isNull())
        {
            loadFile(filename);
        }
        else
        {
            IP *newIPWin = new IP();
            newIPWin->show();
            newIPWin->loadFile(filename);
        }
    }
}
void IP::zoomin()
{
    QImage ZoomIned;
    ZoomIned=img.scaled(img.width()*2,img.height()*2);
    QLabel *ret=new QLabel;
    ret->setPixmap(QPixmap::fromImage(ZoomIned));
    ret->show();
}
void IP::zoomout()
{
    QImage ZoomOuted;
    ZoomOuted=img.scaled(img.width()/2,img.height()/2);
    QLabel *ret=new QLabel;
    ret->setPixmap(QPixmap::fromImage(ZoomOuted));
    ret->show();
}
