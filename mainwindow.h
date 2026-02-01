#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlTableModel>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

signals:
    void successfulConnectionDB();
    void connectionFinishedDB();
    void databaseError();
    void queryError();
    void modelSuccesfulChange();
    void modelChangeError();


private slots:
    void successfulConnectionDBSlot();
    void connectionFinishedDBSlot();
    void databaseErrorSlot();
    void queryErrorSlot();
    void modelSuccesfulChangeSlot();
    void modelChangeErrorSlot();
    void dataChangedSlot();

    void on_exitButton_clicked();
    void on_submitButton_clicked();
    void on_cancelButton_clicked();


    void on_createButton_clicked();

    void on_tableView_clicked(const QModelIndex &index);

    void on_deleteButton_clicked();

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


private:
    void init();
    void connectSignals();
    void createStructure();
    void createTable();
    void createAndSetModel();
    void buttonMode(bool mode);
    bool openDB();
    void closeDB();

    bool errors;
    QModelIndex lastSelectedIndex;

    QString m_pathDB;
    QSqlDatabase m_database;
    QSqlQuery m_query;
    QSqlTableModel * m_model;

    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
