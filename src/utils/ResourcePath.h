#ifndef RESOURCEPATH_H
#define RESOURCEPATH_H

#include <QString>

class ResourcePath {
public:
    // 获取资源文件的绝对路径
    static QString getResourcePath(const QString& relativePath);
    
    // 获取可写入文件的路径
    static QString getWritablePath(const QString& filename);
};

#endif // RESOURCEPATH_H

