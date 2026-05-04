#include "DoublyLinkedList.h"
#include <iostream>
#include <string>
#include <sstream>
/**
 * Konstruktor für eine leere Liste
 */
DoublyLinkedList::DoublyLinkedList()
{
    mNodesCount = 0;
    mAnchor = nullptr;
}
/**
 * Getter für die Anzahl der Nodes in der Liste
 */
int DoublyLinkedList::getNodesCount()
{
    int result = this->mNodesCount;
    return result;
}
/**
 * Getter für den Pointer Anchor welches auf das erste Element zeigt
 */
Node *DoublyLinkedList::getAnchor()
{
    return this->mAnchor;
}

/**
 * Getter für den Wert der ersten Node
 */
int DoublyLinkedList::getFront()
{
    if (mAnchor != nullptr)
    { // if anchor is a nullptr that means the list is empty
        return mAnchor->getValue();
    }
}

/**
 * Getter für den Wert der letzten Node
 */
int DoublyLinkedList::getBack()
{
    Node *tmp = mAnchor;
    for (int i = 0; i < mNodesCount; i++)
    {
        if (tmp->getNext() == nullptr)
        {
            return tmp->getValue();
        }
        tmp = tmp->getNext();
    }
}

/**
 * Fügt eine Node der Liste am Ende hinzu
 */
/**
 * Fügt eine Node der Liste am Ende hinzu
 */
void DoublyLinkedList::addNode(int value)
{
    Node *newNode = new Node(value);
    Node *tmp = mAnchor;

    if (mAnchor == nullptr)
    {
        mAnchor = newNode;
        newNode->setNext(nullptr);
        newNode->setPrev(nullptr);
        mNodesCount++;
        return; // must return directly
    }
    else if (!search(value)) //(in line 73 of the test case, the 4 appears twice, resulting in a count of 7)
    {
        while (tmp->getNext() != nullptr)
            tmp = tmp->getNext();

        tmp->setNext(newNode); // here is a issue with nullptr dereferencing
        newNode->setPrev(tmp);
        mNodesCount++;
        return;
    }
}
/**
 * Sucht ob eine Node mit einem bestimmten Wert bereits in der Liste ist
 */
bool DoublyLinkedList::search(int value)
{
    Node *search = mAnchor;
    if (mAnchor != nullptr)
    {
        for (int i = 0; i < mNodesCount; i++)
        {
            if (search->getValue() == value)
            {
                return true; // the return order was wrong here
            }
            search = search->getNext();
        }
    }
    return false;
}

/**
 * Löscht eine Node mit einem bestimmten Wert
 */
bool DoublyLinkedList::deleteValue(int value)
{
    if (mAnchor == nullptr) // empty list, cannot delete anything
    {
        return false;
    }
    Node *tmp = mAnchor; // copy of the header, for traversal
    if (search(value))
    {
        for (int i = 0; i < mNodesCount; i++)
        {
            if (tmp->getValue() == value)
            {
                if (tmp->getPrev())
                    tmp->getPrev()->setNext(tmp->getNext());
                else
                    mAnchor = tmp->getNext();
                if (tmp->getNext())
                    tmp->getNext()->setPrev(tmp->getPrev());
                delete tmp;
                mNodesCount--;
                return true;
            }
            tmp = tmp->getNext();
        }
    }
    return false;
}

/**
 * Vertauscht zwei Nodes basierend auf ihren Werten
 */
bool DoublyLinkedList::swap(int valueOne, int valueTwo)
{
    if (valueOne == valueTwo || mNodesCount < 2)
        return false;

    Node *first = nullptr;
    Node *second = nullptr;
    Node *current = mAnchor;

    // Find both nodes
    while (current)
    {
        if (current->getValue() == valueOne)
            first = current;
        else if (current->getValue() == valueTwo)
            second = current;
        current = current->getNext();
    }

    // if after traversing the list, the elements are not found, then return false
    if (!first || !second)
        return false;

    // here only the values were being swaped, thats why the test casses fail
    //  int temp = first->getValue();
    //  first->setValue(second->getValue());
    //  mNodesCount++;
    //  second->setValue(temp);

    // check if first actually comes before second:-
    current = mAnchor;                                       // reassign current back to the head
    while (current && current != first && current != second) // keep looping till we find first or second
        current = current->getNext();
    if (current == second) // if the loop stopped cause second showed up before first then swap first and second
    {
        Node *tmp = first;
        first = second;
        second = tmp;
    }

    Node *firstPrev = first->getPrev();
    Node *firstNext = first->getNext();
    Node *secondPrev = second->getPrev();
    Node *secondNext = second->getNext();

    // Case 1: adjacent to each other:-  first <-> second
    if (firstNext == second)
    {
        first->setPrev(second);
        first->setNext(secondNext);
        second->setPrev(firstPrev);
        second->setNext(first);
        if (firstPrev)
            firstPrev->setNext(second);
        if (secondNext)
            secondNext->setPrev(first);
    }
    else // Case 2:-  non adjacent case:-
    {
        first->setPrev(secondPrev);
        first->setNext(secondNext);
        second->setPrev(firstPrev);
        second->setNext(firstNext);

        if (firstPrev)
            firstPrev->setNext(second);
        if (firstNext)
            firstNext->setPrev(second);
        if (secondPrev)
            secondPrev->setNext(first);
        if (secondNext)
            secondNext->setPrev(first);
    }

    // Case 3:- if the head was swapped, we need to adjust the mAnchor
    if (mAnchor == first)
    {
        mAnchor = second;
    }
    else if (mAnchor == second)
    {
        mAnchor = first;
    }
    return true;
}

/** Replace an existing elemenet in the list with an new element**/
bool DoublyLinkedList::replace(int oldValue, int newValue)
{
    // if the list is empty return false
    if (mAnchor == nullptr)
        return false;

    // if the new value is already in the list
    if (search(newValue))
        return false;

    // search for the element=oldValue in the list
    Node *tmp = mAnchor;
    while (tmp != nullptr) // traverse till the end of the list
    {
        if (tmp->getValue() == oldValue)
        {
            Node *newNode = new Node(newValue);

            // wire new node into neighbours of the old node
            newNode->setPrev(tmp->getPrev());
            newNode->setNext(tmp->getNext());

            // rewire the other nodes so that they know about the newnode(the one to be replaced)
            if (tmp->getPrev() != nullptr)
                tmp->getPrev()->setNext(newNode);
            else
                mAnchor = newNode; // if tmp(current node) is the head

            if (tmp->getNext() != nullptr) // nothing to do in case tmp is tail
                tmp->getNext()->setPrev(newNode);

            delete tmp;
            return true;
        }
        tmp = tmp->getNext();
    }
    return false; // return false if the old value was not found
}