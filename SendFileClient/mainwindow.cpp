#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->ip->setText("127.0.0.1");
    ui->port->setText("8899");
    ui->progressBar->setRange(0, 100);
    ui->progressBar->setValue(0); // 初始化进度条为0

    // 创建子线程对象
    QThread* t = new QThread;
    // 创建任务对象worker
    SendFile* worker = new SendFile;

    // 将任务对象worker放入子线程对象中
    worker->moveToThread(t);

    // 点击主界面的发送文件按钮，发送信号给子线程进行发送文件
    connect(this, &MainWindow::sendFileButton, worker, &SendFile::sendFile);
    // 当主界面获取到了ip和port后，即触发了startConnect信号后，worker则开始连接服务器
    connect(this, &MainWindow::startConnect, worker, &SendFile::connectServer);
    // 处理主线程发送的信号
    connect(worker, &SendFile::connectOK, this, [=]() {
        QMessageBox::information(this, "连接服务器", "服务器连接成功！");
    });

    connect(worker, &SendFile::connectOver, this, [=]() {
        // 断开连接，进行资源释放
        t->quit();
        t->wait();
        worker->deleteLater();
        t->deleteLater();
    });

    connect(worker, &SendFile::currentPercent, ui->progressBar, &QProgressBar::setValue);

    t->start(); // 启动该子线程
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_connectServer_clicked()
{
    QString ip = ui->ip->text();
    unsigned short port = ui->port->text().toUShort();
    emit startConnect(ip, port); // 在该槽函数获取到ip和port后，发送一个自定义的信号
}


void MainWindow::on_selectFile_clicked()
{
    QString path = QFileDialog::getOpenFileName(); // 获取所选磁盘文件的绝对路径
    if(path.isEmpty()) {
        QMessageBox::warning(this, "打开文件", "所选择文件路径不能为空");
        return;
    }

    ui->filePath->setText(path);
}


void MainWindow::on_sendFile_clicked()
{
    emit sendFileButton(ui->filePath->text());
}

