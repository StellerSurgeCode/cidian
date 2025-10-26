#include "ResourcePath.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QDebug>

QString ResourcePath::getResourcePath(const QString& relativePath) {
    // exe所在目录
    QString exeDir = QCoreApplication::applicationDirPath();
    QString exePath = exeDir + "/" + relativePath;
    
    if (QFile::exists(exePath)) {
        qDebug() << "[EXE目录]" << relativePath << "->" << exePath;
        return exePath;
    }
    
    // 开发环境：项目根目录
    QString projectRoot = QDir(exeDir).filePath("../..");
    QString projectPath = QDir(projectRoot).filePath(relativePath);
    
    qDebug() << "[开发模式]" << relativePath << "->" << projectPath;
    return projectPath;
}

QString ResourcePath::getWritablePath(const QString& filename) {
    QString baseDir = QCoreApplication::applicationDirPath();
    QString fullPath = baseDir + "/" + filename;
    
    qDebug() << "[可写路径]" << filename << "->" << fullPath;
    return fullPath;
}

