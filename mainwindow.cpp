#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QSqlError>
#include <QSqlRecord>
#include <QFile>
#include <QDebug>
#include <QMessageBox>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    init();
}


MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::init()
{
    errors = false;
    lastSelectedIndex = QModelIndex();
    buttonMode(false);

    createStructure();
    connectSignals();
}


void MainWindow::createStructure()
{
    m_database = QSqlDatabase::addDatabase("QSQLITE");
    m_pathDB = QCoreApplication::applicationDirPath() + "/DB.db";
    m_database.setDatabaseName(m_pathDB);
    m_query = QSqlQuery(m_database);

    createTable();
    createAndSetModel();
}


void MainWindow::createTable()
{
    if(openDB())
    {
        QString createQuery = "CREATE TABLE IF NOT EXISTS Producto(id INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT, "
                                                                    "nombre TEXT NOT NULL, "
                                                                    "precio INTEGER NOT NULL, "
                                                                    "existencias INTEGER NOT NULL)";

        if(!m_query.exec(createQuery) || !m_database.commit())
        {
            Q_EMIT queryError();
            Q_EMIT databaseError();
        }
    closeDB();
    }
}


void MainWindow::createAndSetModel()
{
    if(openDB() && !m_database.tables().isEmpty())
    {
        m_model = new QSqlTableModel(this, m_database);
        m_model->setTable(m_database.tables().at(0));
        m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
        m_model->select();

        ui->tableView->setModel(m_model);
        ui->tableView->hideColumn(0);

        closeDB();
    }
    else
    {
        Q_EMIT databaseError();
    }
}


void MainWindow::connectSignals()
{
    QObject::connect(this, &MainWindow::successfulConnectionDB, this, &MainWindow::successfulConnectionDBSlot);

    QObject::connect(this, &MainWindow::connectionFinishedDB, this, &MainWindow::connectionFinishedDBSlot);

    QObject::connect(this, &MainWindow::databaseError, this, &MainWindow::databaseErrorSlot);

    QObject::connect(this, &MainWindow::queryError, this, &MainWindow::queryErrorSlot);

    QObject::connect(this, &MainWindow::modelSuccesfulChange, this, &MainWindow::modelSuccesfulChangeSlot);

    QObject::connect(this, &MainWindow::modelChangeError, this, &MainWindow::modelChangeErrorSlot);

    QObject::connect(m_model, &QSqlTableModel::dataChanged, this, &MainWindow::dataChangedSlot);
}


void MainWindow::on_exitButton_clicked()
{
    close();
}


void MainWindow::on_submitButton_clicked()
{
    if(m_model->isDirty())
    {
        if(openDB() && m_model->submitAll() && m_database.commit())
            Q_EMIT modelSuccesfulChange();
        else
            Q_EMIT modelChangeError();
        closeDB();
    }
}


void MainWindow::on_cancelButton_clicked()
{
    m_model->revertAll();
}


void MainWindow::on_createButton_clicked()
{
    if(!errors)
    {
        errors = true;
        m_model->insertRow(m_model->rowCount());
    }
    else
    {
        QMessageBox message;
        message.setText("Debe ingresar los valores de la fila anterior.");
        message.exec();
    }
}


void MainWindow::on_deleteButton_clicked()
{
    if(openDB() && m_model->removeRow(lastSelectedIndex.row(), m_model->index(lastSelectedIndex.row(),lastSelectedIndex.column(),lastSelectedIndex))
            && m_database.commit())
        Q_EMIT modelSuccesfulChange();
    else
    {
        Q_EMIT modelChangeError();
        Q_EMIT databaseError();
    }
    closeDB();
}


void MainWindow::on_tableView_clicked(const QModelIndex &index)
{
    lastSelectedIndex = index;
}


bool MainWindow::openDB()
{
    if(m_database.open())
    {
        Q_EMIT successfulConnectionDB();
        m_database.transaction();
        return true;
    }
    else
    {
        Q_EMIT databaseError();
        return false;
    }
}


void MainWindow::closeDB()
{
    m_database.close();
    Q_EMIT connectionFinishedDB();
}


void MainWindow::buttonMode(bool mode)
{
    ui->submitButton->setEnabled(mode);
    ui->submitButton->setHidden(!mode);

    ui->cancelButton->setEnabled(mode);
    ui->cancelButton->setHidden(!mode);
}


void MainWindow::successfulConnectionDBSlot()
{
    qInfo() << "Conexión existosa a la base de datos.";
}


void MainWindow::connectionFinishedDBSlot()
{
    qInfo() << "Conexión terminada con la base de datos.";
}


void MainWindow::databaseErrorSlot()
{
    qDebug() << m_database.lastError().text();
}


void MainWindow::queryErrorSlot()
{
    qDebug() << m_query.lastError().text();
    qDebug() << m_query.lastQuery();
}


void MainWindow::modelSuccesfulChangeSlot()
{
    qDebug() << "Los cambios se guardaron correctamente.";
}


void MainWindow::modelChangeErrorSlot()
{
    qDebug() << m_model->lastError();
}


void MainWindow::dataChangedSlot()
{
    buttonMode(true);
    errors = false;
}

