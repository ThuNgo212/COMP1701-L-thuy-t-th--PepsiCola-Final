#pragma once
#include <vector>
#include <limits>
#include "DoThi.h"
using namespace std;
// Kết quả chạy Dijkstra từ một đỉnh nguồn.
struct KetQuaDijkstra {
    int nguon = -1;
    vector<double> khoangCach; // khoangCach[v]: độ dài đường ngắn nhất nguon -> v
    vector<int> truoc;         // truoc[v]: đỉnh đứng trước v trên đường ngắn nhất (-1 nếu không có)

    bool coDuong(int v) const;
    // Truy vết đường đi nguon -> v (rỗng nếu không có đường).
    vector<int> truyVet(int v) const;
};

class Dijkstra {
public:
    static const double VO_CUC;

    // Dijkstra dùng priority_queue, độ phức tạp O((V + E) log V).
    static KetQuaDijkstra chay(const DoThi& g, int nguon);

    // Tiện ích: đường ngắn nhất giữa 2 đỉnh. Trả về rỗng nếu không có đường.
    static vector<int> duongDiNganNhat(const DoThi& g, int s, int t, double& tongKhoangCach);
};
