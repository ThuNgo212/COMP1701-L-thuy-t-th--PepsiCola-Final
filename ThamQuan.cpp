#include "ThamQuan.h"
#include "Dijkstra.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <iomanip>
using namespace std;

// Escape chuỗi để đưa vào JavaScript/JSON.
static string thoatJS(const string& s) {
    string r;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == '"') r += "\\\"";
        else if (c == '\\') r += "\\\\";
        else if (c == '\n') r += "\\n";
        else if (c == '\r') continue;
        else if (c < 0x20) r += ' ';
        else r += (char)c;
    }
    return r;
}

ThamQuan::ThamQuan(const DoThi& g, const vector<DiaDiem>& ds) : g_(g), ds_(ds) {}

LoTrinh ThamQuan::loi(const string& msg) {
    LoTrinh lt;
    lt.hopLe = false;
    lt.thongBao = msg;
    return lt;
}

bool ThamQuan::chiSoHopLe(int v) const {
    return v >= 0 && v < g_.soDinh() && v < (int)ds_.size();
}

bool ThamQuan::chuanHoa(int batDau, const vector<int>& canGhe, vector<int>& ketQua) const {
    ketQua.clear();
    for (size_t i = 0; i < canGhe.size(); i++) {
        int v = canGhe[i];
        if (!chiSoHopLe(v)) return false;
        if (v == batDau) continue;
        if (find(ketQua.begin(), ketQua.end(), v) == ketQua.end()) ketQua.push_back(v);
    }
    return true;
}

// Ghép các đoạn ngắn nhất giữa các điểm liên tiếp trong thuTu.
LoTrinh ThamQuan::ghepLoTrinh(const vector<int>& thuTu) const {
    LoTrinh lt;
    lt.thuTuGhe = thuTu;
    lt.tongKhoangCach = 0;
    for (size_t i = 0; i + 1 < thuTu.size(); i++) {
        KetQuaDijkstra kq = Dijkstra::chay(g_, thuTu[i]);
        if (!kq.coDuong(thuTu[i + 1]))
            return loi("Khong co duong di giua " + ds_[thuTu[i]].getTenDiaDiem() + " va " + ds_[thuTu[i + 1]].getTenDiaDiem());
        vector<int> doan = kq.truyVet(thuTu[i + 1]);
        // Bỏ đỉnh đầu của đoạn (trừ đoạn đầu tiên) để không bị lặp.
        size_t bd = lt.duongDi.empty() ? 0 : 1;
        for (size_t j = bd; j < doan.size(); j++) lt.duongDi.push_back(doan[j]);
        lt.tongKhoangCach += kq.khoangCach[thuTu[i + 1]];
    }
    if (thuTu.size() == 1) lt.duongDi.push_back(thuTu[0]);
    lt.hopLe = true;
    return lt;
}

LoTrinh ThamQuan::timDuongDi(int batDau, int ketThuc) const {
    if (!chiSoHopLe(batDau) || !chiSoHopLe(ketThuc)) return loi("Dia diem khong hop le.");
    vector<int> thuTu;
    thuTu.push_back(batDau);
    thuTu.push_back(ketThuc);
    return ghepLoTrinh(thuTu);
}

LoTrinh ThamQuan::thamQuanThamLam(int batDau, const vector<int>& canGhe, bool quayVe) const {
    if (!chiSoHopLe(batDau)) return loi("Diem xuat phat khong hop le.");
    vector<int> conLai;
    if (!chuanHoa(batDau, canGhe, conLai)) return loi("Danh sach dia diem co chi so khong hop le.");

    vector<int> thuTu;
    thuTu.push_back(batDau);
    int hienTai = batDau;

    while (!conLai.empty()) {
        KetQuaDijkstra kq = Dijkstra::chay(g_, hienTai);
        int viTri = -1;
        double tot = Dijkstra::VO_CUC;
        for (size_t i = 0; i < conLai.size(); i++) {
            if (kq.coDuong(conLai[i]) && kq.khoangCach[conLai[i]] < tot) {
                tot = kq.khoangCach[conLai[i]];
                viTri = (int)i;
            }
        }
        if (viTri == -1) return loi("Mot so dia diem khong the den duoc tu " + ds_[hienTai].getTenDiaDiem());
        hienTai = conLai[viTri];
        thuTu.push_back(hienTai);
        conLai.erase(conLai.begin() + viTri);
    }
    if (quayVe && thuTu.size() > 1) thuTu.push_back(batDau);
    return ghepLoTrinh(thuTu);
}

