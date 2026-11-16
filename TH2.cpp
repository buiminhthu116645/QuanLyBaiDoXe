#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
#include <cstdlib>
#include <ctime>
using namespace std;

class Xe {
private:
    int maXe;
    string loaiXe;
    int gioVao;
    int thoiGianDo;
    double phiDoXe;
    bool dangChiemCho;
public:
    Xe();
    Xe(int ma, const string& loai, int gio, int thoiLuong);
    Xe(int ma, const string& loai, int gio, int thoiLuong, double phi, bool trangThai);
    
    int layMaXe() const;
    string layLoaiXe() const;
    int layGioVao() const;
    int layThoiGianDo() const;
    double layPhiDoXe() const;
    bool layDangChiemCho() const;
    
    void ganMaXe(int ma);
    void ganLoaiXe(const string& loai);
    void ganGioVao(int gio);
    void ganThoiLuongDo(int thoiLuong);
    void ganPhiDoXe(double phi);
    void ganDangChiemCho(bool trangThai);
    
    static string chuanHoaLoaiXe(const string& loai);
    static bool laLoaiXeHopLe(const string& loai);
    void tinhPhiDoXe();
    void hienThi() const;
};

class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    static const int MAX_VEHICLES = 3;
    Xe vehicles[MAX_VEHICLES];
    int currentVehicleCount;

public:
    bai_xe();
    bai_xe(int ma, char kt);

    int lay_ma() const;
    char lay_kich_thuoc() const;
    void gan_ma(int ma);
    void gan_kich_thuoc(char kt);

    int lay_suc_chua() const;
    int lay_so_xe() const;

    bool isFull() const;
    bool addVehicle(const Xe& v);
    bool removeVehicle(int vID);
    int findVehicleIndex(int vID) const;
    void displayLotInfo() const;

    void hien_thi_tong_quan() const;
    int hien_thi_theo_loai(const string& loai) const;
    bool co_loai(const string& loai, int& dem, double& tong) const;
};

class SystemInterface {
private:
    static const int MAX_LOTS = 10;
    bai_xe parkingLots[MAX_LOTS];
    int currentLotCount;

    int nhapSoNguyen(const string& thongBao);
    int timViTriBai(int ma) const;

    void taoBai();
    void themXe();
    void xoaBai();
    void layXeRa();
    void hienThiTatCaBai();
    void hienThiXeTrongBai();
    void lietKeTheoLoai();

    void inTrungBinhHeThong(const string& loai);
    void inTrungBinhTrongBai(const bai_xe& bai, const string& loai);
    void inBaoCaoBai(const bai_xe& bai);
    void xemBaoCao();

public:
    SystemInterface();
    void runMenu();
    bool isParkIDExists(int pID) const;
    bool isVehicleIDExists(int vID) const;
    int generateRandomID();
};

Xe::Xe() {
    maXe = 0;
    loaiXe = "";
    gioVao = 0;
    thoiGianDo = 1;
    phiDoXe = 0;
    dangChiemCho = false;
}

Xe::Xe(int ma, const string& loai, int gio, int thoiLuong) {
    maXe = ma;
    loaiXe = chuanHoaLoaiXe(loai);
    gioVao = gio;
    thoiGianDo = thoiLuong;
    phiDoXe = 0;
    dangChiemCho = false;
    tinhPhiDoXe();
}

Xe::Xe(int ma, const string& loai, int gio, int thoiLuong, double phi, bool trangThai) {
    maXe = ma;
    loaiXe = chuanHoaLoaiXe(loai);
    gioVao = gio;
    thoiGianDo = thoiLuong;
    phiDoXe = phi;
    dangChiemCho = trangThai;
}

int Xe::layMaXe() const { return maXe; }
string Xe::layLoaiXe() const { return loaiXe; }
int Xe::layGioVao() const { return gioVao; }
int Xe::layThoiGianDo() const { return thoiGianDo; }
double Xe::layPhiDoXe() const { return phiDoXe; }
bool Xe::layDangChiemCho() const { return dangChiemCho; }

