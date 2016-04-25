#ifndef UPDATEMEMORYUSAGETHREAD_H
#define UPDATEMEMORYUSAGETHREAD_H

#include <QThread>

class UpdateMemoryUsageThread : public QThread
{
    Q_OBJECT
    public:
        void GetPiperMemoryInfo();
        void run();
    Q_SIGNALS:
        void memoryUsageUpdated(QVariant memoryUpdated);
    public slots:
};

#endif // UPDATEMEMORYUSAGETHREAD_H