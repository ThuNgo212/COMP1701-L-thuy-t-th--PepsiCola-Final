
#include "DiaDiem.h"
#include <fstream>
#include <sstream>
#include <iomanip>

// ================= CONSTRUCTOR =================

DiaDiem::DiaDiem() {
    maDiaDiem = "";
    tenDiaDiem = "";
    diaChi = "";
    moTa = "";
    viDo = 0;
    kinhDo = 0;
    gioMoCua = "";
}

DiaDiem::DiaDiem(string ma, string ten, string dc,
                 string mota, double vd, double kd,
                 string gio) {
    maDiaDiem = ma;
    tenDiaDiem = ten;
    diaChi = dc;
    moTa = mota;
    viDo = vd;
    kinhDo = kd;
    gioMoCua = gio;
}

// ================= GETTER =================

string DiaDiem::getMaDiaDiem() const {
    return maDiaDiem;
}

string DiaDiem::getTenDiaDiem() const {
    return tenDiaDiem;
}

string DiaDiem::getDiaChi() const {
    return diaChi;
}

string DiaDiem::getMoTa() const {
    return moTa;
}

double DiaDiem::getViDo() const {
    return viDo;
}

double DiaDiem::getKinhDo() const {
    return kinhDo;
}

string DiaDiem::getGioMoCua() const {
    return gioMoCua;
}

// ================= SETTER =================

void DiaDiem::setMaDiaDiem(string ma) {
    maDiaDiem = ma;
}

void DiaDiem::setTenDiaDiem(string ten) {
    tenDiaDiem = ten;
}

void DiaDiem::setDiaChi(string dc) {
    diaChi = dc;
}

void DiaDiem::setMoTa(string mota) {
    moTa = mota;
}

void DiaDiem::setViDo(double vd) {
    viDo = vd;
}

void DiaDiem::setKinhDo(double kd) {
    kinhDo = kd;
}

void DiaDiem::setGioMoCua(string gio) {
    gioMoCua = gio;
}

// ================= HIEN THI =================

void DiaDiem::hienThi() const {
    cout << "\nMa dia diem: " << maDiaDiem;
    cout << "\nTen: " << tenDiaDiem;
    cout << "\nDia chi: " << diaChi;
    cout << "\nMo ta: " << moTa;
    cout << "\nVi do: " << viDo;
    cout << "\nKinh do: " << kinhDo;
    cout << "\nGio mo cua: " << gioMoCua;
    cout << "\n--------------------------------";
}

// ================= KHOI TAO FILE =================

void DiaDiem::khoiTaoFile() {
    ifstream kiemTra("dia_diem.txt");

    // File da ton tai thi khong ghi de
    if (kiemTra.good()) {
        kiemTra.close();
        return;
    }

    kiemTra.close();

    // Tao file va nap du lieu ban dau
    ofstream file("dia_diem.txt");

    if (!file.is_open()) {
        cout << "Khong the tao file dia_diem.txt!";
        return;
    }

    file << fixed << setprecision(6);

    file <<
    "DD01|Dinh Doc Lap|135 Nam Ky Khoi Nghia, TP. Ho Chi Minh|Chua cap nhat|10.776900|106.695300|Tham khao gio mo cua chinh thuc\n"

    "DD02|Nha tho Duc Ba|1 Cong xa Paris, TP. Ho Chi Minh|Chua cap nhat|10.779800|106.699000|Tham khao gio mo cua chinh thuc\n"

    "DD03|Buu dien Thanh pho|2 Cong xa Paris, TP. Ho Chi Minh|Chua cap nhat|10.779900|106.699800|Tham khao gio mo cua chinh thuc\n"

    "DD04|Pho di bo Nguyen Hue|Duong Nguyen Hue, TP. Ho Chi Minh|Chua cap nhat|10.774500|106.703500|Ca ngay\n"

    "DD05|Cho Ben Thanh|Duong Le Loi, TP. Ho Chi Minh|Chua cap nhat|10.772500|106.698000|Tham khao gio mo cua chinh thuc\n"

    "DD06|Bao tang Chung tich Chien tranh|28 Vo Van Tan, TP. Ho Chi Minh|Chua cap nhat|10.779400|106.692200|Tham khao gio mo cua chinh thuc\n"

    "DD07|Nha hat Thanh pho|7 Cong truong Lam Son, TP. Ho Chi Minh|Chua cap nhat|10.776700|106.703000|Tham khao gio mo cua chinh thuc\n"

    "DD08|Toa nha Bitexco|2 Hai Trieu, TP. Ho Chi Minh|Chua cap nhat|10.771700|106.704400|Tham khao gio mo cua chinh thuc\n"

    "DD09|Thao Cam Vien Sai Gon|2 Nguyen Binh Khiem, TP. Ho Chi Minh|Chua cap nhat|10.787500|106.705000|Tham khao gio mo cua chinh thuc\n"

    "DD10|Ben Nha Rong|1 Nguyen Tat Thanh, TP. Ho Chi Minh|Chua cap nhat|10.768100|106.706800|Tham khao gio mo cua chinh thuc\n"

    "DD11|Chua Ngoc Hoang|73 Mai Thi Luu, TP. Ho Chi Minh|Chua cap nhat|10.791900|106.698500|Tham khao gio mo cua chinh thuc\n"

    "DD12|Landmark 81|720A Dien Bien Phu, TP. Ho Chi Minh|Chua cap nhat|10.795000|106.721800|Tham khao gio mo cua chinh thuc\n";

    file.close();
}