void Xe::ganMaXe(int ma) { maXe = ma; }

void Xe::ganLoaiXe(const string& loai) {
    string loaiChuan = chuanHoaLoaiXe(loai);
    if (loaiChuan != "") {
        loaiXe = loaiChuan;
    }
}

void Xe::ganGioVao(int gio) {
    if (gio >= 0 && gio <= 23) {
        gioVao = gio;
    }
}

void Xe::ganThoiLuongDo(int thoiLuong) {
    if (thoiLuong >= 1 && thoiLuong <= 23) {
        thoiGianDo = thoiLuong;
    }
}

void Xe::ganPhiDoXe(double phi) { phiDoXe = phi; }
void Xe::ganDangChiemCho(bool trangThai) { dangChiemCho = trangThai; }

string Xe::chuanHoaLoaiXe(const string& loai) {
    string chuThuong = "";
    for (int i = 0; i < (int)loai.length(); i++) {
        chuThuong += (char)tolower(loai[i]);
    }
    if (chuThuong == "car") return "Car";
    if (chuThuong == "motorcycle") return "Motorcycle";
    if (chuThuong == "bicycle") return "Bicycle";
    return "";
}

bool Xe::laLoaiXeHopLe(const string& loai) {
    return chuanHoaLoaiXe(loai) != "";
}

void Xe::tinhPhiDoXe() {
    double donGia = 0;
    if (loaiXe == "Car") donGia = 6.0;
    else if (loaiXe == "Motorcycle") donGia = 4.0;
    else if (loaiXe == "Bicycle") donGia = 2.0;

    bool gioCaoDiem = false;
    if (gioVao >= 6 && gioVao < 10) gioCaoDiem = true;
    if (gioVao >= 15 && gioVao < 19) gioCaoDiem = true;

    double tong = 0;
    for (int gio = 1; gio <= thoiGianDo; gio++) {
        if (gio <= 2) {
            if (gioCaoDiem) tong += donGia * 1.30;
            else tong += donGia * 0.95;
        } else {
            tong += donGia * 0.90;
        }
    }
    phiDoXe = tong;
}

void Xe::hienThi() const {
    cout << "  - Ma xe: " << maXe
         << " | Loai: " << loaiXe
         << " | Gio vao: " << gioVao << "h"
         << " | Thoi gian do: " << thoiGianDo << " gio"
         << " | Phi: " << fixed << setprecision(2) << phiDoXe << endl;
}

bai_xe::bai_xe() {
    ma_bai = 0;
    kich_thuoc = 'S';
    currentVehicleCount = 0;
}

bai_xe::bai_xe(int ma, char kt) {
    ma_bai = ma;
    kich_thuoc = kt;
    currentVehicleCount = 0;
}

int bai_xe::lay_ma() const { return ma_bai; }
char bai_xe::lay_kich_thuoc() const { return kich_thuoc; }
void bai_xe::gan_ma(int ma) { ma_bai = ma; }

void bai_xe::gan_kich_thuoc(char kt) {
    if (kt == 'S' || kt == 'M' || kt == 'L') {
        kich_thuoc = kt;
    }
}

int bai_xe::lay_suc_chua() const {
    if (kich_thuoc == 'S') return 1;
    if (kich_thuoc == 'M') return 2;
    return 3;
}

int bai_xe::lay_so_xe() const {
    return currentVehicleCount;
}

bool bai_xe::isFull() const {
    return currentVehicleCount >= lay_suc_chua();
}

bool bai_xe::addVehicle(const Xe& v) {
    if (isFull()) {
        return false;
    }
    vehicles[currentVehicleCount] = v;
    vehicles[currentVehicleCount].ganDangChiemCho(true);
    currentVehicleCount++;
    return true;
}

int bai_xe::findVehicleIndex(int vID) const {
    for (int i = 0; i < currentVehicleCount; i++) {
        if (vehicles[i].layMaXe() == vID) {
            return i;
        }
    }
    return -1;
}

