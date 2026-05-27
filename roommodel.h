#pragma once

#include <QAbstractListModel>
#include <QVector>

struct Room{
    QString id;             // 房间id,唯一性(ip+port)
    QString name;           // 房间名
    QString ip;             // 房间ip
    quint16 port = 0;       // 房间端口
    qint64 lastSeenMs = 0;  // 上次显示时间
};

class RoomModel : public QAbstractListModel
{
    Q_OBJECT
public:
    explicit RoomModel(QObject* parent = nullptr);

//     enum Role{
//         RoomNameRole = Qt::UserRole + 1,    // 房间名
//         IpRole,                             // ip地址
//         PortRole,                           // 端口
//         PointTextRole,                      // 文字显示
//     };

//     int rowCount(const QModelIndex& parent = QModelIndex()) const override;
//     QVariant data(const QModelIndex& index, int role) const override;
//     QHash<int, QByteArray> roleNames() const override;

//     // 更新房间列表(增添新房间或更新房间信息)
//     void updateRooms(QString& id, QString& roomName, quint16 port, qint64 lastSeenMs);
//     void removeExpired(qint64 expireBeforeMs);  // 清除超过这个时间戳的房间
//     void clear();   // 清空所有房间条目

//     QString ipAt(int row);
//     int portAt(int row);

// private:
//     int indexFromId(QString& id);   // 根据id返回对应索引

//     QVector<Room> rooms_;
};

