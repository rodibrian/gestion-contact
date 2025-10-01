#include "temps.h"

#include <QtCore>
#include <QDebug>

#include <iostream>

using namespace std;

Temps::Temps()
{
    timestamp = 0;

    timer = new QTimer(this);

    connect(timer,SIGNAL(timeout()),this,SLOT(leTemps()));

    timer->start(1000);
}

void Temps::leTemps(){
    timestamp++;

    qDebug() << QString::number(timestamp);
}