bool bai_xe::removeVehicle(int vID) {
    int index = findVehicleIndex(vID);
    if (index == -1) {
        return false;
    }
    for (int i = index; i < currentVehicleCount - 1; i++) {
        vehicles[i] = vehicles[i + 1];
    }
    vehicles[currentVehicleCount - 1] = Xe();
    currentVehicleCount--;
    return true;
}

void bai_xe::displayLotInfo() const {
    cout << "Bai do ID: " << ma_bai << " | Kich thuoc: " << kich_thuoc
         << " | Xe: " << currentVehicleCount << "/" << lay_suc_chua() << endl;
    if (currentVehicleCount == 0) {
        cout << "  (Bai do dang trong)" << endl;
    }
    for (int i = 0; i < currentVehicleCount; i++) {
        vehicles[i].hienThi();
    }
}

void bai_xe::hien_thi_tong_quan() const {
    cout << "Bai ID: " << ma_bai << " | Kich thuoc: " << kich_thuoc
         << " | So xe: " << currentVehicleCount << "/" << lay_suc_chua() << endl;
}

int bai_xe::hien_thi_theo_loai(const string& loai) const {
    int dem = 0;
    for (int i = 0; i < currentVehicleCount; i++) {
        if (vehicles[i].layLoaiXe() == loai) {
            cout << "Bai do " << ma_bai << ":" << endl;
            vehicles[i].hienThi();
            dem++;
        }
    }
    return dem;
}

bool bai_xe::co_loai(const string& loai, int& dem, double& tong) const {
    bool thay = false;
    for (int i = 0; i < currentVehicleCount; i++) {
        if (vehicles[i].layLoaiXe() == loai) {
            dem++;
            tong += vehicles[i].layPhiDoXe();
            thay = true;
        }
    }
    return thay;
}

SystemInterface::SystemInterface() {
    currentLotCount = 0;
}

int SystemInterface::nhapSoNguyen(const string& thongBao) {
    int x;
    cout << thongBao;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Nhap sai! Vui long nhap lai: ";
    }
    return x;
}

int SystemInterface::timViTriBai(int ma) const {
    for (int i = 0; i < currentLotCount; i++) {
        if (parkingLots[i].lay_ma() == ma) {
            return i;
        }
    }
    return -1;
}

bool SystemInterface::isParkIDExists(int pID) const {
    return timViTriBai(pID) != -1;
}

bool SystemInterface::isVehicleIDExists(int vID) const {
    for (int i = 0; i < currentLotCount; i++) {
        if (parkingLots[i].findVehicleIndex(vID) != -1) {
            return true;
        }
    }
    return false;
}

int SystemInterface::generateRandomID() {
    return rand() % 9000 + 1000;
}

void SystemInterface::taoBai() {
    if (currentLotCount >= MAX_LOTS) {
        cout << "Da du " << MAX_LOTS << " bai do, khong the tao them!" << endl;
        return;
    }
    int ma = nhapSoNguyen("Nhap ma bai: ");
    if (ma <= 0) {
        cout << "Ma bai phai la so duong!" << endl;
        return;
    }
    if (isParkIDExists(ma)) {
        int maMoi;
        do {
            maMoi = generateRandomID();
        } while (isParkIDExists(maMoi));
        cout << "Canh bao: Ma bai " << ma << " da ton tai! Tu dong gan ma ngau nhien: " << maMoi << endl;
        ma = maMoi;
    }

    char kichThuoc;
    cout << "Nhap kich thuoc (S/M/L): ";
    cin >> kichThuoc;
    kichThuoc = (char)toupper(kichThuoc);
    if (kichThuoc != 'S' && kichThuoc != 'M' && kichThuoc != 'L') {
        cout << "Kich thuoc khong hop le!" << endl;
        return;
    }

    parkingLots[currentLotCount] = bai_xe(ma, kichThuoc);
    currentLotCount++;
    cout << "Tao bai do thanh cong!" << endl;
}

