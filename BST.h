#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
#include "Students.h"
using namespace std;

// ---------------- MODULE 2: BINARY SEARCH TREE ----------------
// Students are stored by ID. Left child < parent < right child.
// Search / insert / delete take O(h) time (O(log n) on average).
// All main operations are written RECURSIVELY.

struct BSTNode
{
    Student data;
    BSTNode* left;
    BSTNode* right;
};

class BST
{
private:
    BSTNode* root;

    BSTNode* createNode(Student s)
    {
        BSTNode* node = new BSTNode;
        node->data = s;
        node->left = NULL;
        node->right = NULL;
        return node;
    }

    BSTNode* insert(BSTNode* node, Student s)
    {
        if (node == NULL)
            return createNode(s);
        if (s.id < node->data.id)
            node->left = insert(node->left, s);
        else if (s.id > node->data.id)
            node->right = insert(node->right, s);
        return node; // duplicate IDs are ignored
    }

    BSTNode* search(BSTNode* node, int id, int &comparisons)
    {
        if (node == NULL)
            return NULL;
        comparisons++;
        if (id == node->data.id)
            return node;
        if (id < node->data.id)
            return search(node->left, id, comparisons);
        return search(node->right, id, comparisons);
    }

    BSTNode* findMin(BSTNode* node)
    {
        while (node->left != NULL)
            node = node->left;
        return node;
    }

    BSTNode* remove(BSTNode* node, int id, bool &found)
    {
        if (node == NULL)
            return NULL;

        if (id < node->data.id)
            node->left = remove(node->left, id, found);
        else if (id > node->data.id)
            node->right = remove(node->right, id, found);
        else
        {
            found = true;
            // Case 1 & 2: zero or one child
            if (node->left == NULL)
            {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == NULL)
            {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            // Case 3: two children -> copy inorder successor, delete it
            BSTNode* succ = findMin(node->right);
            node->data = succ->data;
            node->right = remove(node->right, succ->data.id, found);
        }
        return node;
    }

    void inorder(BSTNode* node)
    {
        if (node == NULL)
            return;
        inorder(node->left);
        printStudent(node->data);
        inorder(node->right);
    }

    int height(BSTNode* node)
    {
        if (node == NULL)
            return 0;
        int lh = height(node->left);
        int rh = height(node->right);
        if (lh > rh)
            return lh + 1;
        return rh + 1;
    }

    int count(BSTNode* node)
    {
        if (node == NULL)
            return 0;
        return 1 + count(node->left) + count(node->right);
    }

    // prints the tree sideways (root on the left, right subtree on top)
    void printSideways(BSTNode* node, int level)
    {
        if (node == NULL)
            return;
        printSideways(node->right, level + 1);
        for (int i = 0; i < level; i++)
            cout << "        ";
        cout << node->data.id << endl;
        printSideways(node->left, level + 1);
    }

    void destroy(BSTNode* node)
    {
        if (node == NULL)
            return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST()
    {
        root = NULL;
    }

    ~BST()
    {
        destroy(root);
    }

    void insert(Student s)
    {
        root = insert(root, s);
    }

    // returns pointer to the student's record, or NULL if not found
    Student* search(int id, int &comparisons)
    {
        comparisons = 0;
        BSTNode* result = search(root, id, comparisons);
        if (result == NULL)
            return NULL;
        return &result->data;
    }

    bool exists(int id)
    {
        int c;
        return search(id, c) != NULL;
    }

    bool remove(int id)
    {
        bool found = false;
        root = remove(root, id, found);
        return found;
    }

    void displayInorder()
    {
        if (root == NULL)
        {
            cout << "  Tree is empty." << endl;
            return;
        }
        printStudentHeader();
        inorder(root);
    }

    void displayStructure()
    {
        if (root == NULL)
        {
            cout << "  Tree is empty." << endl;
            return;
        }
        cout << "  (Tree printed sideways: root on the left, right child above)\n\n";
        printSideways(root, 0);
        cout << "\n  Nodes : " << count(root) << endl;
        cout << "  Height: " << height(root) << endl;
    }
};

#endif
