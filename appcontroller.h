#pragma once
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include "chessgame.h"
#include "enginemanger.h"
#include "roomdiscovery.h"

class AppController : public QObject
{
    Q_OBJECT
    // Q_PROPERTY(int pageIndex READ pageIndex NOTIFY pageChanged)
    // Q_PROPERTY(QObject* roomListModel READ roomListModel CONSTANT)
    // Q_PROPERTY(QString connectionText READ connectionText NOTIFY connectionTextChanged)
    // Q_PROPERTY(bool dialogVisible READ dialogVisible NOTIFY dialogChanged)
    // Q_PROPERTY(bool dialogNeedsButton READ dialogNeedsButton NOTIFY dialogChanged)
    // Q_PROPERTY(QString dialogText READ dialogText NOTIFY dialogChanged)


public:
    explicit AppController(QObject *parent = nullptr);
    ~AppController();

    ChessGame* game();

//     int pageIndex() const;
//     QString connectionText() const;
//     bool dialogVisible() const;
//     bool dialogNeedsButton() const;
//     QString dialogText() const;
//     QObject* roomListModel() const;
//     //bool waittingMove() const;

//     Q_INVOKABLE void showMainMenu();                            // 主菜单页面
//     Q_INVOKABLE void showNetMenu();                             // 网络联机页面
//     Q_INVOKABLE void startAiGame();                             // 开始人机对战
//     Q_INVOKABLE void hostNetworkGame();                         // 建房(服务端)
//     Q_INVOKABLE void joinNetworkGame(QString& ip, int port);    // 进入房间(客户端)
//     Q_INVOKABLE void joinDiscoveredRoom(int index);             // 通过局域网进入房间

//     Q_INVOKABLE void leaveGame();       // 离开游戏，清理游戏状态
//     Q_INVOKABLE void surrender();       // 投降
//     Q_INVOKABLE void requestUndo();     // 发送悔棋申请
//     Q_INVOKABLE void acceptDialog();    // 接受当前对话框选择
//     Q_INVOKABLE void rejectDialog();    // 拒绝当前对话选择
//     Q_INVOKABLE void closeDialog();     // 关闭当前对话框
// signals:
//     void pageChanged();
//     void connectionTextChanged();
//     void dialogChanged();
// private:
//     enum Page{
//         MenuPage,NetPage,GamePage,
//     };
//     enum DialogTypes{
//         NoDialog,UndoRequestDialog,InfoDialog,
//     };
//     enum MessageType{
//         CHESS_INIT,CHESS_MOVE,CHESS_SURRENDER,CHESS_UNDO_REQUEt,CHESS_UNDO_RESPONSE,
//     };

//     void resetNetwork();    // 重置TCP，关闭服务端和套接字，清空缓冲区
//     void resetGame();       // 重置游戏
//     QByteArray packMessage(MessageType cmd, QByteArray data = QByteArray());        // 数据封包
//     void processBuffer();           // 检查消息的完整性，并分离数据体和协议头
//     void carryMessage(QByteArray& data);    // 根据消息执行具体措施
//     void attachSocket();    // 附加套接字，设置套接字相关的连接
//     void showDialog(QString& text, bool needsButtons, DialogTypes type);
//     void setConnectionText();
//     void handleSocketDisconnected();    // 处理套接字断开连接的错误显示
//     void clearDialog();     // 清空重置对话框

//     // 数据消息 [协议头魔数 2字节][长度 2字节]   [命令标志 1字节][数据 n字节]
//     static constexpr quint16 PROTOCOL_HEADER = 0x0011;    // 协议头魔数
//     static constexpr int HRADER_SIZE = 4;       // 协议头大小(魔数 + 数据长度)

    ChessGame* game_;
//     EngineManger* engine_ = nullptr;
//     RoomDiscovery* roomDiscovery_ = nullptr;

//     QTcpServer* server_;
//     QTcpSocket* socket_;
//     QByteArray recvBuffer_;

//     Page page_;                 // 当前页面
//     QString connectionText_;    // 连接提示文本
//     //bool waittingMove_;         // 转圈等待

//     bool dialogVisible_;        // 对话框显示
//     bool dialogNeesdsButton_;   // 对话框是否需要按钮
//     QString dialogText_;        // 对话框文本
//     DialogTypes dialogType_;    // 对话框类型
};