void SystemInterface::themXe() {
    if (currentLotCount == 0) {
        cout << "Chua co bai do nao, hay tao bai do truoc!" << endl;
        return;
    }

    int viTriBaiTrong = -1;
    for (int i = 0; i < currentLotCount; i++) {
        if (!parkingLots[i].isFull()) {
            viTriBaiTrong = i;
            break;
        }
    }
    if (viTriBaiTrong == -1) {
        cout << "Canh bao: Tat ca bai do hien co deu da day!" << endl;
        return;
    }

    int ma = nhapSoNguyen("Nhap ma xe: ");
    if (ma <= 0) {
        cout << "Ma xe phai la so duong!" << endl;
        return;
    }
    if (isVehicleIDExists(ma)) {
        int maMoi;
        do {
            maMoi = generateRandomID();
        } while (isVehicleIDExists(maMoi));
        cout << "Canh bao: Ma xe " << ma << " da ton tai! Tu dong gan ma ngau nhien: " << maMoi << endl;
        ma = maMoi;
    }

    string loai;
    cout << "Nhap loai xe (Car/Motorcycle/Bicycle): ";
    cin >> loai;
    if (!Xe::laLoaiXeHopLe(loai)) {
        cout << "Loai xe khong hop le!" << endl;
        return;
    }
    string loaiChuan = Xe::chuanHoaLoaiXe(loai);

    int gioVao = nhapSoNguyen("Nhap gio vao (0-23): ");
    if (gioVao < 0 || gioVao > 23) {
        cout << "Gio vao khong hop le!" << endl;
        return;
    }
    int thoiGian = nhapSoNguyen("Nhap so gio do (1-23): ");
    if (thoiGian < 1 || thoiGian > 23) {
        cout << "So gio do khong hop le!" << endl;
        return;
    }
    if (gioVao + thoiGian > 24) {
        cout << "Xe phai ra khoi bai trong cung ngay!" << endl;
        return;
    }

    Xe xe(ma, loaiChuan, gioVao, thoiGian);
    parkingLots[viTriBaiTrong].addVehicle(xe);

    cout << "Da xep xe vao bai " << parkingLots[viTriBaiTrong].lay_ma() << endl;
    cout << "Phi do xe: " << fixed << setprecision(2) << xe.layPhiDoXe() << endl;
}

void SystemInterface::xoaBai() {
    if (currentLotCount == 0) {
        cout << "Chua co bai do nao!" << endl;
        return;
    }
    int ma = nhapSoNguyen("Nhap ma bai can xoa: ");
    int viTri = timViTriBai(ma);
    if (viTri == -1) {
        cout << "Khong tim thay bai do!" << endl;
        return;
    }

    for (int i = viTri; i < currentLotCount - 1; i++) {
        parkingLots[i] = parkingLots[i + 1];
    }
    parkingLots[currentLotCount - 1] = bai_xe();
    currentLotCount--;

    cout << "Da xoa bai do (cac xe trong bai cung bi xoa)." << endl;
}

void SystemInterface::layXeRa() {
    if (currentLotCount == 0) {
        cout << "Chua co bai do nao!" << endl;
        return;
    }
    int ma = nhapSoNguyen("Nhap ma xe can lay ra: ");
    bool thanhCong = false;

    for (int i = 0; i < currentLotCount; i++) {
        if (parkingLots[i].removeVehicle(ma)) {
            thanhCong = true;
            break;
        }
    }

    if (thanhCong) cout << "Da lay xe ra khoi bai!" << endl;
    else cout << "Khong tim thay xe!" << endl;
}

void SystemInterface::hienThiTatCaBai() {
    if (currentLotCount == 0) {
        cout << "Chua co bai do nao!" << endl;
        return;
    }
    for (int i = 0; i < currentLotCount; i++) {
        parkingLots[i].hien_thi_tong_quan();
    }
}

void SystemInterface::hienThiXeTrongBai() {
    if (currentLotCount == 0) {
        cout << "Chua co bai do nao!" << endl;
        return;
    }
    int ma = nhapSoNguyen("Nhap ma bai: ");
    int viTri = timViTriBai(ma);
    if (viTri != -1) {
        parkingLots[viTri].displayLotInfo();
    } else {
        cout << "Khong tim thay bai do!" << endl;
    }
}

