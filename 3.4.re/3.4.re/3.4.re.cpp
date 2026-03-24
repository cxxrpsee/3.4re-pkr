#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* next;
};

void InitList(Node*& tail)
{
    tail = nullptr;
}

bool IsEmpty(Node* tail)
{
    return tail == nullptr;
}

void AddToEnd(Node*& tail, int value)
{
    Node* newNode = new Node;
    newNode->data = value;

    if (tail == nullptr)
    {
        tail = newNode;
        tail->next = tail;
    }
    else
    {
        newNode->next = tail->next;
        tail->next = newNode;
        tail = newNode;
    }
}

void CreateListRecursive(Node*& tail, int n, int index = 1)
{
    if (index > n)
        return;

    int value;
    cout << "Enter element #" << index << ": ";
    cin >> value;

    AddToEnd(tail, value);
    CreateListRecursive(tail, n, index + 1);
}

void PrintListRecursive(Node* current, Node* start)
{
    cout << current->data << " ";

    if (current->next == start)
        return;

    PrintListRecursive(current->next, start);
}

void PrintList(Node* tail)
{
    if (tail == nullptr)
    {
        cout << "List is empty." << endl;
        return;
    }

    Node* head = tail->next;
    PrintListRecursive(head, head);
    cout << endl;
}

int SumEvenElementsRecursive(Node* current, Node* start)
{
    int value = (current->data % 2 == 0) ? current->data : 0;

    if (current->next == start)
        return value;

    return value + SumEvenElementsRecursive(current->next, start);
}

int SumEvenElements(Node* tail)
{
    if (tail == nullptr)
        return 0;

    return SumEvenElementsRecursive(tail->next, tail->next);
}

void ClearListRecursive(Node* current, Node* tail)
{
    if (current == tail)
    {
        delete tail;
        return;
    }

    Node* nextNode = current->next;
    delete current;
    ClearListRecursive(nextNode, tail);
}

void ClearList(Node*& tail)
{
    if (tail == nullptr)
        return;

    Node* head = tail->next;
    ClearListRecursive(head, tail);
    tail = nullptr;
}

int main()
{
    Node* tail;
    InitList(tail);

    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    CreateListRecursive(tail, n);

    cout << "List: ";
    PrintList(tail);

    int sum = SumEvenElements(tail);
    cout << "Sum of even elements: " << sum << endl;

    ClearList(tail);

    return 0;
}