#include "FileModifier.h"
#include <QFileInfo>

FileModifier::FileModifier(QObject *parent)
    : QObject(parent)
{}

void FileModifier::xorModify8Byte(const QString &inputPath,
                    const QString &outputPath,
                    const QByteArray &key)
{
    if (key.size() != 8) {
        emit errorOccurred("Ключ должен быть ровно 8 байт", inputPath);
        return;
    }

    if (!validateFiles(inputPath, outputPath)) {
        return;
    }

    QFile inputFile(inputPath);
    QFile outputFile(outputPath);

    if (!openFiles(inputFile, outputFile, inputPath, outputPath)) {
        return;
    }

    // Получение общего размера файла для расчёта прогресса
    qint64 fileSize = inputFile.size();
    qint64 bytesProcessed = 0;

    const int blockSize = 65536;
    QByteArray buffer;

    while (!inputFile.atEnd()) {
        buffer = inputFile.read(blockSize);
        if (buffer.isEmpty()) {
            break;
        }

        applyXorModification(buffer, key);

        qint64 bytesWritten = outputFile.write(buffer);
        if (bytesWritten != buffer.size()) {
            emit errorOccurred("Ошибка записи в выходной файл", outputPath);
            closeFiles(inputFile, outputFile);
            return;
        }

        bytesProcessed += buffer.size();
        int progress = static_cast<int>((bytesProcessed * 100) / fileSize);
        emit progressUpdated(progress);
    }

    inputFile.close();
    outputFile.close();
}

bool FileModifier::validateFiles(const QString &inputPath,
                             const QString &outputPath)
{
    QFileInfo inputInfo(inputPath);

    if (!inputInfo.exists()) {
        emit errorOccurred("Входной файл не существует", inputPath);
        return false;
    }

    if (!inputInfo.isReadable()) {
        emit errorOccurred("Нет прав на чтение входного файла", inputPath);
        return false;
    }

    QFileInfo outputInfo(outputPath);

    if (outputInfo.exists() && !outputInfo.isWritable()) {
        emit errorOccurred("Нет прав на запись в выходной файл", outputPath);
        return false;
    }

    return true;
}

bool FileModifier::openFiles(QFile &inputFile, QFile &outputFile,
                       const QString &inputPath, const QString &outputPath)
{
    if (!inputFile.open(QIODevice::ReadOnly)) {
        emit errorOccurred("Ошибка открытия входного файла для чтения: " + inputFile.errorString(), inputPath);
        return false;
    }

    if (!outputFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        inputFile.close();
        emit errorOccurred("Ошибка открытия выходного файла для записи: " + outputFile.errorString(), outputPath);
        return false;
    }

    return true;
}

void FileModifier::closeFiles(QFile &inputFile, QFile &outputFile)
{
    inputFile.close();
    outputFile.close();
}

void FileModifier::applyXorModification(QByteArray &data, const QByteArray &key)
{
    for (int i = 0; i < data.size(); ++i) {
        data[i] = data[i] ^ key[i % 8];
    }
}
