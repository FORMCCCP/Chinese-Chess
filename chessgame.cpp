#include "chessgame.h"
#include "step.h"

ChessGame::ChessGame(QObject *parent)
    : QObject{parent}
{}


QVariantList ChessGame::pieces() const{
    QVariantList list;
    list.reserve(pieces_.size());   // 预先分配空间
    for(const Piece& piece : pieces_){
        QVariantMap map; // 以键值对的形式存储棋子信息
        map["id"] = piece.id;
        map["row"] = piece.row;
        map["col"] = piece.col;
        map["dead"] = piece.dead;
        map["red"] = piece.red;
        map["imageSource"] = imageSource(piece);
        map["selected"] = selectedId_;
        list.append(map);
    }
    return list;
}

QVariantList ChessGame::possibleMoves() const{
    // 以选择棋子可移动点位
    QVariantList list;
    list.reserve(possibleMoves_.size());
    for(const QPoint& point : possibleMoves_){
        QVariantMap map;
        map["row"] = point.x();
        map["col"] = point.y();
        list.append(map);
    }
    return list;
}
QVariantMap ChessGame::lastMove() const{
    // 返回最后一步移动的信息（起始点位，目标点位）
    return lastMove_;
}

QString ChessGame::modeText() const{
    if(mode_ == AiMode) return QString("人机对战");
    if(mode_ == NetMode) return QString("网络对战");
    return QString("未开始");
}

QString ChessGame::currentTurnText() const{
    // 返回当前回合阵营的文字
    return turn_ ? QString("红方") : QString("黑方");
}

QString ChessGame::sideText() const{
    // 返回玩家的阵营文字
    return side_ ? QString("红方") : QString("黑方");
}

QString ChessGame::checkText() const{
    // 将军提示
    return checkMessage_;
}
bool ChessGame::aiThinking() const{
    // 人机是否在思考
    return aiThinking_;
}
bool ChessGame::turn() const{
    return turn_;
}
bool ChessGame::side() const{
    return side_;
}
int ChessGame::turnCount() const{
    return turnCount_;
}
bool ChessGame::localTurn() const{
    // 是否为本地回合状态
    return turn_ == side_;
}
bool ChessGame::gameOver() const{
    return gameOver_;
}
QString ChessGame::gameOverText() const{
    return gameOverText_;
}




void ChessGame::clickCell(int row, int col){
    // 处理点击事件
    if(mode_ == NoMode || gameOver_) return;        // 游戏未开始
    if(mode_ == NetMode && turn_ != side_) return;  // 非本地玩家回合

    const int pieceId = getPieceId(row, col);   // 获取点击位置的棋子ID

    click(pieceId, row, col);
}

void ChessGame::surrender(){
    // 认输处理
    if(mode_ == NoMode || gameOver_) return;

    gameOver_ = true;
    aiThinking_ = false;
    gameOverText_ = side_ ? QString("红方认输") : QString("黑方认输");

    emit aiThinkingChanged();
    emit gameOverChanged();
}

void ChessGame::undoLastStep(){
    if(mode_ == NoMode || gameOver_) return;

    if(!steps_.isEmpty()) undoStep(); // 悔棋执行
    if(!steps_.isEmpty()) undoStep();
}




void ChessGame::clearBoard(){
    resetState(); // 重置游戏状态

    emit piecesChanged();
    emit possibleMovesChanged();
    emit lastMoveChanged();
    emit turnCountChanged();
    emit turnStateChanged();
    emit modeChanged();
    emit checkMessageChanged();
    emit aiThinkingChanged();
    emit gameOverChanged();

}

void ChessGame::startAiGame(){
    // 人机游戏启动
    resetState();
    mode_ = AiMode;
    side_ = true;
    loadPieces(true);

    emit piecesChanged();
    emit possibleMovesChanged();
    emit lastMoveChanged();
    emit turnCountChanged();
    emit turnStateChanged();
    emit modeChanged();
    emit checkMessageChanged();
    emit aiThinkingChanged();
    emit gameOverChanged();
}

void ChessGame::startNetworkGame(bool sideIsRed){
    // 网络对战启动
    resetState();
    mode_ = NetMode;
    side_ = sideIsRed;
    loadPieces(side_);

    emit piecesChanged();
    emit possibleMovesChanged();
    emit lastMoveChanged();
    emit turnCountChanged();
    emit turnStateChanged();
    emit modeChanged();
    emit checkMessageChanged();
    emit aiThinkingChanged();
    emit gameOverChanged();
}