void SystemInterface::lietKeTheoLoai() {
    if (currentLotCount == 0) {
        cout << "Chua co bai do nao!" << endl;
        return;
    }
    string loai;
    cout << "Nhap loai xe (Car/Motorcycle/Bicycle): ";
    cin >> loai;
    if (!Xe::laLoaiXeHopLe(loai)) {
        cout << "Loai xe khong hop le!" << endl;
        return;
    }
    string loaiChuan = Xe::chuanHoaLoaiXe(loai);

    int dem = 0;
    for (int i = 0; i < currentLotCount; i++) {
        dem += parkingLots[i].hien_thi_theo_loai(loaiChuan);
    }

    if (dem == 0) cout << "Khong co xe loai " << loaiChuan << " nao." << endl;
}

void SystemInterface::inTrungBinhHeThong(const string& loai) {
    int dem = 0;
    double tong = 0;
    for (int i = 0; i < currentLotCount; i++) {
        parkingLots[i].co_loai(loai, dem, tong);
    }

    cout << loai << ": ";
    if (dem == 0) cout << "khong co xe" << endl;
    else cout << fixed << setprecision(2) << tong / dem << " (" << dem << " xe)" << endl;
}

void SystemInterface::inTrungBinhTrongBai(const bai_xe& bai, const string& loai) {
    int dem = 0;
    double tong = 0;
    cout << "  " << loai << ": ";
    if (bai.co_loai(loai, dem, tong)) {
        cout << fixed << setprecision(2) << tong / dem << " (" << dem << " xe)" << endl;
    } else {
        cout << "khong co xe" << endl;
    }
}

void SystemInterface::inBaoCaoBai(const bai_xe& bai) {
    cout << "Bai do " << bai.lay_ma() << ":" << endl;
    inTrungBinhTrongBai(bai, "Car");
    inTrungBinhTrongBai(bai, "Motorcycle");
    inTrungBinhTrongBai(bai, "Bicycle");
}

void SystemInterface::xemBaoCao() {
    if (currentLotCount == 0) {
        cout << "Chua co bai do nao!" << endl;
        return;
    }
    cout << "--- Phi trung binh toan he thong ---" << endl;
    inTrungBinhHeThong("Car");
    inTrungBinhHeThong("Motorcycle");
    inTrungBinhHeThong("Bicycle");

    cout << "--- Chi tiet theo tung bai ---" << endl;
    for (int i = 0; i < currentLotCount; i++) {
        inBaoCaoBai(parkingLots[i]);
    }
}

void SystemInterface::runMenu() {
    int luaChon;
    do {
        cout << "\n===== QUAN LY BAI DO XE =====" << endl;
        cout << "1. Tao bai do xe moi" << endl;
        cout << "2. Them xe vao bai do" << endl;
        cout << "3. Xoa mot bai do xe" << endl;
        cout << "4. Lay xe ra khoi bai do" << endl;
        cout << "5. Hien thi danh sach tat ca cac bai do" << endl;
        cout << "6. Hien thi danh sach xe theo bai cu the" << endl;
        cout << "7. Liet ke xe theo loai phuong tien" << endl;
        cout << "8. Xem bao cao phi do xe trung binh" << endl;
        cout << "9. Thoat chuong trinh" << endl;
        luaChon = nhapSoNguyen("Chon chuc nang: ");

        switch (luaChon) {
            case 1: taoBai(); break;
            case 2: themXe(); break;
            case 3: xoaBai(); break;
            case 4: layXeRa(); break;
            case 5: hienThiTatCaBai(); break;
            case 6: hienThiXeTrongBai(); break;
            case 7: lietKeTheoLoai(); break;
            case 8: xemBaoCao(); break;
            case 9: cout << "Tam biet!" << endl; break;
            default: cout << "Lua chon khong hop le!" << endl;
        }
    } while (luaChon != 9);
}

int main() {
    srand((unsigned int)time(0));
    SystemInterface heThong;
    heThong.runMenu();
    return 0;
}