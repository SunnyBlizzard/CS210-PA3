#pragma once
#include "Node.h"

// An undirected, unweighted graph stored as adjacency lists.
// Vertices are numbered 0, 1, 2, ... in the order they are added.
// adj_[v] is the head of a chain of Node<int>. Each node holds one neighbor of v.
// Graph is not a template: vertices are always numbered with int.
//
// RULES (do not change):
//   - Keep every name and signature exactly as written.
//   - New neighbors go at the FRONT of a chain.
class Graph {
private:
    Node<int>** adj_;     // an array of capacity_ chain heads
    int capacity_;        // the most vertices this graph can hold
    int numVertices_;     // how many vertices have been added
    int numEdges_;        // how many friendships (each counted once)

public:
    // TODO 1: make the adjacency array. Every vertex starts with no neighbors.           --------------------DONE------------------------
    Graph(int capacity) : adj_(nullptr), capacity_(capacity), numVertices_(0), numEdges_(0) {
         adj_ = new Node<int>*[capacity_]{}; //create array of size capacity, the {} sets all slots to nullptr
    }

    // TODO 2: free every node, every int it holds, and the adjacency array.             --------------------DONE------------------------
    ~Graph() {
        for (int i = 0; i < capacity_; i++) {
            while (adj_[i] != nullptr) {           //after chain has been cleared and skips indexes with no chain
                Node<int>* temp = adj_[i] -> next; //save next node
                delete adj_[i] -> data;            //delete the int
                delete adj_[i];                    //delete the node
                adj_[i] = temp;                    //move to next node

            }
        }
        delete[] adj_;
    }

    // Adds a vertex and returns its number. Returns -1 if the graph is full. GIVEN.
    int addVertex() {
        if (numVertices_ == capacity_) {
            return -1;
        }
        numVertices_++;
        return numVertices_ - 1;
    }

    // TODO 3: is there an edge between a and b?                        --------------------DONE------------------------
    bool hasEdge(int a, int b) const {
        if (a < 0 || a >= numVertices_) return false; //catch invalid index

        Node<int>* temp = adj_[a];
        while (temp != nullptr) {  //iterate through the chain freeing the first one and reseting the front to the next one in line
            if (*(temp -> data) == b) {
                return true;
            }
            temp = temp -> next;
        }
        return false;
    }

    // TODO 4: add an undirected edge between a and b.                                  --------------------DONE------------------------
    //   - Return false (and add nothing) if a or b is not a vertex,
    //     if a == b, or if the edge already exists.
    //   - Otherwise put b at the FRONT of a's chain, put a at the FRONT of b's chain,
    //     count the edge once, and return true.                                        --------------------DONE------------------------
    bool addEdge(int a, int b) {
        if (a < 0 || a >= numVertices_) return false; //catch invalid index
        if (b < 0 || b >= numVertices_) return false; //catch invalid index
        if (a == b) return false;                     //catch same index (invalid edge)
        if (hasEdge(a, b)) return false;              //catch existing edges

        Node<int>* temp = adj_[b];
        int* Aint = new int(a);
        Node<int>* newANode = new Node<int>(Aint);
        newANode -> next = temp;
        adj_[b] = newANode;

        temp = adj_[a];
        int* Bint = new int(b);
        Node<int>* newBNode = new Node<int>(Bint);
        newBNode -> next = temp;
        adj_[a] = newBNode;

        numEdges_++;
        return true;
    }

    // TODO 5: how many neighbors does v have?                                 --------------------DONE------------------------
    int degree(int v) const {
        Node<int>* temp = adj_[v];
        Node<int>* temp = adj_[v];
        int neighbors = 0;
        while (temp != nullptr) {
            neighbors++;
            temp = temp -> next;
        }
        return neighbors;
    }

    // The first node in v's chain. Walk it with ->next. GIVEN.
    Node<int>* neighbors(int v) const {
        return adj_[v];
    }

    int numVertices() const { return numVertices_; }
    int numEdges() const { return numEdges_; }
};
