#include <iostream>

using namespace std;

// BST node
struct Node {
    int data;
    Node* leftSubtree;
    Node* rightSubtree;

    Node(int data) 
    {
        this->data = data;
        this->leftSubtree = nullptr;
        this->rightSubtree = nullptr;
    }
};

// in-order traversal
void inOrder(Node* root)
{
    if (root == NULL)
    {
        return;
    }

    inOrder(root->leftSubtree);
    cout << root->data << " ";
    inOrder(root->rightSubtree);
}

// function to check if 2 BSTs are identical
int isIdentical(Node* root1, Node* root2)
{
    // if both are null, identical, return true
    if (root1 == NULL && root2 == NULL)
    {
        return 1;
    } else if (root1 == NULL || root2 == NULL)
    {
        // not identical, false
        return 0;
    } else 
    {
        // check both left and right subtrees of both BST
        if (root1->data == root2->data && isIdentical(root1->leftSubtree, root2->leftSubtree) && isIdentical(root1->rightSubtree, root2->rightSubtree))
        {
            return 1;
        } else{
            return 0;
        }
    }
}

// main
int main()
{
    Node* root1 = new Node(4);
    root1->leftSubtree = new Node(3);
    root1->leftSubtree->leftSubtree = new Node(1);
    root1->rightSubtree = new Node(8);
    root1->rightSubtree->rightSubtree = new Node(10);
    root1->rightSubtree->leftSubtree = new Node(7);

    Node* root2 = new Node(4);
    root2->leftSubtree = new Node(3);
    root2->leftSubtree->leftSubtree = new Node(1);
    root2->rightSubtree = new Node(8);
    root2->rightSubtree->rightSubtree = new Node(10);
    // root2->rightSubtree->leftSubtree = new Node(7);

    if (isIdentical(root1, root2))
    {
        cout << "Both BSTs are identical" << endl;
    } else 
    {
        cout << "BSTs are NOT identical" << endl;
    }
}

