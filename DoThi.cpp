#include "DoThi.h"

Canh::Canh(int d, double w) : den(d), trongSo(w) {}
Canh::Canh(const Canh& c) : den(c.den), trongSo(c.trongSo) {}

DoThi::DoThi(int n, bool coHuong) : _soDinh(n), _coHuong(coHuong) {
    if (_soDinh < 0) _soDinh = 0;
    _dsKe.assign(_soDinh, vector<Canh>());
}

DoThi::DoThi(const DoThi& g)
    : _soDinh(g._soDinh), _coHuong(g._coHuong), _dsKe(g._dsKe) {
}

bool DoThi::hopLe(int u) const { return u >= 0 && u < _soDinh; }

bool DoThi::themCanh(int u, int v, double trongSo) {
    if (!hopLe(u) || !hopLe(v)) return false;
    if (u == v || trongSo < 0) return false;
    if (coCanh(u, v)) return false;
    _dsKe[u].push_back(Canh(v, trongSo));
    if (!_coHuong)
        _dsKe[v].push_back(Canh(u, trongSo));
    return true;
}

bool DoThi::coCanh(int u, int v) const {
    if (!hopLe(u) || !hopLe(v)) return false;
    for (size_t i = 0; i < _dsKe[u].size(); i++)
        if (_dsKe[u][i].den == v) return true;
    return false;
}

int DoThi::soDinh() const { return _soDinh; }

const vector<Canh>& DoThi::layKe(int u) const {
    static const vector<Canh> rong;
    return hopLe(u) ? _dsKe[u] : rong;
}

vector<CanhXuat> DoThi::danhSachCanh() const {
    vector<CanhXuat> kq;
    for (int u = 0; u < _soDinh; u++) {
        for (size_t i = 0; i < _dsKe[u].size(); i++) {
            const Canh& c = _dsKe[u][i];
            if (!_coHuong && c.den < u) continue; // cạnh vô hướng đã có ở chiều ngược lại
            CanhXuat cx;
            cx.u = u;
            cx.v = c.den;
            cx.trongSo = c.trongSo;
            kq.push_back(cx);
        }
    }
    return kq;
}