// ================= DOC FILE =================

vector<DiaDiem> DiaDiem::docFile() {
    khoiTaoFile();

    vector<DiaDiem> ds;
    ifstream file("dia_diem.txt");

    string dong;
    bool dongDau = true;

    while (getline(file, dong)) {
        // Bo ky tu BOM (neu file luu UTF-8 co BOM) va '\r' (file xuong dong kieu Windows)
        if (dongDau && dong.size() >= 3 && dong.compare(0, 3, "\xEF\xBB\xBF") == 0)
            dong.erase(0, 3);
        dongDau = false;
        if (!dong.empty() && dong[dong.size() - 1] == '\r')
            dong.erase(dong.size() - 1);
        if (dong.empty()) continue;

        // Tach cac truong theo dau '|' (cho phep truong rong, vi du dia chi hoac gio mo cua)
        vector<string> f;
        string cur;
        for (size_t i = 0; i < dong.size(); i++) {
            if (dong[i] == '|') {
                f.push_back(cur);
                cur.clear();
            } else {
                cur += dong[i];
            }
        }
        f.push_back(cur);

        if (f.size() < 6) continue; // thieu du lieu bat buoc (ma, ten, dia chi, mo ta, vi do, kinh do)

        try {
            double viDo = stod(f[4]);
            double kinhDo = stod(f[5]);
            string gio = (f.size() >= 7) ? f[6] : "";

            ds.push_back(DiaDiem(f[0], f[1], f[2], f[3], viDo, kinhDo, gio));
        }
        catch (...) {
            continue;
        }
    }

    file.close();
    return ds;
}

// ================= GHI FILE =================

void DiaDiem::ghiFile(const vector<DiaDiem>& ds) {
    ofstream file("dia_diem.txt");

    if (!file.is_open()) {
        cout << "Khong the ghi file!";
        return;
    }

    file << fixed << setprecision(6);

    for (size_t i = 0; i < ds.size(); i++) {
        file << ds[i].maDiaDiem << "|"
             << ds[i].tenDiaDiem << "|"
             << ds[i].diaChi << "|"
             << ds[i].moTa << "|"
             << ds[i].viDo << "|"
             << ds[i].kinhDo << "|"
             << ds[i].gioMoCua << "\n";
    }

    file.close();
}

// ================= THEM DIA DIEM =================

bool DiaDiem::themDiaDiem(
    vector<DiaDiem>& ds,
    const DiaDiem& dd
) {
    for (size_t i = 0; i < ds.size(); i++) {
        if (ds[i].maDiaDiem == dd.maDiaDiem) {
            cout << "\nMa dia diem da ton tai!";
            return false;
        }
    }

    ds.push_back(dd);
    ghiFile(ds);

    cout << "\nThem dia diem thanh cong!";
    return true;
}

// ================= CAP NHAT DIA DIEM =================

bool DiaDiem::capNhatDiaDiem(
    vector<DiaDiem>& ds,
    const DiaDiem& dd
) {
    for (size_t i = 0; i < ds.size(); i++) {
        if (ds[i].getMaDiaDiem() == dd.getMaDiaDiem()) {
            ds[i] = dd;

            ghiFile(ds);

            cout << "\nCap nhat dia diem thanh cong!";
            return true;
        }
    }

    cout << "\nKhong tim thay ma dia diem!";
    return false;
}

// ================= XOA DIA DIEM =================

bool DiaDiem::xoaDiaDiem(
    vector<DiaDiem>& ds,
    string ma
) {
    for (size_t i = 0; i < ds.size(); i++) {
        if (ds[i].maDiaDiem == ma) {
            ds.erase(ds.begin() + i);

            ghiFile(ds);

            cout << "\nXoa dia diem thanh cong!";
            return true;
        }
    }

    cout << "\nKhong tim thay dia diem!";
    return false;
}

// ================= HIEN THI DANH SACH =================

void DiaDiem::hienThiDanhSach(
    const vector<DiaDiem>& ds
) {
    if (ds.empty()) {
        cout << "\nDanh sach dia diem rong!";
        return;
    }

    for (size_t i = 0; i < ds.size(); i++) {
        cout << "\nDia diem thu " << i + 1;
        ds[i].hienThi();
    }
}
