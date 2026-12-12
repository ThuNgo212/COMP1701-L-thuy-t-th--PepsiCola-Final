#include "Dijkstra.h"
#include <queue>
#include <algorithm>
using namespace std;

const double Dijkstra::VO_CUC = numeric_limits<double>::infinity();

bool KetQuaDijkstra::coDuong(int v) const {
    return v >= 0 && v < (int)khoangCach.size() && khoangCach[v] != Dijkstra::VO_CUC;
}

vector<int> KetQuaDijkstra::truyVet(int v) const {
    vector<int> duong;
    if (!coDuong(v)) return duong;
    for (int x = v; x != -1; x = truoc[x]) duong.push_back(x);
    reverse(duong.begin(), duong.end());
    return duong;
}

KetQuaDijkstra Dijkstra::chay(const DoThi& g, int nguon) {
    int n = g.soDinh();
    KetQuaDijkstra kq;
    kq.nguon = nguon;
    kq.khoangCach.assign(n, VO_CUC);
    kq.truoc.assign(n, -1);
    if (nguon < 0 || nguon >= n) return kq;

    typedef pair<double, int> P; // (khoảng cách, đỉnh)
    priority_queue<P, vector<P>, greater<P> > pq;
    kq.khoangCach[nguon] = 0;
    pq.push(P(0.0, nguon));

    while (!pq.empty()) {
        P top = pq.top();
        pq.pop();
        double d = top.first;
        int u = top.second;
        if (d > kq.khoangCach[u]) continue; // bản ghi cũ, bỏ qua

        const vector<Canh>& ke = g.layKe(u);
        for (size_t i = 0; i < ke.size(); i++) {
            int v = ke[i].den;
            double nd = d + ke[i].trongSo;
            if (nd < kq.khoangCach[v]) {
                kq.khoangCach[v] = nd;
                kq.truoc[v] = u;
                pq.push(P(nd, v));
            }
        }
    }
    return kq;
}

vector<int> Dijkstra::duongDiNganNhat(const DoThi& g, int s, int t, double& tongKhoangCach) {
    KetQuaDijkstra kq = chay(g, s);
    if (!kq.coDuong(t)) {
        tongKhoangCach = VO_CUC;
        return vector<int>();
    }
    tongKhoangCach = kq.khoangCach[t];
    return kq.truyVet(t);
}
