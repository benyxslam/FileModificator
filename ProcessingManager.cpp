#include "ProcessingManager.h"
#include <QDir>
#include <QFile>


ProcessingManager::ProcessingManager(QObject *parent)
    : QObject(parent),
    fileModifier_(this),
    filePreparer_(this)
{
    connect(&fileModifier_, &FileModifier::errorOccurred,
            this, &ProcessingManager::sendErrMsgToMainWindow);
    connect(&fileModifier_, &FileModifier::progressUpdated,
            this, &ProcessingManager::sendProgressUpdated);
}

bool ProcessingManager::SetParameters(ProcessingSettings settings) {
    if (settings.inputPath.isEmpty()) {
        emit sendErrMsgToMainWindow("Не указан путь к входной директории", "");
        return false;
    }
    if (settings.outputPath.isEmpty()) {
        emit sendErrMsgToMainWindow("Не указан путь к выходной директории", "");
        return false;
    }

    QDir inputDir(settings.inputPath);
    if (!inputDir.exists()) {
        emit sendErrMsgToMainWindow("Входная директория не существует", settings.inputPath);
        return false;
    }

    QDir outputDir(settings.outputPath);
    if (!outputDir.exists()) {
        emit sendErrMsgToMainWindow("Выходная директория не существует", settings.outputPath);
        return false;
    }

    QString canonicalInput = inputDir.canonicalPath();
    QString canonicalOutput = outputDir.canonicalPath();

    if (settings.overwriteOutputFile && canonicalInput == canonicalOutput) {
        emit sendErrMsgToMainWindow(
            "Входная и выходная директории не должны совпадать при перезаписи",
            QString("Вход: %1\nВыход: %2").arg(canonicalInput, canonicalOutput)
            );
        return false;
    }

    parameters_ = std::move(settings);
    return true;
}

void ProcessingManager::startModifying() {
    auto inputFiles = filePreparer_.findInputFiles(parameters_.inputPath, parameters_.mask);
    for (int i = 0; i < inputFiles.size(); ++i) {
        QString outputFile = std::move(filePreparer_.getOutputFilePath(inputFiles[i],
                                                                       parameters_.outputPath,
                                                                       parameters_.overwriteOutputFile)
                                       );

        emit sendFilesCoutStatus(i+1, inputFiles.size());
        fileModifier_.xorModify8Byte(inputFiles[i], outputFile, parameters_.key);

        if (parameters_.removeInputFile) {
            if (!QFile::remove(inputFiles[i])) {
                emit sendErrMsgToMainWindow("Не удалось удалить файл", inputFiles[i]);
            }
        }
    }

}
