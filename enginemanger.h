#pragma once
#include <QObject>
#include <QProcess>

class EngineManger : public QObject
{
    Q_OBJECT
public:
    EngineManger(QObject* parent = nullptr);
//     ~EngineManger();

//     bool start();
//     void stop();
//     bool requestBestMove(const QString &fen);   // 请求引擎执行走棋

// private slots:
//     void readOutPut();  // 读取引擎走的步骤，转化为起始交点和落子交点
// private:
//     void sendCommand(QString& command); // 向引擎写指令

//     QProcess* process_ = nullptr;
};


