// Project identifier: 43DE0E0C4C76BFAA6D8C2F5AEAE0518A9C251F4E

#ifndef SORTEDPQ_H
#define SORTEDPQ_H

#include "Eecs281PQ.hpp"
#include <algorithm>
#include <vector>

template<typename TYPE, typename COMP_FUNCTOR = std::less<TYPE>>
class SortedPQ : public Eecs281PQ<TYPE, COMP_FUNCTOR> {
    using BaseClass = Eecs281PQ<TYPE, COMP_FUNCTOR>;

public:
    explicit SortedPQ(COMP_FUNCTOR comp = COMP_FUNCTOR()) :
        BaseClass{ comp } {
    }

    template<typename InputIterator>
    SortedPQ(InputIterator start, InputIterator end, COMP_FUNCTOR comp = COMP_FUNCTOR()) :
    
        BaseClass{ comp }, data{ start, end } {
        updatePriorities();
    }

    virtual void push(const TYPE &val) override {

        auto it = std::lower_bound(data.begin(), data.end(), val, this->compare);
        data.insert(it, val);
    }

    virtual void pop() override {
        if (!data.empty()) {
            data.pop_back();
        }
    }

    virtual const TYPE &top() const override { return data.back();}

    virtual std::size_t size() const override { return data.size();}

    virtual bool empty() const override { return data.empty();}

    virtual void updatePriorities() override {

        std::sort(data.begin(), data.end(), this->compare);
    }

private:
    std::vector<TYPE> data;
};

#endif