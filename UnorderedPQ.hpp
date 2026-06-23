// Project identifier: 43DE0E0C4C76BFAA6D8C2F5AEAE0518A9C251F4E

#ifndef UNORDEREDPQ_H
#define UNORDEREDPQ_H

#include "Eecs281PQ.hpp"

// A specialized version of the priority queue ADT that is implemented with
// an underlying unordered array-based container that is linearly searched
// for the most extreme element every time it is needed.

template<typename TYPE, typename COMP_FUNCTOR = std::less<TYPE>>
class UnorderedPQ : public Eecs281PQ<TYPE, COMP_FUNCTOR> {
    // This is a way to refer to the base class object.
    using BaseClass = Eecs281PQ<TYPE, COMP_FUNCTOR>;

public:
    // Description: Construct an empty PQ with optional comparison functor.
    // Runtime: O(1)
    explicit UnorderedPQ(COMP_FUNCTOR comp = COMP_FUNCTOR())
        : BaseClass { comp } {}

    // Description: Construct a PQ out of an iterator range with optional
    //              comparison functor.
    // Runtime: O(n) where n is number of elements in range.
    template<typename InputIterator>
    UnorderedPQ(InputIterator start, InputIterator end, COMP_FUNCTOR comp = COMP_FUNCTOR())
        : BaseClass { comp }, data { start, end } {}

    // Description: Destructor doesn't need any code, the data vector will
    //              be destroyed automatically.
    virtual ~UnorderedPQ() = default;

    // Description: Copy constructors don't need any code, the data vector
    //              will be copied automatically.
    UnorderedPQ(const UnorderedPQ &) = default;
    UnorderedPQ(UnorderedPQ &&) noexcept = default;

    // Description: Copy assignment operators don't need any code, the data
    //              vector will be copied automatically.
    UnorderedPQ &operator=(const UnorderedPQ &) = default;
    UnorderedPQ &operator=(UnorderedPQ &&) noexcept = default;

    // Description: Does nothing for this implementation, as items can never
    //              be 'out of order'.
    // Runtime: O(1)
    virtual void updatePriorities() override {}

    // Description: Add a new element to the PQ.
    // Runtime: Amortized O(1)
    virtual void push(const TYPE &val) override { data.push_back(val);}

    // Description: Remove the most extreme element from the PQ.
    // Runtime: O(n)
    virtual void pop() override {

        if (data.empty()) return;
        
        std::size_t extremeIndex = findExtreme();
        data[extremeIndex] = data.back();
        data.pop_back();
    }

    // Description: Return the most extreme element of the vector.
    // Runtime: O(n)
    virtual const TYPE &top() const override { return data[findExtreme()];}

    // Description: Get the number of elements in the PQ.
    // Runtime: O(1)
    virtual std::size_t size() const override { return data.size(); }

    // Description: Return true if the PQ is empty.
    // Runtime: O(1)
    virtual bool empty() const override { return data.empty();}

private:
    // Note: This vector *must* be used for your PQ implementation.
    std::vector<TYPE> data;

    // Description: Find the 'most extreme' element of the data vector
    // Runtime: O(n)
    std::size_t findExtreme() const {
        std::size_t index = 0;
        for (std::size_t i = 1; i < data.size(); ++i) {

            if (this->compare(data[index], data[i])) {
                index = i;
            }
        }
        return index;
    }
};

#endif