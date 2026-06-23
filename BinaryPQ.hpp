// Project identifier: 43DE0E0C4C76BFAA6D8C2F5AEAE0518A9C251F4E

#ifndef BINARYPQ_H
#define BINARYPQ_H

#include <algorithm>
#include "Eecs281PQ.hpp"

template<typename TYPE, typename COMP_FUNCTOR = std::less<TYPE>>
class BinaryPQ : public Eecs281PQ<TYPE, COMP_FUNCTOR> {
    using BaseClass = Eecs281PQ<TYPE, COMP_FUNCTOR>;

public:
    explicit BinaryPQ(COMP_FUNCTOR comp = COMP_FUNCTOR()) :
        BaseClass{ comp } {
    }

    template<typename InputIterator>
    BinaryPQ(InputIterator start, InputIterator end, COMP_FUNCTOR comp = COMP_FUNCTOR()) :
        BaseClass{ comp }, data{ start, end } {
        updatePriorities();
    }

    virtual void push(const TYPE &val) override {
        data.push_back(val);
        fixUp(data.size() - 1);
    }

    virtual void pop() override {
        if (data.empty()) return;
        
        std::swap(data[0], data.back());
        data.pop_back();
        if (!data.empty()) {
            fixDown(0);
        }
    }

    virtual const TYPE &top() const override {
        return data.front();
    }

    virtual std::size_t size() const override {
        return data.size();
    }

    virtual bool empty() const override {
        return data.empty();
    }

    virtual void updatePriorities() override {
        // Build heap from bottom up
        if (data.size() <= 1) return;
        
        // Start from last non-leaf node and heapify down
        for (std::size_t i = (data.size() / 2); i > 0; --i) {
            fixDown(i - 1);
        }
    }

private:
    std::vector<TYPE> data;

    void fixUp(std::size_t k) {
        while (k > 0) {
            std::size_t parent = (k - 1) / 2;
            if (this->compare(data[parent], data[k])) {
                std::swap(data[parent], data[k]);
                k = parent;
            } else {
                break;
            }
        }
    }

    void fixDown(std::size_t k) {
        std::size_t heapSize = data.size();
        while (2 * k + 1 < heapSize) {
            std::size_t leftChild = 2 * k + 1;
            std::size_t rightChild = leftChild + 1;
            std::size_t largerChild = leftChild;
            
            if (rightChild < heapSize && this->compare(data[leftChild], data[rightChild])) {
                largerChild = rightChild;
            }
            
            if (this->compare(data[k], data[largerChild])) {
                std::swap(data[k], data[largerChild]);
                k = largerChild;
            } else {
                break;
            }
        }
    }
};

#endif