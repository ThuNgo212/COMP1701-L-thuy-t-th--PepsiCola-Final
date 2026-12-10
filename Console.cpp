#include "Console.h"
#include <cstdlib>

Console::Console(const ThamQuan& tq, const vector<DiaDiem>& ds) : _tq(tq), _ds(ds) {}
Console::Console(const Console& c) : _tq(c._tq), _ds(c._ds) {}

void Console::hienThiMenu() const {
    cout << "\n===== CHƯƠNG TRÌNH THAM QUAN DU LỊCH =====\n";
    cout << "1. Xem danh sách địa điểm\n";
    cout << "2. Tìm đường ngắn nhất giữa 2 địa điểm\n";
    cout << "3. Lập lộ trình tham quan nhiều địa điểm\n";
    cout << "0. Thoát\n";
    cout << "==========================================\n";
}

int Console::docSoNguyen(const string& loiNhac, int tu, int den) const {
    int x;
    while (true) {
        cout << loiNhac;
        if (cin >> x && x >= tu && x <= den) {
            cin.ignore(10000, '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Giá trị không hợp lệ, nhập số từ " << tu << " đến " << den << ".\n";
    }
}

void Console::inDanhSach() const {
    for (size_t i = 0; i < _ds.size(); i++)
        cout << i + 1 << ". " << _ds[i].getTenDiaDiem() << "\n";
}

void Console::xuLyTimDuong() const {
    int n = (int)_ds.size();
    inDanhSach();
    int a = docSoNguyen("Chọn địa điểm xuất phát: ", 1, n) - 1;
    int b = docSoNguyen("Chọn địa điểm đến: ", 1, n) - 1;
    if (a == b) {
        cout << "Hai địa điểm trùng nhau.\n";
        return;
    }
    LoTrinh lt = _tq.timDuongDi(a, b);
    _tq.inLoTrinh(lt);
    if (_tq.xuatLoTrinhJS(lt, "Đường đi ngắn nhất giữa 2 địa điểm"))
        cout << "(Đã ghi lo_trinh.js - mở/tải lại Maps.html để xem trên bản đồ)\n";
}

void Console::xuLyThamQuan() const {
    int n = (int)_ds.size();
    if (n < 2) {
        cout << "Không đủ địa điểm để lập lộ trình.\n";
        return;
    }
    inDanhSach();
    int batDau = docSoNguyen("Chọn địa điểm xuất phát: ", 1, n) - 1;
    int soDiem = docSoNguyen("Số địa điểm muốn ghé: ", 1, n - 1);

    vector<int> canGhe;
    while ((int)canGhe.size() < soDiem) {
        int d = docSoNguyen("Điểm thứ " + to_string(canGhe.size() + 1) + ": ", 1, n) - 1;
        bool trung = (d == batDau);
        for (size_t i = 0; i < canGhe.size() && !trung; i++)
            if (canGhe[i] == d) trung = true;
        if (trung) {
            cout << "Địa điểm này đã được chọn, hãy chọn điểm khác.\n";
            continue;
        }
        canGhe.push_back(d); // lưu điểm hợp lệ
    }

    int cheDo = docSoNguyen("Chế độ (1: đi tới điểm gần nhất trước, 2: thứ tự tối ưu): ", 1, 2);
    int quayVe = docSoNguyen("Quay về điểm xuất phát? (1: có, 0: không): ", 0, 1);

    LoTrinh lt = (cheDo == 1)
        ? _tq.thamQuanThamLam(batDau, canGhe, quayVe == 1)
        : _tq.thamQuanToiUu(batDau, canGhe, quayVe == 1);
    _tq.inLoTrinh(lt);// in thứ tự, lộ trình chi tiết, tổng km
    string tenCheDo = (cheDo == 1) ? "Tham lam - đi tới điểm gần nhất trước"
                                   : "Thứ tự tối ưu (Held-Karp)";
    tenCheDo += (quayVe == 1) ? ", quay về điểm xuất phát" : ", không quay về";
    if (_tq.xuatLoTrinhJS(lt, tenCheDo))
        cout << "(Đã ghi lo_trinh.js - mở/tải lại Maps.html để xem trên bản đồ)\n";
}

void Console::chay() {
    int chon;
    do {
        hienThiMenu();
        chon = docSoNguyen("Chọn chức năng: ", 0, 3);
        switch (chon) {
        case 1: inDanhSach(); break;
        case 2: xuLyTimDuong(); break;
        case 3: xuLyThamQuan(); break;
        case 0: cout << "Tạm biệt!\n"; break;
        }
    } while (chon != 0);
}
