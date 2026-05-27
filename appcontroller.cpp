#include "appcontroller.h"

AppController::AppController(QObject *parent)
    : QObject{parent}
{
    game_ = new ChessGame();
}

AppController::~AppController(){
    delete game_;
}

ChessGame* AppController::game(){
    return game_;
}