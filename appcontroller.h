#pragma once
#include <QObject>
#include "chessgame.h"

class AppController : public QObject
{
    Q_OBJECT
public:
    explicit AppController(QObject *parent = nullptr);

signals:
};

