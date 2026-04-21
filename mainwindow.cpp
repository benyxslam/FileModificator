#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QtConcurrent/QtConcurrent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , processingManager_(this)
    , timer_(QTimer(this))
{
    QApplication::setStyle("Fusion");
    ui->setupUi(this);
    setVisibleProgressBar(false);
    setVisibleStopBtn(false);
    ui->lblTimer->setVisible(false);

    spinBoxes[0] = ui->spinBoxByte_1;
    spinBoxes[1] = ui->spinBoxByte_2;
    spinBoxes[2] = ui->spinBoxByte_3;
    spinBoxes[3] = ui->spinBoxByte_4;
    spinBoxes[4] = ui->spinBoxByte_5;
    spinBoxes[5] = ui->spinBoxByte_6;
    spinBoxes[6] = ui->spinBoxByte_7;
    spinBoxes[7] = ui->spinBoxByte_8;
    for (int i = 0; i < 8; ++i) {
        connect(spinBoxes[i], QOverload<int>::of(&QSpinBox::valueChanged),
                this, &MainWindow::onSpinBoxChanged);
    }
    connect(ui->leHexInput, &QLineEdit::textChanged,
            this, &MainWindow::on_leHexInput_textChanged);
    connect(&processingManager_, &ProcessingManager::sendErrMsgToMainWindow,
            this, &MainWindow::showErrorMessage);
    connect(&processingManager_, &ProcessingManager::sendFilesCoutStatus,
            this, &MainWindow::updateTextInProgressBar);
    connect(&processingManager_, &ProcessingManager::sendProgressUpdated,
            this, &MainWindow::updateProgressBarValue);
    connect(&timer_, &QTimer::timeout,
            this, &MainWindow::onTimerTimeout);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pbInputDir_clicked()
{
    QString selectedPath = QFileDialog::getExistingDirectory(this, tr("Выберите папку с входными файлами"),
                                                             ui->leInputDir->text(), QFileDialog::ShowDirsOnly);
    ui->leInputDir->setText(selectedPath);
}

void MainWindow::on_pbOutputDir_clicked()
{
    QString selectedPath = QFileDialog::getExistingDirectory(this, tr("Выберите папку для сохранения модифицированных файлов"),
                                                             ui->leOutputDir->text(), QFileDialog::ShowDirsOnly);
    ui->leOutputDir->setText(selectedPath);
}

void MainWindow::onSpinBoxChanged(int value)
{
    QStringList hexBytes;
    for (int i = 0; i < 8; ++i) {
        hexBytes << QString("%1").arg(spinBoxes[i]->value(), 2, 16, QChar('0')).toUpper();
    }
    ui->leHexInput->blockSignals(true);
    ui->leHexInput->setText(hexBytes.join("."));
    ui->leHexInput->blockSignals(false);
}

void MainWindow::showErrorMessage(const QString &errorMsg, const QString &context)
{
    QString fullMessage = errorMsg;
    if (!context.isEmpty()) {
        fullMessage += QString("\n\nКонтекст: %1").arg(context);
    }

    QMessageBox::warning(this, "Предупреждение", QString("%1\n\n%2").arg(errorMsg).arg(context));
}

void MainWindow::updateTextInProgressBar(int dividen, int divisor) {
    ui->lblStatusBar->setText(QString("Обработка файлов: %1/%2").arg(dividen).arg(divisor));
}

void MainWindow::updateProgressBarValue(int percent){
    ui->progressBar->setValue(percent);
}

void MainWindow::on_leHexInput_textChanged(const QString &arg1)
{
    int cursorPos = ui->leHexInput->cursorPosition();
    ui->leHexInput->setText(arg1.toUpper());
    ui->leHexInput->setCursorPosition(cursorPos);
    QStringList parts = arg1.split('.', Qt::SkipEmptyParts);

    QVector<int> values;
    for (const QString &part : parts) {
        bool convOk;
        values << part.toInt(&convOk, 16);
        if (!convOk) {
            qErrnoWarning("Something went wrong with hex convertation");
            return;
        }
    }
    for (int i = 0; i < 8; ++i) {
        spinBoxes[i]->blockSignals(true);
        spinBoxes[i]->setValue(values[i]);
        spinBoxes[i]->blockSignals(false);
    }
}

void MainWindow::on_pbStart_clicked()
{
    if (!processingManager_.SetParameters(std::move(getParameters()))) {
        return;
    }
    if (ui->rbRepeatNo->isChecked()) {
        startProcess();
    }
    else {
        setEnablePropertiesWidgets(false);
        startCountDown();
    }
}

ProcessingSettings MainWindow::getParameters() {
    QByteArray key;
    key.resize(8);
    for (int i = 0; i < 8; ++i) {
        key[i] = static_cast<quint8>(spinBoxes[i]->value());
    }
    return ProcessingSettings{ui->leInputDir->text(),
                              ui->leOutputDir->text(),
                              ui->leInputMasks->text(),
                              ui->rbDeleteYes->isChecked(),
                              ui->rbOverwriteFile->isChecked(),
                              key
    };
}

void MainWindow::setVisibleProgressBar(bool value)
{
    ui->lblStatusBar->setVisible(value);
    ui->progressBar->setVisible(value);
}

void MainWindow::setVisibleStopBtn(bool value)
{
    ui->pbStop->setVisible(value);
    ui->pbStart->setVisible(!value);
}

void MainWindow::setEnablePropertiesWidgets(bool value)
{
    ui->leInputDir->setEnabled(value);
    ui->leOutputDir->setEnabled(value);
    ui->leInputMasks->setEnabled(value);
    ui->leHexInput->setEnabled(value);
    ui->pbInputDir->setEnabled(value);
    ui->pbOutputDir->setEnabled(value);
    ui->groupBoxModifyOutput->setEnabled(value);
    ui->groupBoxSpinBoxes->setEnabled(value);
    ui->groupBoxDelete->setEnabled(value);
    ui->groupBoxTimer->setEnabled(value);
}

void MainWindow::startProcess()
{
    ui->pbStart->setEnabled(false);
    setVisibleProgressBar(true);

    QtConcurrent::run([this]() {
        processingManager_.startModifying();

        QMetaObject::invokeMethod(this, [this]() {
            ui->pbStart->setEnabled(true);
            setVisibleProgressBar(false);
            if (onTimer_) {
                startCountDown();
            }
        }, Qt::QueuedConnection);
    });
}

void MainWindow::startCountDown()
{
    onTimer_ = true;
    remainingTime_ = ui->spinBoxTimer->value();
    ui->lblTimer->setVisible(true);
    setVisibleStopBtn(true);
    timer_.start(1000);
    onTimerTimeout();
}

void MainWindow::onTimerTimeout()
{
    if (remainingTime_ > 0) {
        ui->lblTimer->setText(QString("%1c").arg(remainingTime_));
        --remainingTime_;
    }
    else {
        timer_.stop();
        ui->lblTimer->setVisible(false);
        startProcess();
    }
}

void MainWindow::on_pbStop_clicked()
{
    onTimer_ = false;
    timer_.stop();
    setVisibleStopBtn(false);
    ui->lblTimer->setVisible(false);
    setEnablePropertiesWidgets(true);
}

