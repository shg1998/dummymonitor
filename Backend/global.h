#ifndef GLOBAL_H
#define GLOBAL_H

#define FORMAT_DEBUG(msg)     (QString("%1 ---> File: %2  Function: %3  Line: %4").arg(msg, __FILE__, Q_FUNC_INFO, QString::number(__LINE__))).toLatin1()
#define DEBUG_MSG(msg, ...)   qDebug(FORMAT_DEBUG(msg), __VA_ARGS__)
#define ERROR_MSG(msg, ...)   qDebug(FORMAT_DEBUG(msg), __VA_ARGS__)
#define CU_INFO_MSG           //DEBUG_MSG
#define CU_DEBUG_MSG          DEBUG_MSG
#define CU_ERROR_MSG          DEBUG_MSG

enum APP_START
{
    APP_NATIVE,
    APP_SERVICE,
    APP_START_SIZE
};


#endif // GLOBAL_H
