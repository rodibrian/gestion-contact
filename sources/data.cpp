#include "data.h"

Data::Data()
{
    init();
}

void Data::init() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("contact.db");

    if (db.open()) { };

    sql = new QSqlQuery(db);

    query ="";
}

void Data::insertContact(QString nom, QString num) {
    query = "INSERT INTO personne(id,nom,numero) VALUES (NULL,'"+nom+"','"+num+"')";

    sql->exec(query);
}


void Data::appel(QString num,int t) {

    int id = getID_personne(num);
    QString nom="";

    if (id != 0)
        nom = getName_personne(id);
    else
        nom = inconnu;


    appel_nom = nom;

    insertHistorique(num,t);

}

int Data::getID_personne(QString num) {
    int id = 0;

    query = "SELECT * FROM personne WHERE numero='"+num+"' LIMIT 1";

    if (sql->exec(query)) {
        while(sql->next())
        id = sql->value(0).toInt();
    }

    return id;
}

QString Data::getName_personne(int id) {
    QString nom = inconnu;

    query = "SELECT * FROM personne WHERE id="+QString::number(id)+" LIMIT 1";
    if (sql->exec(query)) {
        while (sql->next())
        nom = sql->value(1).toString();
    }

    return nom;
}
QString Data::getNumero_personne(int id) {
    QString num = "+261 00 00 000 00";

    query = "SELECT * FROM personne WHERE id="+QString::number(id)+" LIMIT 1";
    if (sql->exec(query)) {
        while (sql->next())
        num = sql->value(2).toString();
    }


    return num;
}

void Data::insertHistorique(QString numero, int t) {
    int duree = t;
    query = "INSERT INTO historique (id,numero,duree) VALUES (NULL,'"+numero+"',"+QString::number(duree)+")";
    sql->exec(query);
}


void Data::removeContact(int id) {
    query = "DELETE FROM personne WHERE id="+QString::number(id);
    sql->exec(query);
}

// count


int Data::nContact() {
    int n = 0;
    QString query = "SELECT COUNT(id) FROM personne";
    if (sql->exec(query)) {
        sql->next();
        n = sql->value(0).toInt();
    }
    return n;
}

int Data::nHistorique() {
    int n = 0;
    QString query = "SELECT COUNT(id) FROM historique";
    if (sql->exec(query)) {
        sql->next();
        n = sql->value(0).toInt();
    }
    return n;
}

