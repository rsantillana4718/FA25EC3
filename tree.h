//
// Created by Manju Muralidharan on 11/22/25.
//

#ifndef FA25EC3_TREE_H
#define FA25EC3_TREE_H

#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <limits>   // for numeric_limits
using namespace std;

/*
   TEMPLATE TREE CLASS
   Multiple parents may point to the same child.
   Students must manage storage, pointers, and dynamic allocation.

   Requirements:
   1. Templated Tree class.
   2. Nodes stored dynamically.
   3. Each node has:
      - id
      - data
      - vector of children pointers
   4. Students must prevent memory leaks.
   5. Students must create createRoot, addNode, findNode, print functions, etc.
*/


template <typename U>
class Node {
public:
    string id;
    U data;
    vector<Node<U>*> children;

    // Constructor
    Node(const string &nodeID, const U &value)
        : id(nodeID), data(value) {}
};

template <typename T>
class Tree {
private:
    Node<T>* root;

    // Helper: DFS search
    Node<T>* findNodeRecursive(Node<T>* current, const string &id) {
        if (current == nullptr) return nullptr;
        if (current->id == id) return current;

        for (Node<T>* child : current->children) {
            Node<T>* result = findNodeRecursive(child, id);
            if (result != nullptr) {
                return result;
            }
        }
        return nullptr;
    }

    // Helper: collect all nodes reachable from root (for printing)
    void collectNodes(Node<T>* current,
                      vector<Node<T>*>& order,
                      unordered_set<Node<T>*>& visited) {
        if (current == nullptr) return;
        if (visited.count(current)) return;

        visited.insert(current);
        order.push_back(current);

        for (Node<T>* child : current->children) {
            collectNodes(child, order, visited);
        }
    }

    // Helper: delete all nodes reachable from current (protect against multi-parents)
    void deleteSubtree(Node<T>* current,
                       unordered_set<Node<T>*>& visited) {
        if (current == nullptr) return;
        if (visited.count(current)) return;

        visited.insert(current);

        for (Node<T>* child : current->children) {
            deleteSubtree(child, visited);
        }

        delete current;
    }

public:
    Tree();
    // Initialize root pointer to nullptr

    void createRoot(const string &id, const T &value);
    // Allocate memory, assign id, assign data, set as root

    void addNode(const string &parentID, const string &childID, const T &value);
    // Find parent, create child, link parent to child
    // Support repeated children under multiple parents

    Node<T>* findNode(const string &id);
    // Use DFS to search tree

    void printAll();
    // Print entire structure in readable form

    void playGame();
    // Start at the root and let the user traverse by choosing children

    ~Tree();
    // Free all allocated memory
};

// =======================
// Tree<T> IMPLEMENTATION
// =======================

template <typename T>
Tree<T>::Tree() : root(nullptr) {
    // root initialized to nullptr
}

template <typename T>
void Tree<T>::createRoot(const string &id, const T &value) {
    // If a root already exists, delete existing structure to avoid leaks
    if (root != nullptr) {
        unordered_set<Node<T>*> visited;
        deleteSubtree(root, visited);
        root = nullptr;
    }

    root = new Node<T>(id, value);
}

template <typename T>
void Tree<T>::addNode(const string &parentID, const string &childID, const T &value) {
    // Ensure we have a root (normally createRoot is called first)
    if (root == nullptr) {
        root = new Node<T>(parentID, T{});
    }

    // Find parent node
    Node<T>* parent = findNode(parentID);
    if (parent == nullptr) {
        // If parent is not found, do nothing (assignment flow should find it)
        return;
    }

    // Check if child already exists
    Node<T>* child = findNode(childID);

    if (child == nullptr) {
        // First time seeing this child, create it
        child = new Node<T>(childID, value);
    }

    // Link parent -> child, avoiding duplicate edges
    bool alreadyChild = false;
    for (Node<T>* existing : parent->children) {
        if (existing == child) {
            alreadyChild = true;
            break;
        }
    }

    if (!alreadyChild) {
        parent->children.push_back(child);
    }
}

template <typename T>
Node<T>* Tree<T>::findNode(const string &id) {
    if (root == nullptr) return nullptr;
    return findNodeRecursive(root, id);
}

template <typename T>
void Tree<T>::printAll() {
    if (root == nullptr) {
        cout << "(tree is empty)" << endl;
        return;
    }

    unordered_set<Node<T>*> visited;
    vector<Node<T>*> order;

    // Collect nodes reachable from the root
    collectNodes(root, order, visited);

    // Sort by id for stable output
    sort(order.begin(), order.end(),
         [](Node<T>* a, Node<T>* b) {
             return a->id < b->id;
         });

    // Print each node
    for (Node<T>* node : order) {
        cout << "Node " << node->id << ": " << node->data << endl;

        if (node->children.empty()) {
            cout << "  Child -> (none)" << endl;
        } else {
            for (Node<T>* child : node->children) {
                cout << "  Child -> " << child->id << endl;
            }
        }

        cout << endl;
    }
}

template <typename T>
void Tree<T>::playGame() {
    if (root == nullptr) {
        cout << "No story loaded." << endl;
        return;
    }

    Node<T>* current = root;

    cout << "===== Begin Adventure =====" << endl << endl;

    while (current != nullptr) {
        // 1. Display current node's text
        cout << current->data << endl;

        // 2. If no children, end
        if (current->children.empty()) {
            cout << "There are no further paths." << endl;
            cout << "Your journey ends here." << endl << endl;
            break;
        }

        // 3. Show numbered options for each child
        cout << "Choose your next action:" << endl;
        for (size_t i = 0; i < current->children.size(); ++i) {
            Node<T>* child = current->children[i];
            cout << (i + 1) << ". " << child->data << endl;
        }

        // 4. Ask the user which path to take
        int selection = 0;
        cout << "Selection: ";
        if (!(cin >> selection)) {
            // Non-numeric input
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input, ending adventure." << endl;
            break;
        }

        // 5. Validate selection
        if (selection < 1 ||
            static_cast<size_t>(selection) > current->children.size()) {
            cout << "Invalid choice, please try again." << endl << endl;
            continue;
        }

        // 6. Move to selected child
        current = current->children[selection - 1];
        cout << endl;
    }

    cout << "===== Adventure Complete =====" << endl;
}

template <typename T>
Tree<T>::~Tree() {
    unordered_set<Node<T>*> visited;
    deleteSubtree(root, visited);
    root = nullptr;
}

#endif //FA25EC3_TREE_H
