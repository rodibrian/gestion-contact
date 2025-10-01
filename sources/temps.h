#ifndef TEMPS_H
#define TEMPS_H

#include <QtCore>

class Temps: public QObject
{
    Q_OBJECT

public:
    Temps();
    QTimer* timer;

    long int timestamp;

public slots:
    void leTemps();
};

#endif // TEMPS_H
