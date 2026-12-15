#include <iostream>

using namespace std;

class Node {
    public:
        int data;
        Node* left;
        Node* right;

        Node(int d)
        {
            this->data = d;
            left = right = nullptr;
        }
};

Node* insert_Node(Node* &root, int d)
{
    if (root == nullptr)
    {
        root = new Node(d);
        return root;
    }

    if (root != nullptr && d < root->data)
    {
        root->left = insert_Node(root->left, d);
    } else if (d > root->data)
    {
        root->right = insert_Node(root->right, d);
    }

    return root;
}

Node* findMin(Node* root)
{
    while (root->left != nullptr)
    {
        root = root->left;
    }
    return root;
}

Node* delete_Node(Node* &root, int d)
{
    if (root == nullptr)    return nullptr;


    if (d < root->data)
    {
        root->left = delete_Node(root->left, d);
    } else if (d > root->data)
    {
        root->right = delete_Node(root->right, d);

    } else
    {
        // case 1: 2 children
        if (root->left != nullptr && root->right != nullptr)
        {
            Node* smallest = findMin(root->right);
            root->data = smallest->data;
            root->right = delete_Node(root->right, smallest->data);
        } else if (root->left == nullptr && root->right != nullptr)
        {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->left != nullptr && root->right == nullptr)
        {
            Node* temp = root->left;
            delete root;
            return temp;
        } else
        {
            delete root;
            return nullptr;
        }
        
    }   
    return root;
}

int find_level(Node* root, int d)
{
    int level = 0;
    if (root == nullptr)
        return -1;

    while (root != nullptr)
    {
        if (d == root->data)
        {
            return level;
        } else if (d < root->data)
        {
            root = root->left;
        } else 
        {
            root = root->right;
        }

        level++;
    }

    return level;
}

void in_order_traversal(Node* root)
{
    if (root == nullptr)  return;
    in_order_traversal(root->left);
    cout << root->data << ' ';
    in_order_traversal(root->right);
}

void pre_order_traversal(Node* root)
{
    if (root == nullptr)  return;
    cout << root->data << ' ';
    pre_order_traversal(root->left);
    pre_order_traversal(root->right);
}

void post_order_traversal(Node* root)
{
    if (root == nullptr)  return;
    post_order_traversal(root->left);
    post_order_traversal(root->right);
    cout << root->data << ' ';
}

int main()
{
    Node* root = new Node(10);
    insert_Node(root, 8);
    insert_Node(root, 11);
    insert_Node(root, 12);
    insert_Node(root, 5);
    in_order_traversal(root);
    cout << endl;
    cout << "level of Node 5: " << find_level(root, 5) << endl;
    // pre_order_traversal(root);
    delete_Node(root, 10);
    in_order_traversal(root);
    cout << endl;
}