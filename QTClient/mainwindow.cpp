#include "mainwindow.h"
#include "./ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("客户端界面");

    ui->port->setText("8899"); // 设置ui界面中的子类port的值（即端口的那个文本框）
    ui->ip->setText("127.0.0.1"); // 设置ip地址默认本机
    ui->disconnectServer->setDisabled(true); // 还未连接时，断开连接的按钮应该为不可用

    // 创建监听的服务器对象
    m_tcp = new QTcpSocket(this); // 为该对象设置MainWindow为父对象，加入到QT的对象树中，释放父对象时即可释放该对象

    // 客户端接收服务器发送的信息
    connect(m_tcp, &QTcpSocket::readyRead, this, [=]() {
        QByteArray data = m_tcp->readAll();
        ui->record->append("服务器Info：" + data);
    });

    // 服务器发送断开连接的信号
    connect(m_tcp, &QTcpSocket::disconnected, this, [=]() {
        m_tcp->close(); // 关闭连接
        m_status->setText("未连接"); // 断开连接连接，修改状态栏
        ui->record->append("已与服务器断开连接....");
        ui->connectServer->setEnabled(true);
        ui->disconnectServer->setDisabled(true); // 更改连接和断开连接按钮的状态
    });

    // 判断修改连接状态栏
    connect(m_tcp, &QTcpSocket::connected, this, [=]() {
        m_status->setText("已连接");
        ui->record->append("连接服务器成功....");
        ui->connectServer->setDisabled(true);
        ui->disconnectServer->setEnabled(true); // 更改连接和断开连接按钮的状态
    });

    // 状态栏（显示服务器的连接状态）
    m_status = new QLabel; // 状态栏析构时，该Label也析构
    m_status->setText("未连接");
    ui->statusbar->addWidget(new QLabel("连接状态："));
    ui->statusbar->addWidget(m_status);

}

MainWindow::~MainWindow()
{
    delete ui;
}


// 设置发送信息按钮的click后触发的槽函数
void MainWindow::on_sendMsg_clicked()
{
    QString msg = ui->msg->toPlainText(); // 将要发送的信息以纯文本方式读取
    m_tcp->write(msg.toUtf8());
    ui->record->append("客户端Info：" + msg);
}


// 设置连接服务器的槽函数
void MainWindow::on_connectServer_clicked()
{
    QString ip = ui->ip->text();
    unsigned short port = ui->port->text().toUShort(); // 函数要求port应该是Qt的16位无符号整数，正好unsigned short与之一致
    m_tcp->connectToHost(QHostAddress(ip), port);
}


void MainWindow::on_disconnectServer_clicked()
{
    m_tcp->close(); // 断开连接
    ui->connectServer->setEnabled(true);
    ui->disconnectServer->setDisabled(true); // 更改连接和断开连接按钮的状态
}

