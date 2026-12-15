#pragma once
#include "cautruc.h"
#include "queuelohang.h"
class mathang
{
public:
    string mahang;
    string loaihang;
    string tenhang;
    int tongtonkho;
    queuelohang dslohang;
    mathang *next;
    mathang(string ma, string loai, string ten) : mahang(ma), loaihang(loai), tenhang(ten), tongtonkho(0), next(nullptr) {}
};



class nhomloaihang
{
public:
    static const int hash_size = 31;
    string tenloai;
    string tiento;
    mathang *hashtable[hash_size];
    nhomloaihang *next;
    nhomloaihang(string loai, string pre) : tenloai(loai), tiento(pre), next(nullptr)
    {
        for (int i = 0; i < hash_size; i++)
        {
            hashtable[i] = nullptr;
        }
    }

    ~nhomloaihang()
    {
        for (int i = 0; i < hash_size; i++)
        {
            while (hashtable[i] != nullptr)
            {
                mathang *temp = hashtable[i];

                hashtable[i] = hashtable[i]->next;

                delete temp;
            }
        }
    }
};