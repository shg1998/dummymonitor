#ifndef TSAFEBUFFER_H
#define TSAFEBUFFER_H
#include "qmutex.h"
template <typename T>
class ThreadSafeBuffer {
    T buffer;
    QMutex mutex;

public:
    void append(const T& data) {
       // QMutexLocker locker(&mutex);
        buffer.append(data);
    }

    void remove(int index, int count) {
      //  QMutexLocker locker(&mutex);
        buffer.remove(index, count);
    }
    void removeFirst() {
      //  QMutexLocker locker(&mutex);
        buffer.removeFirst();
    }
    void clear() {
      //  QMutexLocker locker(&mutex);
        buffer.clear ();
    }

    int size()  {
      //  QMutexLocker locker(&mutex);
        return buffer.size();
    }

    T getBufferSnapshot()  {
      //  QMutexLocker locker(&mutex);
        return buffer;
    }
};

#endif // TSAFEBUFFER_H
