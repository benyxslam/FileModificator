#include "FilePreparer.h"
#include <QDir>
#include <QFileInfo>
#include <QFile>

FilePreparer::FilePreparer(QObject *parent)
    : QObject(parent)
{}

QStringList FilePreparer::findInputFiles(const QString &inputDir, const QString &mask)
{
    QDir dir(inputDir);
    QString currentMask = mask.trimmed();
    if (currentMask.isEmpty()) {
        currentMask = QString("*.*");
    }
    dir.setNameFilters({currentMask});
    dir.setFilter(QDir::Files | QDir::NoSymLinks);

    QStringList fileList;
    for (const QFileInfo &fileInfo : dir.entryInfoList()) {
        fileList << fileInfo.absoluteFilePath();
    }
    return fileList;
}

QString FilePreparer::getOutputFilePath(const QString &inputPath,
                                        const QString &outputDir, bool overwrite)
{
    QFileInfo inputInfo(inputPath);
    QString outputFileName = inputInfo.fileName();
    QString outputPath = QDir(outputDir).filePath(outputFileName);

    if (!overwrite && QFile::exists(outputPath)) {
        int counter = 1;
        QString baseName = inputInfo.completeBaseName();
        QString extension = inputInfo.suffix();

        do {
            outputPath = QString("%1/%2_%3.%4")
            .arg(outputDir, baseName, QString::number(counter), extension);
            counter++;
        } while (QFile::exists(outputPath));
    }
    return outputPath;
}
