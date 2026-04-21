#ifndef PROCESSINGMANAGER_H
#define PROCESSINGMANAGER_H

#include "FileModifier.h"
#include "FilePreparer.h"

struct ProcessingSettings {
    QString inputPath;
    QString outputPath;
    QString mask;
    bool removeInputFile;
    bool overwriteOutputFile;
    QByteArray key;
};


class ProcessingManager : public QObject
{
    Q_OBJECT

public:
    explicit ProcessingManager (QObject *parent = nullptr);

    bool SetParameters (ProcessingSettings settings);
    void startModifying();

signals:
    void sendErrMsgToMainWindow(const QString &errorMsg, const QString &context);
    void sendProgressUpdated(int percent);
    void sendFilesCoutStatus(int currentFile, int totalFileCount);

private:
    FileModifier fileModifier_;
    FilePreparer filePreparer_;
    ProcessingSettings parameters_;
};

#endif // PROCESSINGMANAGER_H
