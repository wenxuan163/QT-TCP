#include "mainwindow.h"
#include "./ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("服务器界面");

    ui->port->setText("8899"); // 设置ui界面中的子类port的值（即端口的那个文本框）

    // 创建监听的服务器对象
    m_s = new QTcpServer(this); // 为该对象设置MainWindow为父对象，加入到QT的对象树中，释放父对象时即可释放该对象

    connect(m_s, &QTcpServer::newConnection, this, [=]() {
        m_tcp = m_s->nextPendingConnection();
        m_status->setText("已连接"); // 连接成功，修改状态栏

        // 检测tcp是否readyRead，可以接收数据
        connect(m_tcp, &QTcpSocket::readyRead, this, [=]() {
            QByteArray data = m_tcp->readAll();
            ui->record->append("客户端Info：" + data);
        });

        connect(m_tcp, &QTcpSocket::disconnected, this, [=]() {
            m_tcp->close(); // 关闭连接
            m_tcp->deleteLater(); // delete m_tcp
            m_status->setText("未连接"); // 断开连接连接，修改状态栏
        });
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

// 设置监听服务按钮的click后触发的槽函数
void MainWindow::on_setListen_clicked()
{
    unsigned short port = ui->port->text().toUShort();
    m_s->listen(QHostAddress::Any, port); // 进行连接
    ui->setListen->setDisabled(true); // 将设置监听服务按钮设置为不可用

}

// 设置发送信息按钮的click后触发的槽函数
void MainWindow::on_sendMsg_clicked()
{
    QString msg = ui->msg->toPlainText(); // 将要发送的信息以纯文本方式读取
    m_tcp->write(msg.toUtf8());
    ui->record->append("服务器Info：" + msg);
}

