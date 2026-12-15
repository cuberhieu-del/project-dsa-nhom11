#pragma once
#include "cautruc.h"
class queuelohang
{
private:
    lohang *frontnode;
    lohang *rearnode;

public:
    queuelohang() : frontnode(nullptr), rearnode(nullptr) {}

    queuelohang(const queuelohang &) = delete;
    queuelohang &operator=(const queuelohang &) = delete;
    
    bool empty()
    {
        return frontnode == nullptr;
    }


    void enqueue(int sl, int hsd, const vitri &vt)
    {
        lohang *node = new lohang{
            sl, hsd, nullptr, vt
        };

        if (empty())
        {
            frontnode = rearnode = node;
        }
        else
        {
            rearnode->next = node;
            rearnode = node;
        }
    }

    void pushFront(int sl, int hsd, const vitri &vt)
    {
        lohang *node = new lohang{
            sl, hsd, nullptr, vt
        };

        if (empty())
        {
            frontnode = rearnode = node;
        }
        else
        {
            node->next = frontnode;
            frontnode = node;
        }
    }


    int dequeuefifo(int soluongcanxuat, vector<lohangundo> &dsloxuat)
    {
        int daxuat = 0;

        while (!empty() && soluongcanxuat > 0)
        {
            if (frontnode->soluong <= soluongcanxuat)
            {
                dsloxuat.push_back({frontnode->soluong, frontnode->hansudung, true, frontnode->vt});

                daxuat += frontnode->soluong;
                soluongcanxuat -= frontnode->soluong;

                lohang *temp = frontnode;
                frontnode = frontnode->next;

                if (frontnode == nullptr)
                    rearnode = nullptr;

                delete temp;
            }
            else
            {
                dsloxuat.push_back({soluongcanxuat, frontnode->hansudung, false, frontnode->vt});

                frontnode->soluong -= soluongcanxuat;
                daxuat += soluongcanxuat;
                soluongcanxuat = 0;
            }
        }

        return daxuat;
    }


    int demsaphethan(int nguongngay)
    {
        int tong = 0;
        lohang *cur = frontnode;
        while (cur != nullptr)
        {
            if (cur->hansudung > 0 && cur->hansudung <= nguongngay)
            {
                tong += cur->soluong;
            }
            cur = cur->next;
        }
        return tong;
    }

    int popBack()
    {
        if (frontnode == nullptr)
            return 0;

        int soluong = rearnode->soluong;

        if (frontnode == rearnode)
        {
            delete frontnode;
            frontnode = rearnode = nullptr;
            return soluong;
        }

        lohang *cur = frontnode;

        while (cur->next != rearnode)
        {
            cur = cur->next;
        }

        delete rearnode;
        rearnode = cur;
        rearnode->next = nullptr;

        return soluong;
    }


    bool kiemtraloCuoi(int sl, int hsd, const vitri &vt)
    {
        if (rearnode == nullptr)
            return false;

        return rearnode->soluong == sl
            && rearnode->hansudung == hsd
            && rearnode->vt == vt;
    }


    void khoiphucloxuat(const vector<lohangundo> &dsloxuat)
    {
        for (int i = (int)dsloxuat.size() - 1;
            i >= 0; i--)
        {
            if (dsloxuat[i].xoatoanbo)
            {
                pushFront(dsloxuat[i].soluong, dsloxuat[i].hansudung, dsloxuat[i].vt);
            }
            else
            {
                frontnode->soluong += dsloxuat[i].soluong;
            }
        }
    }


    int demtaivitri(const vitri &vt)
    {
        int tong = 0;
        lohang *cur = frontnode;

        while (cur != nullptr)
        {
            if (cur->vt == vt)
                tong += cur->soluong;

            cur = cur->next;
        }

        return tong;
    }


    int dieuchuyenlo(int soluong, const vitri &nguon, const vitri &dich, vector<lohangdieuchuyen> &ds)
    {
        lohang *cur = frontnode;
        int dachuyen = 0;
        int thutu = 0;

        while (cur != nullptr && soluong > 0)
        {
            if (cur->vt == nguon)
            {
                if (cur->soluong <= soluong)
                {
                    ds.push_back({thutu, cur->soluong, cur->vt, false});

                    soluong -= cur->soluong;
                    dachuyen += cur->soluong;
                    cur->vt = dich;
                }
                else
                {
                    ds.push_back({
                        thutu, cur->soluong,
                        cur->vt, true
                    });

                    lohang *node = new lohang{soluong, cur->hansudung, cur->next, dich};

                    cur->soluong -= soluong;
                    cur->next = node;

                    if (cur == rearnode)
                        rearnode = node;

                    dachuyen += soluong;
                    soluong = 0;
                }
            }

            cur = cur->next;
            thutu++;
        }

        return dachuyen;
    }


    void khoiphucdieuchuyen(
    const vector<lohangdieuchuyen> &ds)
    {
        for (int i = (int)ds.size() - 1; i >= 0; i--)
        {
            lohang *cur = frontnode;

            for (int j = 0; j < ds[i].thutu; j++)
            {
                cur = cur->next;
            }

            if (ds[i].tachnode)
            {
                lohang *temp = cur->next;

                cur->next = temp->next;

                if (temp == rearnode)
                {
                    rearnode = cur;
                }

                delete temp;
            }

            cur->soluong = ds[i].soluongcu;
            cur->vt = ds[i].vitricu;
        }
    }


    void clear()
    {
        while (frontnode != nullptr)
        {
            lohang *temp = frontnode;
            frontnode = frontnode->next;
            delete temp;
        }

        rearnode = nullptr;
    }


    ~queuelohang()
    {
        clear();
    }
};