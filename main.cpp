
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cstdlib>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#endif

#include "DiaDiem.h"
#include "DoThi.h"
#include "Dijkstra.h"
#include "ThamQuan.h"

using namespace std;

#ifdef _WIN32

const int PORT = 8080;
const string FILE_DUONG = "duong_di.txt";

struct DuongDi {
    string a;
    string b;
    double km;
};

// Đọc dữ liệu đường nối
vector<DuongDi> docDuongDi() {
    vector<DuongDi> ds;
    ifstream file(FILE_DUONG);

    string a, b;
    double km;

    while (file >> a >> b >> km) {
        ds.push_back({a, b, km});
    }

    return ds;
}

// Ghi dữ liệu đường nối
void ghiDuongDi(const vector<DuongDi>& ds) {
    ofstream file(FILE_DUONG);

    for (const auto& d : ds) {
        file << d.a << " " << d.b << " " << d.km << "\n";
    }
}

// Kiểm tra mã địa điểm
bool tonTaiID(const vector<DiaDiem>& ds, const string& id) {
    for (const auto& d : ds) {
        if (d.getMaDiaDiem() == id)
            return true;
    }
    return false;
}

// Giải mã dữ liệu URL
string urlDecode(const string& s) {
    string result;

    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '+') {
            result += ' ';
        }
        else if (s[i] == '%' && i + 2 < s.size()) {
            string hex = s.substr(i + 1, 2);
            result += (char)strtol(hex.c_str(), nullptr, 16);
            i += 2;
        }
        else {
            result += s[i];
        }
    }

    return result;
}

// Tách dữ liệu key=value
map<string, string> tachDuLieu(const string& body) {
    map<string, string> data;
    stringstream ss(body);
    string item;

    while (getline(ss, item, '&')) {
        size_t pos = item.find('=');

        if (pos != string::npos) {
            string key = urlDecode(item.substr(0, pos));
            string value = urlDecode(item.substr(pos + 1));
            data[key] = value;
        }
    }

    return data;
}

// Escape JSON
string jsonEscape(const string& s) {
    string result;

    for (char c : s) {
        if (c == '"') result += "\\\"";
        else if (c == '\\') result += "\\\\";
        else if (c == '\n') result += "\\n";
        else if (c == '\r') result += "\\r";
        else result += c;
    }

    return result;
}

// Tạo JSON địa điểm
string taoJSONDiaDiem(const vector<DiaDiem>& ds) {
    stringstream json;
    json << "{\"diaDiem\":[";

    for (int i = 0; i < (int)ds.size(); i++) {
        if (i > 0) json << ",";

        json << "{";
        json << "\"ma\":\"" << jsonEscape(ds[i].getMaDiaDiem()) << "\",";
        json << "\"ten\":\"" << jsonEscape(ds[i].getTenDiaDiem()) << "\",";
        json << "\"diaChi\":\"" << jsonEscape(ds[i].getDiaChi()) << "\",";
        json << "\"moTa\":\"" << jsonEscape(ds[i].getMoTa()) << "\",";
        json << "\"viDo\":" << ds[i].getViDo() << ",";
        json << "\"kinhDo\":" << ds[i].getKinhDo();
        json << "}";
    }

    json << "]}";
    return json.str();
}

// Tạo JSON đường nối
string taoJSONDuong(const vector<DuongDi>& ds) {
    stringstream json;
    json << "{\"duong\":[";

    for (int i = 0; i < (int)ds.size(); i++) {
        if (i > 0) json << ",";

        json << "{";
        json << "\"a\":\"" << ds[i].a << "\",";
        json << "\"b\":\"" << ds[i].b << "\",";
        json << "\"km\":" << ds[i].km;
        json << "}";
    }

    json << "]}";
    return json.str();
}

void guiPhanHoi(SOCKET client, const string& noiDung,
                const string& contentType = "application/json; charset=utf-8",
                const string& status = "200 OK") {

    string header =
        "HTTP/1.1 " + status + "\r\n"
        "Content-Type: " + contentType + "\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, PUT, DELETE, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "Content-Length: " + to_string(noiDung.size()) + "\r\n"
        "Connection: close\r\n\r\n";

    string response = header + noiDung;
    send(client, response.c_str(), (int)response.size(), 0);
}

