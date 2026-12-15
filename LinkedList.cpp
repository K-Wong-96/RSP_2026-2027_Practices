#include <iostream>

using namespace std;

class Node {
    public:

        int data;
        Node* next;

        Node(int d)
        {
            this->data = d;
            this->next = nullptr;
        }
};

void insert(Node* &head, int d)
{
    Node* curr = head;
    Node* prev = nullptr;

    while (curr != nullptr && curr->data < d)
    {
        prev = curr;
        curr = curr->next;
    }

    Node* new_node = new Node(d);
    new_node->next = curr;

    if (prev == nullptr)
    {
        head = new_node;
    } else{
        prev->next = new_node;
    }
    
}

void deleteNode(Node* &head, int d)
{
    Node* curr = head;
    Node* prev = nullptr;

    while (curr != nullptr && curr->data < d)
    {
        prev = curr;
        curr = curr->next;
    }

    if (curr != nullptr && curr->data == d)
    {
        if (prev == nullptr)
        {
            head = head->next;
        } else
        {
            prev->next = curr->next;
        }

        delete curr;
    } else
    {
        cout << d << " does not exist" << endl;
        return;
    }
}

void reverseList(Node* &head)
{
    Node* curr = head;
    Node* prev = nullptr;
    Node* next = nullptr;

    while (curr != nullptr)
    {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
        head = prev;
    }
}

void printList(Node* &head)
{
    Node* curr = head;
    while (curr != nullptr)
    {
        cout << curr->data;
        if (curr->next != nullptr)
        {
            cout << ", ";
        }
        else
        {
            cout << endl;
        }
        curr = curr->next;
    }
}

int main()
{
    Node* head = new Node(10);
    head->next = new Node(15);
    head->next->next = new Node(25);

    insert(head, 5);
    insert(head, 20);
    printList(head);
    deleteNode(head, 30);
    deleteNode(head, 20);
    printList(head);
    reverseList(head);
    printList(head);
}