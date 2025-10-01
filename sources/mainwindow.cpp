#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <iostream>
#include <string>

using namespace std;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->widget_Conatc->setVisible(0);

    ui->widget_newC->setVisible(0);
    ui->widget_Appel->setVisible(0);

    data = new Data();

    loadAll();

    initTime();


    ui->tabWidget->setCurrentIndex(0);

    setFixedSize(width(),height());

}

void MainWindow::initTime() {
    temps = new QTimer(this);

    connect(temps,SIGNAL(timeout()),this,SLOT(leTemps()));
}

void MainWindow::startChrono() {
    t = 0;
    temps->start(1000);
}

void MainWindow::leTemps() {
    t++;

    ui->labelCall_1->setVisible(t%2);
    ui->labeCall_2->setVisible(t%2);

    QString str = "Durée d'appel - " + dureeAppel(t);

    ui->Appel_lDurree->setText(str);
}

QString MainWindow::dureeAppel(int t) {
    int t_min = int(t/60);
    int t_sec = t%60;

    QString str_sec,str_min;
    str_sec = (t_sec<10) ? "0"+QString::number(t_sec) : QString::number(t_sec);
    str_min = (t_min<10) ? "0"+QString::number(t_min) : QString::number(t_min);

    if(t_min == 0) return str_sec + "sec";
    else return str_min + "min " + str_sec + "sec";
}

void MainWindow::loadAll() {

    // CONTACT

    //effectif

    int nContact = data->nContact();

    ui->Ctc_lTitle->setText(QString::number(nContact) + " Contact Enregistrés");

    // liste

    ui->Ctc_lisContact->clear();

    if (data->sql->exec("SELECT * FROM personne")) {
        while(data->sql->next()) {
            QString str = QString::number(data->sql->value(0).toInt()) + " - " + data->sql->value(1).toString() + " (" + data->sql->value(2).toString() + ")";
            ui->Ctc_lisContact->addItem(new QListWidgetItem(str));
        }
    }

    //HISTORIQUE

    //effectif

    int nHst = data->nHistorique();

    ui->Hst_lTitle->setText(QString::number(nHst) + " Historique Enregistrés");

    ui->Hst_listCall->clear();

    int nPers = data->nContact();
    int indice = 0;
    QString strAff,strNom = inconnu;

    if (data->sql->exec("SELECT * FROM historique,personne")) {
        while(data->sql->next()) {

            if (indice<nPers) {

                if (data->sql->value(1).toString() == data->sql->value(5).toString()) {
                    strNom = data->sql->value(4).toString();
                }
                indice++;
            }

            if (indice == nPers) {

                indice = 0;

                if (strNom == inconnu)
                    strAff = data->sql->value(1).toString();
                else strAff = strNom;

                QString str = QString::number(data->sql->value(0).toInt()) + " - " + strAff + " (duree d'appel: "+ dureeAppel(data->sql->value(2).toInt())+")";
                ui->Hst_listCall->addItem(new QListWidgetItem(str));

                strNom = inconnu;
            }

        }
    }

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_Home_btnAdd_clicked()
{
    ui->widget_Conatc->setVisible(1);
    ui->widget_newC->setVisible(1);

    ui->NewC_iNumero->setText(ui->home_iNumber->text());
}

void MainWindow::on_NewC_btnSave_clicked()
{
    if (ui->NewC_iNom->text() != "" && ui->NewC_iNumero->text() != "") {
        QString nom = ui->NewC_iNom->text(), numero = ui->NewC_iNumero->text();

        data->insertContact(nom,numero);

        ui->home_iNumber->setText("");

        QMessageBox::information(this,"Enregistré","Enregistrement reussi!");

        ui->widget_newC->setVisible(0);
        ui->widget_Conatc->setVisible(0);


        loadAll();

    }
    else {
        QMessageBox::critical(this,"Erreur","Veuillez remplir les champs svp!");
    }
}

void MainWindow::on_NewC_btnCancel_clicked()
{
    ui->widget_newC->setVisible(0);
    ui->widget_Conatc->setVisible(0);
}

void MainWindow::on_Appel_btnEndCall_clicked()
{
    temps->stop();

    data->appel(ui->home_iNumber->text(),t);

    loadAll();

    QMessageBox::information(this,"Appel terminé","Appel terminé, durée: "+dureeAppel(t));
    ui->widget_Conatc->setVisible(0);
    ui->widget_Appel->setVisible(0);

    ui->Appel_lDurree->setText("Durée d'appel - 00sec");
}

void MainWindow::on_Home_btnCall_clicked()
{


    if (ui->home_iNumber->text() != "") {

        startChrono();

        ui->widget_Conatc->setVisible(1);
        ui->widget_Appel->setVisible(1);

        QString num = ui->home_iNumber->text();

        QString nom = data->getName_personne(data->getID_personne(num));
        ui->Appel_lAppelPersonne->setText("Appel de " + nom);
        ui->Appel_lnumero->setText(num);
    }
    else {
        QMessageBox::critical(this,"Numero Vide","Numero Vide!");
    }
}

void MainWindow::on_Hst_btnZero_clicked()
{
    data->sql->exec("DELETE FROM historique");
    QMessageBox::information(this,"Remise Zero","Historique d'appel vidé!");
    loadAll();
}

void MainWindow::on_Ctc_btnCall_clicked()
{


    if (ui->Ctc_lisContact->currentItem() != NULL) {

        QString contact = ui->Ctc_lisContact->currentItem()->text();
        string strId = contact.toStdString().substr(0,contact.toStdString().find(' -'));
        QString id = strId.c_str();

        QString num = data->getNumero_personne(id.toInt());

        ui->home_iNumber->setText(num);
        on_Home_btnCall_clicked();
    }
}

void MainWindow::on_Ctc_btnDel_clicked()
{
    if (ui->Ctc_lisContact->currentItem() != NULL) {

        ui->Ctc_lisContact->currentItem()->setBackgroundColor(QColor("red"));

        QString contact = ui->Ctc_lisContact->currentItem()->text();
        string strId = contact.toStdString().substr(0,contact.toStdString().find(' -'));
        QString id = strId.c_str();

       data->removeContact(id.toInt());

        QMessageBox::information(this,"Contact supprimé","Contact supprimé avec succès!");

        loadAll();

    }
}

void MainWindow::on_Ctc_btnNew_clicked()
{
    on_Home_btnAdd_clicked();
    ui->NewC_iNom->setText("");
}