LoTrinh ThamQuan::thamQuanToiUu(int batDau, const vector<int>& canGhe, bool quayVe) const {
    if (!chiSoHopLe(batDau)) return loi("Diem xuat phat khong hop le.");
    vector<int> dich;
    if (!chuanHoa(batDau, canGhe, dich)) return loi("Danh sach dia diem co chi so khong hop le.");
    int k = (int)dich.size();
    if (k == 0) return ghepLoTrinh(vector<int>(1, batDau));
    if (k > TOI_DA_TOI_UU) return loi("Qua nhieu dia diem de tim thu tu toi uu (toi da 15). Hay dung che do tham lam.");

    // Ma trận khoảng cách ngắn nhất giữa các điểm quan tâm: nút 0 = xuất phát, 1..k = điểm cần ghé.
    vector<int> nut;
    nut.push_back(batDau);
    nut.insert(nut.end(), dich.begin(), dich.end());
    int m = k + 1;
    vector<vector<double> > d(m, vector<double>(m, Dijkstra::VO_CUC));
    for (int i = 0; i < m; i++) {
        KetQuaDijkstra kq = Dijkstra::chay(g_, nut[i]);
        for (int j = 0; j < m; j++) d[i][j] = kq.khoangCach[nut[j]];
    }
    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++)
            if (i != j && d[i][j] == Dijkstra::VO_CUC) return loi("Co dia diem khong the den duoc, khong the lap lo trinh.");

    // Held-Karp: dp[mask][i] = chi phí nhỏ nhất xuất phát từ 0, đã ghé tập mask, đang đứng ở điểm i (i thuộc 1..k).
    int tong = 1 << k;
    vector<vector<double> > dp(tong, vector<double>(k, Dijkstra::VO_CUC));
    vector<vector<int> > cha(tong, vector<int>(k, -1));
    for (int i = 0; i < k; i++) dp[1 << i][i] = d[0][i + 1];

    for (int mask = 1; mask < tong; mask++) {
        for (int i = 0; i < k; i++) {
            if (!(mask & (1 << i)) || dp[mask][i] == Dijkstra::VO_CUC) continue;
            for (int j = 0; j < k; j++) {
                if (mask & (1 << j)) continue;
                int nm = mask | (1 << j);
                double nd = dp[mask][i] + d[i + 1][j + 1];
                if (nd < dp[nm][j]) {
                    dp[nm][j] = nd;
                    cha[nm][j] = i;
                }
            }
        }
    }

    int full = tong - 1;
    int cuoi = -1;
    double tot = Dijkstra::VO_CUC;
    for (int i = 0; i < k; i++) {
        double c = dp[full][i] + (quayVe ? d[i + 1][0] : 0.0);
        if (c < tot) { tot = c; cuoi = i; }
    }

    // Truy vết thứ tự ghé tối ưu.
    vector<int> thuTuNgich;
    int mask = full, cur = cuoi;
    while (cur != -1) {
        thuTuNgich.push_back(nut[cur + 1]);
        int p = cha[mask][cur];
        mask ^= (1 << cur);
        cur = p;
    }
    reverse(thuTuNgich.begin(), thuTuNgich.end());

    vector<int> thuTu;
    thuTu.push_back(batDau);
    thuTu.insert(thuTu.end(), thuTuNgich.begin(), thuTuNgich.end());
    if (quayVe) thuTu.push_back(batDau);
    return ghepLoTrinh(thuTu);
}

