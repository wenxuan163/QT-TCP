#include "recvfile.h"

RecvFile::RecvFile(QTcpSocket* tcp, QObject *parent)
    : QThread{parent}
{
    m_tcp = tcp;
}

void RecvFile::run()
{
    QFile* file = new QFile("E:/MyLearningProject/QT-TCP/SendFileServer/txtFile/Resv.txt"); // 在磁盘创建一个文件，接收存储客户端所传来的文件
    file->open(QFile::WriteOnly);

    // 接收数据
    connect(m_tcp, &QTcpSocket::readyRead, this, [=]() {
        static int count = 0; // 目前已经读取文件的大小
        static int total = 0; // 客户端首次传输时，传送过来的文件总大小参数
        // 若是第一次接收
        if(count == 0) {
            m_tcp->read((char*)&total, 4); // 读取客户端首次发送时传输的4个字节（文件大小信息），存到total中
        }
        // 读取剩余的数据
        QByteArray all = m_tcp->readAll();
        count += all.size();
        file->write(all); // 将读取的数据存到磁盘文件中

        // 判断数据是否读取接收完毕，若读取完毕则关闭释放连接资源
        if(count == total) {
            m_tcp->close();
            m_tcp->deleteLater();
            file->close();
            file->deleteLater();
            emit sendOver(); // 向主线程发送结束的信号
        }
    });

    // 让该子线程进入事件循环（等待）
    exec();
}
