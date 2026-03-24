#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct Node
{
    int data;
    Node* next;
};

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

namespace UnitTestRecursiveCircularList
{
    TEST_CLASS(UnitTestRecursiveCircularList)
    {
    public:

        TEST_METHOD(SumEvenElements_ReturnsCorrectSum)
        {
            Node* tail = nullptr;

            AddToEnd(tail, 1);
            AddToEnd(tail, 2);
            AddToEnd(tail, 3);
            AddToEnd(tail, 4);
            AddToEnd(tail, 5);
            AddToEnd(tail, 6);

            int result = SumEvenElements(tail);

            Assert::AreEqual(12, result);

            ClearList(tail);
        }
    };
}