void ThamQuan::inLoTrinh(const LoTrinh& lt) const {
    if (!lt.hopLe) {
        cout << "[Loi] " << lt.thongBao << endl;
        return;
    }
    cout << "Thu tu tham quan: ";
    for (size_t i = 0; i < lt.thuTuGhe.size(); i++) {
        cout << ds_[lt.thuTuGhe[i]].getTenDiaDiem();
        if (i + 1 < lt.thuTuGhe.size()) cout << " -> ";
    }
    cout << "\nLo trinh chi tiet: ";
    for (size_t i = 0; i < lt.duongDi.size(); i++) {
        cout << ds_[lt.duongDi[i]].getTenDiaDiem();
        if (i + 1 < lt.duongDi.size()) cout << " -> ";
    }
    cout << "\nTong quang duong: " << lt.tongKhoangCach << endl;
}

bool ThamQuan::xuatDuLieuJS(const string& tenFile) const {
    ofstream f(tenFile.c_str());
    if (!f.is_open()) {
        cout << "[Loi] Khong ghi duoc file " << tenFile << endl;
        return false;
    }
    f << "// File tu dong sinh boi chuong trinh C++ - khong sua tay.\n";
    f << "var DU_LIEU = {\n  \"diaDiem\": [\n";
    for (size_t i = 0; i < ds_.size(); i++) {
        const DiaDiem& d = ds_[i];
        f << "    {\"ma\": \"" << thoatJS(d.getMaDiaDiem()) << "\""
          << ", \"ten\": \"" << thoatJS(d.getTenDiaDiem()) << "\""
          << ", \"diaChi\": \"" << thoatJS(d.getDiaChi()) << "\""
          << ", \"moTa\": \"" << thoatJS(d.getMoTa()) << "\""
          << ", \"lat\": " << fixed << setprecision(6) << d.getViDo()
          << ", \"lng\": " << d.getKinhDo()
          << ", \"gioMoCua\": \"" << thoatJS(d.getGioMoCua()) << "\"}"
          << (i + 1 < ds_.size() ? "," : "") << "\n";
    }
    f << "  ],\n  \"duong\": [\n";
    vector<CanhXuat> canh = g_.danhSachCanh();
    for (size_t i = 0; i < canh.size(); i++) {
        f << "    [" << canh[i].u << ", " << canh[i].v << ", "
          << fixed << setprecision(4) << canh[i].trongSo << "]"
          << (i + 1 < canh.size() ? "," : "") << "\n";
    }
    f << "  ]\n};\n";
    return true;
}

bool ThamQuan::xuatLoTrinhJS(const LoTrinh& lt, const string& cheDo, const string& tenFile) const {
    ofstream f(tenFile.c_str());
    if (!f.is_open()) {
        cout << "[Loi] Khong ghi duoc file " << tenFile << endl;
        return false;
    }
    f << "// File tu dong sinh boi chuong trinh C++ - khong sua tay.\n";
    f << "var LO_TRINH = {\n";
    f << "  \"hopLe\": " << (lt.hopLe ? "true" : "false") << ",\n";
    f << "  \"thongBao\": \"" << thoatJS(lt.thongBao) << "\",\n";
    f << "  \"cheDo\": \"" << thoatJS(cheDo) << "\",\n";
    f << "  \"thuTuGhe\": [";
    for (size_t i = 0; i < lt.thuTuGhe.size(); i++) f << (i ? ", " : "") << lt.thuTuGhe[i];
    f << "],\n  \"duongDi\": [";
    for (size_t i = 0; i < lt.duongDi.size(); i++) f << (i ? ", " : "") << lt.duongDi[i];
    f << "],\n  \"tongKhoangCach\": " << fixed << setprecision(4) << lt.tongKhoangCach << "\n};\n";
    return true;
}
