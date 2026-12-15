#pragma once
#include "cautruc.h"
class undostack
{
private:
    undonode *topnode;

public:
    undostack() : topnode(nullptr) {}
    bool empty()
    {
        return topnode == nullptr;
    }
    void push(const giaodich &gd)
    {
        topnode = new undonode{gd, topnode};
    }
    bool pop(giaodich &outgd)
    {
        if (empty())
            return false;
        undonode *temp = topnode;
        outgd = temp->gd;
        topnode = topnode->next;
        delete temp;
        return true;
    }
};