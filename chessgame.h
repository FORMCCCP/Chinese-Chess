#pragma once

#include <QObject>
#include <QVariantMap>
#include <QPoint>

class Step;

class ChessGame : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList pieces READ pieces NOTIFY piecesChanged)                            // 棋子
    Q_PROPERTY(QVariantList possibleMoves READ possibleMoves NOTIFY possibleMovesChanged)       // 可移动点位
    Q_PROPERTY(QVariantMap lastMove READ lastMove NOTIFY lastMoveChanged)                       // 棋子轨迹

    Q_PROPERTY(QString currentTurnText READ currentTurnText NOTIFY turnStateChanged)            // 当前回合阵营显示
    Q_PROPERTY(QString sideText READ sideText NOTIFY turnStateChanged)                          // 玩家阵营

    Q_PROPERTY(int turnCount READ turnCount NOTIFY turnCountChanged)                            // 当前回合数
    Q_PROPERTY(QString modeText READ modeText NOTIFY modeChanged)                               // 当前模式
    Q_PROPERTY(QString checkText READ checkText NOTIFY checkMessageChanged)                     // 将军提示
    Q_PROPERTY(bool aiThinking READ aiThinking NOTIFY aiThinkingChanged)                        // 当前Ai思考

    Q_PROPERTY(bool gameOver READ gameOver NOTIFY gameOverChanged)
    Q_PROPERTY(QString gameOverText READ gameOverText NOTIFY gameOverChanged)

public:
    explicit ChessGame(QObject *parent = nullptr);

    QVariantList pieces() const;
    QVariantList possibleMoves() const;
    QVariantMap lastMove() const;
    QString modeText() const;
    QString currentTurnText() const;
    QString sideText() const;
    QString checkText() const;
    bool aiThinking() const;
    bool turn() const;
    bool side() const;
    int turnCount() const;
    bool localTurn() const;
    bool gameOver() const;
    QString gameOverText() const;

    Q_INVOKABLE void clickCell(int row, int col);   // 点击处理
    Q_INVOKABLE void surrender();                   // 认输
    Q_INVOKABLE void undoLastStep();                // 悔棋

    void clearBoard();  // 情空棋盘
    void startAiGame(); //开始人机对战
    void startNetworkGame(bool sideIsRed);  // 开始网络对战

    void AiEngineMove(int fromRow, int fromCol, int toRow, int toCol);
    void PlayerRemoteMove(int fromRow, int fromCol, int toRow, int toCol);
    void opponentSurrender(); // 对方认输事件

signals:
    void piecesChanged();            // 棋子状态变化
    void possibleMovesChanged();    // 棋子可移动点位高亮变化
    void lastMoveChanged();         // 棋子最后一步移动轨迹发生变化
    void turnStateChanged();        // 回合状态发生改变
    void turnCountChanged();        // 回合数发生改变
    void modeChanged();             // 游戏模式发生改变
    void checkMessageChanged();     // 将军状态发生改变
    void aiThinkingChanged();       // AI思考状态发生改变
    void gameOverChanged();         // 游戏结束发生改变

    void sendMove(int frowRow, int fromCol, int toRow, int toCol);  //  发送移动
    void aiMoveRequested(const QString& fen);

private:
    enum PieceType{
        KING,SHI,XIANG,MA,CHE,PAO,BING
    };
    enum Mode{
      NoMode,AiMode,NetMode
    };
    struct Piece{
        int row;
        int col;
        int id;
        bool dead;
        bool red;
        PieceType type;
    };
    void resetState();  // 重置游戏状态
    void loadPieces(bool rotateForRed); // 加载棋子
    void rotatePiece(Piece& piece);     // 翻转棋子坐标
    QString imageSource(const Piece& piece) const;    // 图片资源



    // 移动判断相关
    int getPieceId(int row, int col);   // 获取棋子id
    void click(int pieceId, int row, int col);  // 根据点击位置和棋子id进行选择或移动操作
    void trySelectPiece(int pieceId);       // 尝试选择棋子
    void tryMovePiece(int killId, int row, int col);    // 尝试移动棋子
    bool canSelect(int id); // 判断是否可以选择某个棋子
    bool sameColor(int id1, int id2); // 判断两个棋子是否同色
    void findAllPosMove(int id);    // 查找某个棋子的所有合法移动位置
    bool isMoveLegal(int selectedid, int row, int col, int killid); // 判断移动是否合法
    bool canMove(int id, int row, int col);
    bool canMoveKING(int id, int row, int col); // 王移动
    bool canMoveSHI(int id, int row, int col);  // 士移动
    bool canMoveXIANG(int id, int row, int col);// 象移动
    bool canMoveMA(int id, int row, int col);   // 马移动
    bool canMoveCHE(int id, int row, int col);  // 车移动
    bool canMovePAO(int id, int row, int col);  // 炮移动
    bool canMoveBING(int id, int row, int col);  // 兵移动
    bool isBottomSide(int id); // 判断底方
    int realtion(int fRow, int fCol, int tRow, int tCol);   // 两个位置之间的关系
    int getPieceCountAtLine(int fRow, int fCol, int tRow, int tCol); // 两点之间的棋子数
    bool isInCheck(bool side);  // 判断将军状态
    int findKingId(bool side); // 查找王棋ID
    bool isAttacked(int row, int col, bool side);   // 某个位置是否被某一方攻击
    bool hasAnyLegalMove(bool side);    // 某一方是否有任何合法的移动
    void move(int selectedId, int killId, int row, int col);    // 移动操作，判断网络发送/Ai发送处理
    void movePiece(int selectedId, int row, int col);           // 移动棋子
    void killPiece(int killId);                                 // 吃子操作
    void updateCheckState();                // 更新将军状态
    void updataGameOverState();             // 更新游戏结束状态
    QString generateFEN() const;



    // 保存移动
    void saveStep(int fromRow, int fromCol, int toRow, int toCol, int moveId, int killId);
    // 悔棋
    void undoStep();


    QVector<Piece> pieces_;         // 棋子
    QVector<QPoint> possibleMoves_; // 可能的点位
    QVector<Step*> steps_;          // 存储移动
    QVariantMap lastMove_;          // 最后一步移动

    int selectedId_ = -1;       // 选中棋子ID
    bool turn_ = true;          // 当前回合
    bool side_;                 // 玩家阵营
    int turnCount_ = 1;         // 当前回合数
    Mode mode_ = NoMode;        // 当前游戏模式
    bool redCheck_ = false;     // 红方将军情况
    bool blackCheck_ = false;   // 黑方将军情况
    QString checkMessage_;      // 将军消息
    bool gameOver_ = false;     // 游戏结束标志
    QString gameOverText_;
    bool aiThinking_ = false;   // AI思考标志

};

