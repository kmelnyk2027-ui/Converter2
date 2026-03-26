#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDoubleValidator>
#include <QSignalBlocker>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->inputLength->setValidator(new QDoubleValidator(this));
    ui->inputMass->setValidator(new QDoubleValidator(this));
    ui->inputTemp->setValidator(new QDoubleValidator(this));

    connect(ui->inputLength, &QLineEdit::textEdited, this, &MainWindow::onValueChanged);
    connect(ui->inputMass, &QLineEdit::textEdited, this, &MainWindow::onValueChanged);
    connect(ui->inputTemp, &QLineEdit::textEdited, this, &MainWindow::onValueChanged);

    connect(ui->unitFromLength, &QComboBox::currentTextChanged, this, &MainWindow::onUnitChanged);
    connect(ui->unitToLength, &QComboBox::currentTextChanged, this, &MainWindow::onUnitChanged);
    connect(ui->unitFromMass, &QComboBox::currentTextChanged, this, &MainWindow::onUnitChanged);
    connect(ui->unitToMass, &QComboBox::currentTextChanged, this, &MainWindow::onUnitChanged);
    connect(ui->unitFromTemp, &QComboBox::currentTextChanged, this, &MainWindow::onUnitChanged);
    connect(ui->unitToTemp, &QComboBox::currentTextChanged, this, &MainWindow::onUnitChanged);

    connect(ui->tabs, &QTabWidget::currentChanged, this, &MainWindow::onTabChanged);
}

MainWindow::~MainWindow()
{
    delete ui;
}

Converter::Category MainWindow::currentCategory()
{
    int index = ui->tabs->currentIndex();
    if (index == 0) return Converter::Category::Length;
    if (index == 1) return Converter::Category::Mass;
    return Converter::Category::Temperature;
}

void MainWindow::setNumber(QLineEdit* edit, double value)
{
    QSignalBlocker blocker(edit);
    edit->setText(QString::number(value, 'g', 10));
}

void MainWindow::updateFromSource(QLineEdit* sourceEdit,
                                  QComboBox* sourceUnit,
                                  QLineEdit* targetEdit,
                                  QComboBox* targetUnit,
                                  Converter::Category category)
{
    bool ok;
    double value = sourceEdit->text().toDouble(&ok);
    if (!ok) {
        QSignalBlocker blocker(targetEdit);
        targetEdit->clear();
        return;
    }

    QString from = sourceUnit->currentText();
    QString to = targetUnit->currentText();
    double result = Converter::convert(value, category, from, to);
    setNumber(targetEdit, result);
}

void MainWindow::onValueChanged()
{
    QLineEdit* source = qobject_cast<QLineEdit*>(sender());
    if (!source) return;

    Converter::Category cat = currentCategory();

    if (source == ui->inputLength || source == ui->inputMass || source == ui->inputTemp) {
        if (cat == Converter::Category::Length) {
            updateFromSource(ui->inputLength, ui->unitFromLength,
                             ui->outputLength, ui->unitToLength, cat);
        } else if (cat == Converter::Category::Mass) {
            updateFromSource(ui->inputMass, ui->unitFromMass,
                             ui->outputMass, ui->unitToMass, cat);
        } else {
            updateFromSource(ui->inputTemp, ui->unitFromTemp,
                             ui->outputTemp, ui->unitToTemp, cat);
        }
    }
}

void MainWindow::onUnitChanged()
{
    Converter::Category cat = currentCategory();
    if (cat == Converter::Category::Length) {
        updateFromSource(ui->inputLength, ui->unitFromLength,
                         ui->outputLength, ui->unitToLength, cat);
    } else if (cat == Converter::Category::Mass) {
        updateFromSource(ui->inputMass, ui->unitFromMass,
                         ui->outputMass, ui->unitToMass, cat);
    } else {
        updateFromSource(ui->inputTemp, ui->unitFromTemp,
                         ui->outputTemp, ui->unitToTemp, cat);
    }
}

void MainWindow::onTabChanged(int index)
{
    Q_UNUSED(index);
    onUnitChanged();
}
