#ifndef FILEPREPARER_H
#define FILEPREPARER_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QFileInfo>

class FilePreparer : public QObject
{
    Q_OBJECT

public:
    explicit FilePreparer(QObject *parent = nullptr);
    QStringList findInputFiles(const QString &inputDir, const QString &mask);
    QString getOutputFilePath(const QString &inputPath,
                              const QString &outputDir, bool overwrite);
};

#endif // FILEPREPARER_H
