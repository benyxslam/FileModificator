#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFileDialog>
#include <QSpinBox>
#include <QTimer>

#include "ProcessingManager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_pbInputDir_clicked();
    void on_pbOutputDir_clicked();
    void on_leHexInput_textChanged(const QString &arg1);
    void onSpinBoxChanged(int value);
    void showErrorMessage(const QString &errorMsg, const QString &context);
    void updateTextInProgressBar(int dividen, int divisor);
    void updateProgressBarValue(int percent);
    void on_pbStart_clicked();
    void onTimerTimeout();
    void on_pbStop_clicked();

private:
    ProcessingSettings getParameters();
    void setVisibleProgressBar(bool value);
    void setVisibleStopBtn(bool value);
    void setEnablePropertiesWidgets(bool value);
    void startProcess();
    void startCountDown();

private:
    Ui::MainWindow *ui;
    QSpinBox* spinBoxes[8];
    ProcessingManager processingManager_;
    QTimer timer_;
    int remainingTime_;
    bool onTimer_ = false;
};
#endif // MAINWINDOW_H
