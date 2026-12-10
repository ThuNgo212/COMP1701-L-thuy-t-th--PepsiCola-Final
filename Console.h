#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "ThamQuan.h"
#include "DiaDiem.h"
using namespace std;

class Console {
private:
    const ThamQuan& _tq;
    vector<DiaDiem> _ds;

    void hienThiMenu() const;
    int docSoNguyen(const string& loiNhac, int tu, int den) const;
    void inDanhSach() const;
    void xuLyTimDuong() const;
    void xuLyThamQuan() const;
public:
    Console(const ThamQuan& tq, const vector<DiaDiem>& ds);
    Console(const Console& c);
    void chay();
};