string phanHoi(bool thanhCong, const string& thongBao) {
    return string("{\"thanhCong\":") +
        (thanhCong ? "true" : "false") +
        ",\"thongBao\":\"" + jsonEscape(thongBao) + "\"}";
}

// Tạo mã địa điểm mới
string taoMaMoi(const vector<DiaDiem>& ds) {
    int maxID = 0;

    for (const auto& d : ds) {
        string ma = d.getMaDiaDiem();

        if (ma.size() > 2 && ma.substr(0, 2) == "DD") {
            try {
                maxID = max(maxID, stoi(ma.substr(2)));
            }
            catch (...) {}
        }
    }

    stringstream ss;
    ss << "DD";
    ss.width(2);
    ss.fill('0');
    ss << maxID + 1;

    return ss.str();
}

// Xử lý API
string xuLyAPI(
    const string& method,
    const string& path,
    const string& body,
    vector<DiaDiem>& ds
) {
    map<string, string> data = tachDuLieu(body);

    // Lấy danh sách địa điểm
    if (method == "GET" && path == "/api/locations") {
        return taoJSONDiaDiem(ds);
    }

    // Lấy danh sách đường
    if (method == "GET" && path == "/api/roads") {
        return taoJSONDuong(docDuongDi());
    }

    // Thêm địa điểm
    if (method == "POST" && path == "/api/locations") {
        if (data["ten"].empty() || data["diaChi"].empty() ||
            data["viDo"].empty() || data["kinhDo"].empty()) {
            return phanHoi(false, "Vui long nhap day du thong tin");
        }

        try {
            string ma = taoMaMoi(ds);

            DiaDiem d(
                ma,
                data["ten"],
                data["diaChi"],
                data["moTa"],
                stod(data["viDo"]),
                stod(data["kinhDo"]),
                data["gioMoCua"]
            );

            DiaDiem::themDiaDiem(ds, d);

            return phanHoi(true, "Them dia diem thanh cong");
        }
        catch (...) {
            return phanHoi(false, "Du lieu khong hop le");
        }
    }

    // Sửa địa điểm
    if (method == "PUT" && path == "/api/locations") {
        if (!tonTaiID(ds, data["ma"])) {
            return phanHoi(false, "Khong tim thay dia diem");
        }

        try {
            DiaDiem d(
                data["ma"],
                data["ten"],
                data["diaChi"],
                data["moTa"],
                stod(data["viDo"]),
                stod(data["kinhDo"]),
                data["gioMoCua"]
            );

            DiaDiem::capNhatDiaDiem(ds, d);

            return phanHoi(true, "Cap nhat dia diem thanh cong");
        }
        catch (...) {
            return phanHoi(false, "Du lieu khong hop le");
        }
    }

    // Xóa địa điểm
    if (method == "DELETE" && path == "/api/locations") {
        string ma = data["ma"];

        if (!tonTaiID(ds, ma)) {
            return phanHoi(false, "Khong tim thay dia diem");
        }

        DiaDiem::xoaDiaDiem(ds, ma);

        // Xóa các đường nối liên quan
        vector<DuongDi> duong = docDuongDi();

        duong.erase(
            remove_if(duong.begin(), duong.end(),
                [&](const DuongDi& d) {
                    return d.a == ma || d.b == ma;
                }),
            duong.end()
        );

        ghiDuongDi(duong);

        return phanHoi(true, "Xoa dia diem thanh cong");
    }

    // Tạo đường nối
    if (method == "POST" && path == "/api/roads") {
        string a = data["a"];
        string b = data["b"];

        if (a == b || !tonTaiID(ds, a) || !tonTaiID(ds, b)) {
            return phanHoi(false, "Dia diem khong hop le");
        }

        try {
            double km = stod(data["km"]);

            if (km <= 0)
                return phanHoi(false, "Khoang cach phai lon hon 0");

            vector<DuongDi> duong = docDuongDi();

            for (const auto& d : duong) {
                if ((d.a == a && d.b == b) ||
                    (d.a == b && d.b == a)) {
                    return phanHoi(false, "Duong noi da ton tai");
                }
            }

            duong.push_back({a, b, km});
            ghiDuongDi(duong);

            return phanHoi(true, "Tao duong noi thanh cong");
        }
        catch (...) {
            return phanHoi(false, "Khoang cach khong hop le");
        }
    }

    return phanHoi(false, "API khong ton tai");
}

