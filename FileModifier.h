#ifndef FILEMODIFIER_H
#define FILEMODIFIER_H

#include <QObject>
#include <QByteArray>
#include <QString>
#include <QFile>

class FileModifier : public QObject
{
    Q_OBJECT

public:
    explicit FileModifier(QObject *parent = nullptr);

    void xorModify8Byte(const QString &inputPath,
                        const QString &outputPath,
                        const QByteArray &key);

signals:
    void errorOccurred(const QString &errorMsg, const QString &context);
    void progressUpdated(int percent); // Сигнал прогресса обработки файла

private:
    bool validateFiles(const QString &inputPath, const QString &outputPath);
    bool openFiles(QFile &inputFile, QFile &outputFile,
                   const QString &inputPath, const QString &outputPath);
    void closeFiles(QFile &inputFile, QFile &outputFile);
    void applyXorModification(QByteArray &data, const QByteArray &key);
};

#endif // FILEMODIFIER_H
