#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;


struct vitri
{
    int idxkho = -1;
    int day = -1;
    int ke = -1;
    int tang = -1;

    bool operator==(const vitri &other) const
    {
        return idxkho == other.idxkho
            && day == other.day
            && ke == other.ke
            && tang == other.tang;
    }
};


struct ovitrikho //luu du lieu hang hoa o vi tri do
{
    string mahang = "TRONG";
    int soluong = 0;
};


struct lohang
{
    int soluong;
    int hansudung;
    lohang *next;

    vitri vt;
};


struct palletnode
{
    string mapallet;
    palletnode *next;
};

struct lohangundo
{
    int soluong;
    int hansudung;
    bool xoatoanbo;

    vitri vt;
};


struct lohangdieuchuyen
{
    int thutu;
    int soluongcu;
    vitri vitricu;
    bool tachnode;
};


struct giaodich
{
    string mahang;
    string loaihang;
    string tenhang;
    string loaigd;
    int soluong;
    int hansudung;

    vector<lohangundo> dsloxuat;

    vitri nguon;
    vitri dich;

    ovitrikho trangthainguoncu;
    ovitrikho trangthaidichcu;

    string mapallet;

    vector<lohangdieuchuyen> dsloDieuChuyen;
};


struct undonode
{
    giaodich gd;
    undonode *next;
};


struct lichsunode
{
    giaodich gd;
    lichsunode *pre;
    lichsunode *next;
};