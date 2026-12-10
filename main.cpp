// main.cpp - Đồ án Lý thuyết đồ thị: tham quan nhiều địa điểm du lịch (Dijkstra)
#include <iostream>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

#include "DiaDiem.h"
#include "DoThi.h"
#include "ThamQuan.h"
#include "Dijkstra.h"
#include "Console.h"
using namespace std;

// Danh sách đường đi: {id địa điểm A, id địa điểm B, khoảng cách km}.
// Giống hệt DANH_SACH_DUONG trong Maps.html. id bắt đầu từ 1 (thứ tự dòng trong dia_diem.txt).
struct DuongDi { int a, b; double km; };
static const DuongDi DANH_SACH_DUONG[] = {
    {1, 2, 0.8}, {1, 6, 0.8}, {1, 5, 1.3},
    {2, 3, 0.1}, {2, 7, 1.0}, {2, 9, 1.9}, {2, 11, 2.0},
    {3, 4, 1.1}, {5, 4, 1.1}, {4, 7, 0.3}, {4, 8, 0.5},
    {8, 10, 1.8}, {5, 10, 2.3}, {9, 11, 1.2}, {6, 11, 2.2},
    {9, 12, 3.9}, {8, 12, 6.0}
};

// Dựng đồ thị vô hướng: chỉ số đỉnh = id - 1 = chỉ số địa điểm trong ds.
static DoThi xayDungDoThi(const vector<DiaDiem>& ds) {
    int n = (int)ds.size();
    DoThi g(n, false);
    int soDuong = (int)(sizeof(DANH_SACH_DUONG) / sizeof(DANH_SACH_DUONG[0]));
    for (int i = 0; i < soDuong; i++) {
        int u = DANH_SACH_DUONG[i].a - 1;
        int v = DANH_SACH_DUONG[i].b - 1;
        if (u >= n || v >= n) {
            cout << "[Canh bao] Bo qua duong " << DANH_SACH_DUONG[i].a << "-" << DANH_SACH_DUONG[i].b
                 << " vi dia_diem.txt chi co " << n << " dia diem.\n";
            continue;
        }
        g.themCanh(u, v, DANH_SACH_DUONG[i].km);
    }
    return g;
}

// Cảnh báo nếu có địa điểm không nối được với phần còn lại của đồ thị.
static void kiemTraLienThong(const DoThi& g, const vector<DiaDiem>& ds) {
    KetQuaDijkstra kq = Dijkstra::chay(g, 0);
    for (int i = 0; i < (int)ds.size(); i++)
        if (!kq.coDuong(i))
            cout << "[Canh bao] \"" << ds[i].getTenDiaDiem()
                 << "\" chua co duong noi toi cac dia diem khac.\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001); // hiển thị tiếng Việt UTF-8
#endif
    vector<DiaDiem> ds = DiaDiem::docFile(); // tự tạo dia_diem.txt nếu chưa có
    if (ds.size() < 2) {
        cout << "Khong du du lieu dia diem trong dia_diem.txt!\n";
        return 1;
    }

    DoThi g = xayDungDoThi(ds);
    kiemTraLienThong(g, ds);
    ThamQuan tq(g, ds);   // g và ds phải sống suốt chương trình (ThamQuan giữ tham chiếu)
    tq.xuatDuLieuJS("du_lieu.js"); // Maps.html đọc file này để vẽ địa điểm và mạng đường
    Console console(tq, ds);
    console.chay();
    return 0;
}
