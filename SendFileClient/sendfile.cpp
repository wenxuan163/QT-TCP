#include "sendfile.h"

SendFile::SendFile(QObject *parent)
    : QObject{parent}
{}

void SendFile::connectServer(QString ip, unsigned short port)
{
    m_tcp = new QTcpSocket;
    m_tcp->connectToHost(QHostAddress(ip), port);
    // 将QtcpSocket类发出的连接成功信号 连接 自定义SendFile自定义的连接成功信号
    connect(m_tcp, &QTcpSocket::connected, this, &SendFile::connectOK);
    // 判断什么时候断开连接，进行操作
    connect(m_tcp, &QTcpSocket::disconnected, this, [=]() {
        m_tcp->close();
        m_tcp->deleteLater();
        emit connectOver();
    });
}

void SendFile::sendFile(QString path)
{
    // 子线程进行打开文件
    QFile file(path);
    QFileInfo info(path);
    int fileSize = info.size();

    file.open(QFile::ReadOnly);

    while (!file.atEnd()) {
        static int sendLine = 0;
        // 若是第一次发送，则先将文件大小信息传送给服务器
        if(sendLine == 0) {
            m_tcp->write((char*)&fileSize, 4); // 固定发送4个字节（int）文件大小的信息
        }

        QByteArray line = file.readLine();
        sendLine += line.size();
        int percent = (sendLine*100 / fileSize);
        emit currentPercent(percent); // 将计算出来的文件传输百分比发出信号给主线程，主线程即可进行更新进度条
        m_tcp->write(line);
    }
}