// Đọc Maps.html
string docHTML() {
    ifstream file("Map.html", ios::binary);

    if (!file.is_open())
        return "";

    stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

// Chạy HTTP Server
void chayServer(vector<DiaDiem>& ds) {
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Khong khoi dong duoc Winsock!\n";
        return;
    }

    SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (server == INVALID_SOCKET ||
        bind(server, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        cout << "Khong mo duoc cong " << PORT << "!\n";
        if (server != INVALID_SOCKET) closesocket(server);
        WSACleanup();
        return;
    }

    listen(server, SOMAXCONN);

    cout << "\nSERVER DANG CHAY: http://localhost:8080\n";

    while (true) {
        SOCKET client = accept(server, nullptr, nullptr);

        if (client == INVALID_SOCKET)
            continue;

        string request;
        char buffer[8192];

        int bytes;
        while ((bytes = recv(client, buffer, sizeof(buffer), 0)) > 0) {
            request.append(buffer, bytes);

            size_t headerEnd = request.find("\r\n\r\n");

            if (headerEnd != string::npos) {
                size_t contentLength = 0;
                size_t pos = request.find("Content-Length:");

                if (pos != string::npos) {
                    contentLength = stoul(
                        request.substr(pos + 15)
                    );
                }

                size_t bodyStart = headerEnd + 4;

                if (request.size() >= bodyStart + contentLength)
                    break;
            }
        }

        size_t headerEnd = request.find("\r\n\r\n");

        if (headerEnd == string::npos) {
            closesocket(client);
            continue;
        }

        string header = request.substr(0, headerEnd);
        string body = request.substr(headerEnd + 4);

        stringstream ss(header);
        string method, path, version;

        ss >> method >> path >> version;

        if (method == "OPTIONS") {
            guiPhanHoi(client, "");
        }
        else if (method == "GET" && path == "/") {
            string html = docHTML();

            if (html.empty())
                guiPhanHoi(client, "Khong tim thay Maps.html",
                           "text/plain", "404 Not Found");
            else
                guiPhanHoi(client, html, "text/html; charset=utf-8");
        }
        else {
            // Bỏ query string nếu có
            size_t queryPos = path.find('?');

            if (queryPos != string::npos)
                path = path.substr(0, queryPos);

            string result = xuLyAPI(method, path, body, ds);
            guiPhanHoi(client, result);
        }

        closesocket(client);
    }

    closesocket(server);
    WSACleanup();
}

void khoiTaoFileDuongDi(const vector<DiaDiem>& ds) {
    ifstream kiemTra("duong_di.txt");

    // Không ghi đè dữ liệu đường đã có
    if (kiemTra.good()) {
        kiemTra.close();
        return;
    }
    kiemTra.close();

    ofstream file("duong_di.txt");

    if (!file.is_open()) {
        cout << "Khong the tao file duong_di.txt!\n";
        return;
    }

    struct DuongDi {
        int a, b;
        double km;
    };

    const DuongDi duong[] = {
        {0, 1, 0.8}, {0, 5, 0.8}, {0, 4, 1.3},
        {1, 2, 0.1}, {1, 6, 1.0}, {1, 8, 1.9},
        {1, 10, 2.0}, {2, 3, 1.1}, {3, 4, 1.1},
        {3, 6, 0.3}, {3, 7, 0.5}, {4, 9, 2.3},
        {5, 10, 2.2}, {7, 9, 1.8}, {7, 11, 6.0},
        {8, 10, 1.2}, {8, 11, 3.9}
    };

    for (const auto& d : duong) {
        if (d.a < ds.size() && d.b < ds.size()) {
            file << ds[d.a].getMaDiaDiem() << " "
                 << ds[d.b].getMaDiaDiem() << " "
                 << d.km << "\n";
        }
    }

    file.close();
    cout << "Da tao file duong_di.txt!\n";
}

#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    vector<DiaDiem> ds = DiaDiem::docFile();
    khoiTaoFileDuongDi(ds);

    if (ds.empty()) {
        cout << "Khong co du lieu dia diem!\n";
        return 1;
    }
    

    chayServer(ds);
#else
    cout << "Server chi ho tro Windows.\n";
#endif

    return 0;
}
