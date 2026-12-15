#pragma once
#include "cautruc.h"

class palletstack
{
private:
    palletnode *topnode;
    int count;

public:
    palletstack() : topnode(nullptr), count(0) {}
    bool empty()
    {
        return topnode == nullptr;
    }
    int size() { return count; }
    void push(const string &plt)
    {
        if (plt.empty())
            return;
        topnode = new palletnode{plt, topnode};
        count++;
    }
    string pop()
    {
        if (empty())
            return "";
        palletnode *temp = topnode;
        string val = temp->mapallet;
        topnode = topnode->next;
        delete temp;
        count--;
        return val;
    }
    void hienthitop(int k)
    {
        cout << "\n-- top" << k << "pallet tren cung (tong:" << count << ")---\n";
        palletnode *cur = topnode;
        int i = 0;
        while (cur != nullptr && i < k)
        {
            cout << "[" << i + 1 << "]" << cur->mapallet << "\n";
            cur = cur->next;
            i++;
        }
    }
};