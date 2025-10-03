#ifndef SENDFILE_H
#define SENDFILE_H

#include <QObject>
#include <QTcpSocket>
#include <QFile>
#include <QFileInfo>

class SendFile : public QObject
{
    Q_OBJECT
public:
    explicit SendFile(QObject *parent = nullptr);

    // 连接服务器
    void connectServer(QString ip, unsigned short port);

    // 发送文件
    void sendFile(QString path);

signals:
    void connectOK(); // 自定义信号，连接成功的信号
    void connectOver(); // 自定义信号，断开的信号
    void currentPercent(int percent); // 自定义信号，文件发送的进度百分比

private:
    QTcpSocket* m_tcp; // 因为连接服务器函数和发送文件函数都要用到这个m_tcp对象，所以变成成员对象
};

#endif // SENDFILE_H
