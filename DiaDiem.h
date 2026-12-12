
#pragma once

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class DiaDiem {
private:
    string maDiaDiem;
    string tenDiaDiem;
    string diaChi;
    string moTa;
    double viDo;
    double kinhDo;
    string gioMoCua;

public:
    // Constructor
    DiaDiem();
    DiaDiem(string ma, string ten, string dc,
            string mota, double vd, double kd,
            string gio);

    // Getter
    string getMaDiaDiem() const;
    string getTenDiaDiem() const;
    string getDiaChi() const;
    string getMoTa() const;
    double getViDo() const;
    double getKinhDo() const;
    string getGioMoCua() const;

    // Setter
    void setMaDiaDiem(string ma);
    void setTenDiaDiem(string ten);
    void setDiaChi(string dc);
    void setMoTa(string mota);
    void setViDo(double vd);
    void setKinhDo(double kd);
    void setGioMoCua(string gio);

    // Hien thi
    void hienThi() const;

    // Quan ly file
    static void khoiTaoFile();
    static vector<DiaDiem> docFile();
    static void ghiFile(const vector<DiaDiem>& ds);

    // Them, xoa dia diem
    static bool themDiaDiem(vector<DiaDiem>& ds,
                            const DiaDiem& dd);
                            
    static bool capNhatDiaDiem(vector<DiaDiem>& ds,
                            const DiaDiem& dd);

    static bool xoaDiaDiem(vector<DiaDiem>& ds,
                           string ma);

    static void hienThiDanhSach(
        const vector<DiaDiem>& ds);
};
