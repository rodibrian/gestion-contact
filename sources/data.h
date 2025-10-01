#ifndef DATA_H
#define DATA_H

#include <iostream>
#include <QtSql>
#include <QDebug>
#include <QFileInfo>
#include <QMessageBox>

#define inconnu "Numero inconnu"

class Data
{
public:
    Data();

    void init();

    void insertContact(QString nom,QString num);
    void removeContact(int id);

    void insertHistorique(QString numero,int t);

    int nContact();
    int nHistorique();

    void appel(QString num,int t);

    int getID_personne(QString num);

    QString appel_nom;

    QString getName_personne(int id);
    QString getNumero_personne(int id);

    QSqlQuery* getSQL() {return sql;}
    QSqlQuery* getQUERY() {return sql;}

// should be private but code is difficult

    QSqlDatabase db;
    QSqlQuery* sql;
    QString query;
};

#endif // DATA_H
