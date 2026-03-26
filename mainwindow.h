#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QComboBox>
#include "converter.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onValueChanged();
    void onUnitChanged();
    void onTabChanged(int index);

private:
    Ui::MainWindow *ui;
    Converter::Category currentCategory();
    void updateFromSource(QLineEdit* sourceEdit,
                          QComboBox* sourceUnit,
                          QLineEdit* targetEdit,
                          QComboBox* targetUnit,
                          Converter::Category category);
    void setNumber(QLineEdit* edit, double value);
};

#endif