void ChessGame::AiEngineMove(int fromRow, int fromCol, int toRow, int toCol){
    // ai引擎处理走棋事件
    if(gameOver_ || mode_ != AiMode) return;

    aiThinking_ = false;        // Ai思考改变
    emit aiThinkingChanged();

    const int moveId = getPieceId(fromRow, fromCol);
    const int killId = getPieceId(toRow, toCol);
    if(moveId == -1)return;
    if(!isMoveLegal(moveId, toRow, toCol, killId))return;
    move(moveId, killId, toRow, toCol);
}

void ChessGame::PlayerRemoteMove(int fromRow, int fromCol, int toRow, int toCol){
    // 处理对方玩家走棋事件
    if(gameOver_ || mode_ != NetMode) return;

    const int moveId = getPieceId(fromRow, fromCol);
    const int killId = getPieceId(toRow, toCol);
    if(moveId == -1)return;
    if(!isMoveLegal(moveId, toRow, toCol, killId))return;
    move(moveId, killId, toRow, toCol);
}

void ChessGame::opponentSurrender(){
    // 对方玩家认输事件处理
    if(mode_ == NoMode || gameOver_) return;

    gameOver_ = true;
    aiThinking_ = false;
    gameOverText_ = !side_ ? QString("红方认输") : QString("黑方认输");

    emit aiThinkingChanged();
    emit gameOverChanged();
}




void ChessGame::resetState(){
    // 重置游戏状态
    qDeleteAll(steps_);
    steps_.clear();
    pieces_.clear();
    possibleMoves_.clear();
    lastMove_.clear();

    selectedId_ = -1;
    turn_ = true;
    side_ = true;
    turnCount_ = 1;
    redCheck_ = false;
    blackCheck_ = false;
    mode_ = NoMode;
    checkMessage_.clear();
    aiThinking_ = false;
    gameOver_ = false;
    gameOverText_.clear();

}

void ChessGame::loadPieces(bool rotateForRed){
    // 棋子初始化
    struct InitPiece{
        int row; int col; PieceType type;
    };

    InitPiece initPieces[16] = {
        {0, 0, CHE}, {0, 1, MA}, {0, 2, XIANG}, {0, 3, SHI},
        {0, 4, KING}, {0, 5, SHI}, {0, 6, XIANG}, {0, 7, MA},
        {0, 8, CHE}, {2, 1, PAO}, {2, 7, PAO}, {3, 0, BING},
        {3, 2, BING}, {3, 4, BING}, {3, 6, BING}, {3, 8, BING},
    };

    pieces_.reserve(32);
    // 0~15为红   16~31为黑     默认上红下黑
    for(int id = 0; id < 32; ++id){
        Piece piece;
        piece.id = id;
        piece.dead = false;
        piece.red = id < 16;
        if(id < 16){
            piece.row = initPieces[id].row;
            piece.col = initPieces[id].col;
            piece.type = initPieces[id].type;
        }else{
            piece.row = 9 - initPieces[id - 16].row;
            piece.col = 8 - initPieces[id - 16].col;
            piece.type = initPieces[id - 16].type;
        }
        if(rotateForRed){
            rotatePiece(piece); // 反转棋盘
        }
        pieces_.append(piece);
    }
}

void ChessGame::rotatePiece(Piece& piece){
    // 反转棋子坐标
    piece.row = 9 - piece.row;
    piece.col = 8 - piece.col;
}

QString ChessGame::imageSource(const Piece& piece) const{
    // 根据类型返回棋子图片资源
    const QString color = piece.red ? QString("red") : QString("black");
    QString name;
    switch(piece.type){
        case KING: name = QString("KING"); break;
        case SHI: name = QString("SHI"); break;
        case XIANG: name = QString("XIANG"); break;
        case MA: name = QString("MA"); break;
        case CHE: name = QString("CHE"); break;
        case PAO: name = QString("PAO"); break;
        case BING: name = QString("BING"); break;
    }
        return QString("qrc:/images/%1%2.png").arg(color, name);
}






// int ChessGame::getPieceId(int row, int col){
//     // 获取交点上棋子的ID
//     for(const Piece& piece : pieces_){
//         if(piece.dead) continue;
//         if(piece.row == row && piece.col == col) return piece.id;
//     }
//     return -1;
// }
