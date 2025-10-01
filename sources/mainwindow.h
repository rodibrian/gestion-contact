#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "data.h"

#define inconnu "Numero inconnu"

#include <QTimer>
#include <QtCore/QCoreApplication>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    void loadAll();

    Data* data;

    QTimer *temps;

    long int t = 0;

    QString dureeAppel(int t);


    void initTime();

    void startChrono();

    
private slots:
    void on_Home_btnAdd_clicked();

    void on_NewC_btnSave_clicked();

    void on_NewC_btnCancel_clicked();

    void on_Appel_btnEndCall_clicked();

    void on_Home_btnCall_clicked();

    void on_Hst_btnZero_clicked();

    void on_Ctc_btnCall_clicked();

    void on_Ctc_btnDel_clicked();

    void leTemps();

    void on_Ctc_btnNew_clicked();

private:
    Ui::MainWindow *ui;

};

#endif // MAINWINDOW_H
