#ifndef STORAGE_H
#define STORAGE_H

template <class T>
class Storage {

    T data[100];
    int count;

public:

    Storage() {
        count = 0;
    }

    void add(const T& obj) {

        if (count < 100)
            data[count++] = obj;
    }

    void removeById(int id) {

        for (int i = 0; i < count; i++) {

            if (data[i].getId() == id) {

                for (int j = i; j < count - 1; j++)
                    data[j] = data[j + 1];

                count--;
                return;
            }
        }
    }

    T* findById(int id) {

        for (int i = 0; i < count; i++) {

            if (data[i].getId() == id)
                return &data[i];
        }

        return 0;
    }

    T* getAll() {
        return data;
    }

    int size() {
        return count;
    }

    void clear() {
        count = 0;
    }
};

#endif