// Project identifier: 43DE0E0C4C76BFAA6D8C2F5AEAE0518A9C251F4E

#ifndef PAIRINGPQ_H
#define PAIRINGPQ_H

#include "Eecs281PQ.hpp"
#include <deque>
#include <utility>
#include <cassert>

template<typename TYPE, typename COMP_FUNCTOR = std::less<TYPE>>
class PairingPQ : public Eecs281PQ<TYPE, COMP_FUNCTOR> {
    using BaseClass = Eecs281PQ<TYPE, COMP_FUNCTOR>;

public:
    class Node {
    public:
        explicit Node(const TYPE &val)
            : elt{ val }, child{ nullptr }, sibling{ nullptr }, prev{ nullptr }
        {}

        const TYPE &getElt() const { return elt; }
        const TYPE &operator*() const { return elt; }

        friend std::ostream &operator<<(std::ostream &os, const Node &node) {
            os << node.elt;
            return os;
        }

    private:
        TYPE elt;
        Node *child;
        Node *sibling;
        Node *prev;
        
        friend PairingPQ;
    }; // Node

    explicit PairingPQ(COMP_FUNCTOR comp = COMP_FUNCTOR())
        : BaseClass{ comp }, root{ nullptr }, count{ 0 } {}

    // Description: Construct a pairing heap out of an iterator range.
    template<typename InputIterator>
    PairingPQ(InputIterator start, InputIterator end, COMP_FUNCTOR comp = COMP_FUNCTOR())
        : BaseClass{ comp }, root{ nullptr }, count{ 0 } {

        for (auto it = start; it != end; ++it) {
            push(*it);
        }
    } 

    // Description: Copy constructor.
    PairingPQ(const PairingPQ &other)
        : BaseClass{ other.compare }, root{ nullptr }, count{ 0 } {

        if (!other.root) return;

        std::deque<Node*> nodes;
        collectNodesIterative(other.root, nodes);
        
        for (Node* node : nodes) {
            push(node->elt);
        }
    } 

    // Description: Copy assignment operator.
    PairingPQ &operator=(const PairingPQ &rhs) {
        if (this != &rhs) {

            clear();
            this->compare = rhs.compare;
            if (rhs.root) {

                std::deque<Node*> nodes;
                collectNodesIterative(rhs.root, nodes);
                
                for (Node* node : nodes) {
                    push(node->elt);
                }
            }
        }
        return *this;
    } 

    // Description: Destructor
    ~PairingPQ() {
        clear();
    } 

    virtual void push(const TYPE &val) override {
        Node* newNode = new Node(val);
        root = meld(root, newNode);
        count++;
    }

    // Description: Remove the most extreme element.
    virtual void pop() override {
        if (empty()) return;

        Node* oldRoot = root;
        Node* firstChild = root->child;
        delete oldRoot;
        count--;

        if (!firstChild) {
            root = nullptr;
            return;
        }

        std::deque<Node*> trees;
        Node* curr = firstChild;
        while (curr) {
            Node* next = curr->sibling;
            curr->prev = nullptr;
            curr->sibling = nullptr;
            trees.push_back(curr);
            curr = next;
        }

        // Multipass pairing
        while (trees.size() > 1) {
            Node* first = trees.front();
            trees.pop_front();
            Node* second = trees.front();
            trees.pop_front();
            trees.push_back(meld(first, second));
        }
        
        root = trees.empty() ? nullptr : trees.front();
    }

    // Description: Return the most extreme element.
    virtual const TYPE &top() const override { 

        assert(!empty());

        return root->elt;
    }

    // Description: Get the number of elements.
    virtual std::size_t size() const override { return count; }

    // Description: Return true if the pairing heap is empty.
    virtual bool empty() const override { return count == 0;} 

    // Description: Updates the priority of an element.
    void updateElt(Node* node, const TYPE &new_value) {

        if (this->compare(new_value, node->elt)) {
            return;
        }
        
        node->elt = new_value;
        if (node == root) return;
        
        if (node->prev) {
            if (node->prev->child == node) {

                node->prev->child = node->sibling;

            } else {
                node->prev->sibling = node->sibling;
            }
        }
        if (node->sibling) {
            node->sibling->prev = node->prev;
        }
        
        node->sibling = nullptr;
        node->prev = nullptr;
        
        root = meld(root, node);
    }

    // Description: Add a new element to the heap and return a pointer to the
    //              newly created node.
    Node* addNode(const TYPE &val) {
        Node* newNode = new Node(val);
        root = meld(root, newNode);
        count++;
        return newNode;
    }

    virtual void updatePriorities() override {
        if (empty()) return;
        
        std::deque<Node*> allNodes;
        collectNodesIterative(root, allNodes);
        
        // Reset all ptrs
        for (Node* node : allNodes) {
            node->child = nullptr;
            node->sibling = nullptr;
            node->prev = nullptr;
        }
        
        // Rebuild heap by melding all nodes
        root = nullptr;
        for (Node* node : allNodes) {
            root = meld(root, node);
        }
    }

private:
    Node *root;
    std::size_t count;

    Node *meld(Node *a, Node *b) {
        if (!a) return b;
        if (!b) return a;
        
        if (this->compare(a -> elt, b -> elt)) {
            std::swap(a, b);
        }

        b -> sibling = a -> child;
        if (a -> child) {
            a -> child -> prev = b;
        }
        b -> prev = a;
        a -> child = b;
        a -> prev = nullptr;
        a -> sibling = nullptr;

        return a;
    }
    
    void collectNodesIterative(Node* startNode, std::deque<Node*>& nodes) {
        if (!startNode) return;
        
        std::deque<Node*> toProcess;
        toProcess.push_back(startNode);
        
        while (!toProcess.empty()) {
            
            Node* use = toProcess.front();

            toProcess.pop_front();
            nodes.push_back(use);
            
            if (use -> child) {
                Node* child = use -> child;
                while (child) {
                    toProcess.push_back(child);
                    child = child -> sibling;
                }
            }
        }
    }
    
    void clear() {
        if (!root) return;
        
        std::deque<Node*> toDelete;
        toDelete.push_back(root);
        
        while (!toDelete.empty()) {
            Node* use2 = toDelete.front();
            toDelete.pop_front();

            if (use2 -> child) {
                Node* child = use2 -> child;
                while (child) {
                    Node* nextChild = child->sibling;
                    toDelete.push_back(child);
                    child = nextChild;
                }
            }
            
            delete use2;
        }
        
        root = nullptr;
        count = 0;
    }
};

#endif