#pragma once
#include <vector>
#include <string>
#include "DoThi.h"
#include "DiaDiem.h"
using namespace std;
// Lộ trình tham quan trả về cho giao diện (Console / map.html).
struct LoTrinh {
    bool hopLe = false;
    string thongBao;           // lý do nếu không hợp lệ
    vector<int> thuTuGhe;      // thứ tự các địa điểm cần ghé (gồm cả điểm xuất phát)
    vector<int> duongDi;       // toàn bộ đỉnh đi qua (gồm cả đỉnh trung gian)
    double tongKhoangCach = 0;
};

class ThamQuan {
public:
    // Chỉ số của địa điểm trong vector cũng chính là chỉ số đỉnh trong đồ thị.
    ThamQuan(const DoThi& g, const std::vector<DiaDiem>& ds);

    // Chức năng 1: đường đi ngắn nhất giữa 2 địa điểm.
    LoTrinh timDuongDi(int batDau, int ketThuc) const;

    // Chức năng 2: tham quan nhiều địa điểm, thứ tự chọn theo láng giềng gần nhất (nhanh, gần đúng).
    LoTrinh thamQuanThamLam(int batDau, const std::vector<int>& canGhe, bool quayVe = false) const;

    // Chức năng 3: tham quan nhiều địa điểm, thứ tự tối ưu (Held-Karp, tối đa 15 điểm cần ghé).
    LoTrinh thamQuanToiUu(int batDau, const std::vector<int>& canGhe, bool quayVe = false) const;

    // In lộ trình ra màn hình (tên địa điểm, tổng quãng đường).
    void inLoTrinh(const LoTrinh& lt) const;

    // Liên kết với Maps.html: ghi dữ liệu ra file .js để trang bản đồ đọc.
    // Ghi danh sách địa điểm + đường đi (biến DU_LIEU).
    bool xuatDuLieuJS(const string& tenFile = "du_lieu.js") const;
    // Ghi lộ trình vừa tính (biến LO_TRINH). cheDo: mô tả chế độ để hiện trên bản đồ.
    bool xuatLoTrinhJS(const LoTrinh& lt, const string& cheDo,
                       const string& tenFile = "lo_trinh.js") const;

    static const int TOI_DA_TOI_UU = 15;

private:
    const DoThi& g_;
    const vector<DiaDiem>& ds_;

    bool chiSoHopLe(int v) const;
    // Lọc trùng, bỏ điểm xuất phát, bỏ chỉ số sai. Trả về false nếu có chỉ số sai.
    bool chuanHoa(int batDau, const std::vector<int>& canGhe, vector<int>& ketQua) const;
    // Ghép các đoạn đường ngắn nhất theo thứ tự ghé thành lộ trình đầy đủ.
    LoTrinh ghepLoTrinh(const vector<int>& thuTu) const;
    static LoTrinh loi(const string& msg);
};
