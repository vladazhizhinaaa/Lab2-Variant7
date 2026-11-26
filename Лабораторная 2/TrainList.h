#ifndef TRAINLIST_H
#define TRAINLIST_H

#include "Train.h"

class TrainList {
private:
    TRAIN* trains_;
    int size_;
    int capacity_;

    void resize();

public:
    TrainList();
    TrainList(int capacity);
    TrainList(const TrainList& other);
    ~TrainList();

    int getSize() const;
    int getCapacity() const;

    const TRAIN& getTrain(int index) const;
    void setTrain(int index, const TRAIN& train);

    void add(int position);
    void remove(int index);
    void edit(int index);
    void print() const;
    void sort();
    void search(const std::string& time) const;

    TrainList& operator=(const TrainList& other);
    const TRAIN& operator[](int index) const;
};

#endif
