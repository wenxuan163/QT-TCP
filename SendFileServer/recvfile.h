#ifndef RECVFILE_H
#define RECVFILE_H

#include <QThread>
#include <QTcpSocket>
#include <QFile>

class RecvFile : public QThread
{
    Q_OBJECT
public:
    // 修改构造函数，在构造函数时传参给该子线程进行tcp对象的传输
    explicit RecvFile(QTcpSocket* tcp, QObject *parent = nullptr);

protected:
    void run() override;

private:
    QTcpSocket* m_tcp;

signals:
    void sendOver();
};

#endif // RECVFILE_H
