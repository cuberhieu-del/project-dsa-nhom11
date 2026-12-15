#pragma once
#include "cautruc.h"
class lichsudoublylist
{
private:
    lichsunode *head;
    lichsunode *tail;
    int totalcount;

public:
    lichsudoublylist() : head(nullptr), tail(nullptr), totalcount(0) {}
    int getcount()
    {
        return totalcount;
    }
    void pushback(const giaodich &gd)
    {
        lichsunode *node = new lichsunode{gd, tail, nullptr};
        if (tail != nullptr)
            tail->next = node;
        else
            head = node;
        tail = node;
        totalcount++;
    }
    void popback()
    {
        if (tail == nullptr)
            return;
        lichsunode *temp = tail;
        tail = tail->pre;
        if (tail != nullptr)
            tail->next = nullptr;
        else
            head = nullptr;
        delete temp;
        totalcount--;
    }
    void ingiaodichcuoi(int k)
    {
        cout << "\n===" << k << "GIAO DICH GAN NHAT (TONG:" << totalcount << ")===\n";
        lichsunode *cur = tail;
        int cnt = 0;
        while (cur != nullptr && cnt < k)
        {
            cout << totalcount - cnt << ".[" << cur->gd.loaigd << "]" << cur->gd.mahang << "(" << cur->gd.tenhang << "-" << cur->gd.loaihang << ")| SL: " << cur->gd.soluong << "\n";
            cur = cur->pre;
            cnt++;
        }
    }
    void intoanbolichsu()
    {
        cout << "\n=== TOAN BO LICH SU GIAO DICH (TONG: " << totalcount << ") ===\n";
        lichsunode *curr = head;
        int stt = 1;
        while (curr != nullptr)
        {
            cout << stt++ << ". [" << curr->gd.loaigd << "] " << curr->gd.mahang
                 << " (" << curr->gd.tenhang << " - " << curr->gd.loaihang
                 << ") | SL: " << curr->gd.soluong << "\n";
            curr = curr->next;
        }
    }
};