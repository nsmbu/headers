#pragma once

#include <basis/seadTypes.h>

template <typename T>
class LineNodeMgr
{
public:
    struct Node
    {
        Node(T* obj_)
            : obj(obj_)
            , next(nullptr)
            , prev(nullptr)
        {
        }

        T* obj;
        Node* next;
        Node* prev;
    };
    static_assert(sizeof(Node) == 0xC, "LineNodeMgr::Node size mismatch");

public:
    LineNodeMgr()
        : mTop(nullptr)
        , mLast(nullptr)
    {
    }

    Node* top() const
    {
        return mTop;
    }

    Node* last() const
    {
        return mLast;
    }

    bool contains(const Node* node) const
    {
        if (node == nullptr)
            return false;

        return node->next != nullptr || node->prev != nullptr || node == mTop;
    }

    virtual void insertLineNode(Node* node, Node* basis)
    {
        if (basis == nullptr)
        {
            pushFront(node);
            return;
        }

        if (node == nullptr)
            return;

        node->next = basis->next;
        node->prev = basis;
        basis->next = node;

        if (node->next != nullptr)
            node->next->prev = node;

        if (node->next == nullptr)
            mLast = node;
    }

    virtual void removeLineNode(Node* node)
    {
        if (node == nullptr)
            return;

        if (node->prev != nullptr)
            node->prev->next = node->next;

        else if (node == mTop)
            mTop = node->next;

        if (node->next != nullptr)
            node->next->prev = node->prev;

        else if (node == mLast)
            mLast = node->prev;

        node->next = nullptr;
        node->prev = nullptr;
    }

    virtual void addLastLineNode(Node* node)
    {
        if (node == nullptr)
            return;

        if (mLast != nullptr)
        {
            mLast->next = node;
            node->prev = mLast;
        }
        else
        {
            mTop = node;
        }

        mLast = node;
    }

    virtual void addTopLineNode(Node* node)
    {
        if (node == nullptr)
            return;

        if (mTop != nullptr)
        {
            mTop->prev = node;
            node->next = mTop;
        }
        else
        {
            mLast = node;
        }

        mTop = node;
    }

    virtual void listClean()
    {
        while (mTop != nullptr)
            erase(mTop);
    }

protected:
    Node* mTop;
    Node* mLast;
};
static_assert(sizeof(LineNodeMgr<void>) == 0xC, "LineNodeMgr size mismatch");
