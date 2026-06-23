// Project identifier: 43DE0E0C4C76BFAA6D8C2F5AEAE0518A9C251F4E

/*
 * Compile this test against your .h files to make sure they compile. We
 * suggest adding to this file or creating your own test cases to test your
 * priority queue implementations more thoroughly. If you do not call a
 * function from here, that template is not instantiated and that function is
 * NOT compiled! So for instance, if you don't add code here to call
 * updatePriorities, that function could later cause compiler errors that you
 * don't even know about.
 *
 * Our makefile will build an executable named testPQ if you type 'make
 * testPQ' or 'make alltests' (without the quotes). This will be a debug
 * executable.
 *
 * Notice that testPairing tests the range-based constructor but main and
 * testPriorityQueue do not. Make sure to test the range-based constructor
 * for other PQ types, and also test the PairingPQ-specific member functions.
 *
 * This is NOT a complete test of your priority queues. You have to add code
 * to do more testing!
 *
 * You do not have to submit this file, but it won't cause problems if you
 * do.
 */


#include <cassert>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "BinaryPQ.hpp"
#include "Eecs281PQ.hpp"
#include "PairingPQ.hpp"
#include "SortedPQ.hpp"
#include "UnorderedPQ.hpp"

enum class PQType {
    Unordered,
    Sorted,
    Binary,
    Pairing,
};

std::ostream &operator<<(std::ostream &ost, PQType pqType) {
    switch (pqType) {
    case PQType::Unordered:
        return ost << "Unordered";
    case PQType::Sorted:
        return ost << "Sorted";
    case PQType::Binary:
        return ost << "Binary";
    case PQType::Pairing:
        return ost << "Pairing";
    }
    return ost << "Unknown PQType";
}

struct IntPtrComp {
    bool operator()(const int *a, const int *b) const {
        return *a < *b;
    }
};

template <template <typename...> typename PQ>
void testPrimitiveOperations() {
    std::cout << "Testing primitive priority queue operations..." << std::endl;

    PQ<int> pq {};
    Eecs281PQ<int> &eecsPQ = pq;

    eecsPQ.push(3);
    eecsPQ.push(4);
    assert(eecsPQ.size() == 2);
    assert(eecsPQ.top() == 4);

    eecsPQ.pop();
    assert(eecsPQ.size() == 1);
    assert(eecsPQ.top() == 3);
    assert(!eecsPQ.empty());

    eecsPQ.pop();
    assert(eecsPQ.size() == 0);
    assert(eecsPQ.empty());

    // Test with more elements
    eecsPQ.push(10);
    eecsPQ.push(5);
    eecsPQ.push(15);
    eecsPQ.push(7);
    assert(eecsPQ.top() == 15);
    eecsPQ.pop();
    assert(eecsPQ.top() == 10);
    eecsPQ.pop();
    assert(eecsPQ.top() == 7);
    eecsPQ.pop();
    assert(eecsPQ.top() == 5);

    std::cout << "testPrimitiveOperations succeeded!" << std::endl;
}

template <template <typename...> typename PQ>
void testHiddenData() {
    struct HiddenData {
        int data;
    };

    struct HiddenDataComp {
        bool operator()(const HiddenData &a, const HiddenData &b) const {
            return a.data < b.data;
        }
    };

    std::cout << "Testing with hidden data..." << std::endl;

    PQ<HiddenData, HiddenDataComp> pq {};
    Eecs281PQ<HiddenData, HiddenDataComp> &eecsPQ = pq;

    eecsPQ.push(HiddenData{5});
    eecsPQ.push(HiddenData{10});
    eecsPQ.push(HiddenData{3});
    
    assert(eecsPQ.top().data == 10);
    eecsPQ.pop();
    assert(eecsPQ.top().data == 5);
    eecsPQ.pop();
    assert(eecsPQ.top().data == 3);

    std::cout << "testHiddenData succeeded!" << std::endl;
}

template <template <typename...> typename PQ>
void testUpdatePriorities() {
    std::vector<int> data {1, 5, 3, 7};

    PQ<const int *, IntPtrComp> pq {};
    Eecs281PQ<const int *, IntPtrComp> &eecsPQ = pq;

    for (auto &datum : data) {
        eecsPQ.push(&datum);
    }

    assert(*eecsPQ.top() == 7);

    data[0] = 10;
    eecsPQ.updatePriorities();
    assert(*eecsPQ.top() == 10);

    data[2] = 20;
    eecsPQ.updatePriorities();
    assert(*eecsPQ.top() == 20);

    std::cout << "testUpdatePriorities succeeded!" << std::endl;
}

void testPairing() {
    std::cout << "Testing Pairing Heap separately..." << std::endl;

    {
        const std::vector<int> vec {1, 0, 5, 3};

        PairingPQ<int> pairing1 {vec.cbegin(), vec.cend()};
        PairingPQ<int> pairing2 {pairing1};
        PairingPQ<int> pairing3 {};
        pairing3 = pairing2;

        Eecs281PQ<int> &pq1 = pairing1;
        Eecs281PQ<int> &pq2 = pairing2;
        Eecs281PQ<int> &pq3 = pairing3;

        assert(pq1.top() == 5);
        assert(pq2.top() == 5);
        assert(pq3.top() == 5);

        pq1.push(8);
        assert(pq1.top() == 8);

        pq2.pop();
        assert(pq2.top() == 3);

        // Test addNode and updateElt
        PairingPQ<int>::Node* node = pairing3.addNode(15);
        assert(pq3.top() == 15);

        pairing3.updateElt(node, 2);
        assert(pq3.top() == 5);

        std::cout << "Basic tests done." << std::endl;
    }

    std::cout << "testPairing succeeded!" << std::endl;
}

template <template <typename...> typename PQ>
void testPriorityQueue() {
    testPrimitiveOperations<PQ>();
    testHiddenData<PQ>();
    testUpdatePriorities<PQ>();
}

template <>
void testPriorityQueue<PairingPQ>() {
    testPrimitiveOperations<PairingPQ>();
    testHiddenData<PairingPQ>();
    testUpdatePriorities<PairingPQ>();
    testPairing();
}

int main() {
    const std::vector<PQType> types {
        PQType::Unordered,
        PQType::Sorted,
        PQType::Binary,
        PQType::Pairing,
    };

    std::cout << "PQ tester" << std::endl << std::endl;
    int idx = 0;
    for (const auto &type : types) {
        std::cout << "  " << idx++ << ") " << type << std::endl;
    }

    std::cout << "Select one: ";
    uint32_t choice;
    std::cin >> choice;
    const PQType pqType = types.at(choice);

    std::cout << "Testing the " << pqType << " PQ..." << std::endl;

    switch (pqType) {
    case PQType::Unordered:
        testPriorityQueue<UnorderedPQ>();
        break;
    case PQType::Sorted:
        testPriorityQueue<SortedPQ>();
        break;
    case PQType::Binary:
        testPriorityQueue<BinaryPQ>();
        break;
    case PQType::Pairing:
        testPriorityQueue<PairingPQ>();
        break;
    default:
        std::cout << "Unrecognized PQ type " << pqType << " in main." << std::endl;
        return 1;
    }

    std::cout << "All tests succeeded!" << std::endl;
    return 0;
}