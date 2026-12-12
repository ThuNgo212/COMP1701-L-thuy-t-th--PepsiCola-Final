#pragma once
#include <vector>
using namespace std;

class Canh {
private:
    int den;
    double trongSo;
public:
    Canh(int d = 0, double w = 0);
    Canh(const Canh& c);

    friend class Dijkstra;
    friend class DoThi;
};

// Một cạnh dùng để xuất dữ liệu ra bên ngoài (bản đồ).
struct CanhXuat {
    int u;
    int v;
    double trongSo;
};

//Lớp DoThi: danh sách kề, đỉnh đánh số 0..n-1
class DoThi {
private:
    int _soDinh;
    bool _coHuong;
    vector<vector<Canh> > _dsKe;

    bool hopLe(int u) const;
public:
    DoThi(int n = 0, bool coHuong = false);
    DoThi(const DoThi& g);

    bool themCanh(int u, int v, double trongSo);
    bool coCanh(int u, int v) const;
    int soDinh() const;
    const vector<Canh>& layKe(int u) const;
    // Liệt kê toàn bộ cạnh (đồ thị vô hướng: mỗi cạnh chỉ trả về 1 lần, u < v).
    vector<CanhXuat> danhSachCanh() const;
};
