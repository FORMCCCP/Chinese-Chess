#pragma once
#include "roommodel.h"
#include <QObject>
#include <QUdpSocket>
#include <QTimer>

class RoomDiscovery : public QObject
{
    Q_OBJECT
public:
    explicit RoomDiscovery(QObject* parent = nullptr);

//     QObject* roomListModel();

//     QString roomIpAt(int row);  // 返回对应行房间的ip
//     int roomPortAt(int row);    // 返回对于行房间的端口

//     void startBrowsing();   // 开始监听
//     void stopBrowsing();    // 停止监听

//     void startHosting(QString& roomName, quint16 port); // 开始广播
//     void stopHosting();                                 // 停止广播

// private:
//     void initSocketBound();     // 初始化UDP套接字并绑定到对于端口
//     void closeSocket();         // 关闭UDP
//     void broadcastRoom();       // 广播
//     void processDatas();        // 处理UDP套接字接受到的所有数据包
//     void pruneExpiredRooms();   // 移除过期的房间

//     static constexpr int ExpireAfterMs = 4500; // 房间信息过期的时间阈值
//     static constexpr quint16 DiscoveryPort = 11254; // UDP统一端口号

//     QUdpSocket* udpSocket_;
//     QTimer* broadcastTimer_;    // 广播定时器
//     QTimer* clearTimer_;        // 清理过期房间定时器
//     RoomModel roomModel_;
//     bool browsing_; // 监听标识
//     bool hosting_;  // 广播标识

//     QString roomName;       // 房间名
//     quint16 roomTcpPort;    // 房间端口
};

