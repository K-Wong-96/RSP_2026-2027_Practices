#include <iostream>
#include <list>

// Write a function to find the middle node of a singly linked list.
// hint: use 2 pointers to move, fast ptr jumps 2 steps at a time, slow jumps 1 step at a time, when reach end, slow is at the middle.

using namespace std;

class Node {
    public:
        int data;
        Node* next;

        Node(int data)
        {
            this->data = data;
            this->next = nullptr;
        } 
};

Node* findMiddle(Node* head)
{
    Node* fast = head;
    Node* slow = head;

    // loop to move
    while (fast != nullptr && fast->next != nullptr)
    {
        // move slow once
        slow = slow->next;
        // move fast twice
        fast = fast->next->next;
    }

    return slow;
}

// main
int main() {
    Node* head = new Node(10);
    head->next = new Node(20);
    head->next->next = new Node(30);
    head->next->next->next = new Node(40);
    head->next->next->next->next = new Node(50);

    // head -> 10 -> 20 -> 30 -> 40 -> 50
    Node* middle = findMiddle(head);

    cout << "Middle node at address " << middle << " with value " << middle->data << endl;

    // free memory
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
}