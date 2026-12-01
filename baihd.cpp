
#include<iostream>
#include<string>
using namespace std;

class NguoiBan {
    string hoten;
    int manguoiban;
    string diachi;
    int masothue;

public:
    NguoiBan();
    void Nhap();
    void in();
};

NguoiBan::NguoiBan() {
    hoten = "";
    manguoiban = 0;
    diachi = "";
    masothue = 0;
}

void NguoiBan::Nhap() {
    cout << "Nhap ho ten: ";
    getline(cin, hoten);
    cout << "Nhap ma nguoi ban: ";
    cin >> manguoiban;
    cin.ignore();
    cout << "Nhap dia chi: ";
    getline(cin, diachi);
    cout << "Nhap ma so thue: ";
    cin >> masothue;
    cin.ignore();
}

void NguoiBan::in() {
    cout << "Ho ten nguoi ban: " << hoten << endl;
    cout << "Ma nguoi ban: " << manguoiban << endl;
    cout << "Dia chi: " << diachi << endl;
    cout << "Ma so thue: " << masothue << endl;
}

class NguoiMua {
    string hoten;
    int manguoimua;
    string diachi;
    string sdt;

public:
    NguoiMua();
    void Nhap();
    void in();
};

NguoiMua::NguoiMua() {
    hoten = "";
    manguoimua = 0;
    diachi = "";
    sdt = "";
}

void NguoiMua::Nhap() {
    cout << "Nhap ho ten: ";
    getline(cin, hoten);
    cout << "Nhap ma nguoi mua: ";
    cin >> manguoimua;
    cin.ignore();
    cout << "Nhap dia chi: ";
    getline(cin, diachi);
    cout << "Nhap so dien thoai: ";
    getline(cin, sdt);
}

void NguoiMua::in() {
    cout << "Ho ten nguoi mua: " << hoten << endl;
    cout << "Ma nguoi mua: " << manguoimua << endl;
    cout << "Dia chi: " << diachi << endl;
    cout << "So dien thoai: " << sdt << endl;
}

class MatHang {
    string tenhang;
    int soluong;
    double dongia;
    string donvi;

public:
    MatHang();
    void Nhap();
    void in();

    double ThanhTien() {
        return soluong * dongia;
    }
};

MatHang::MatHang() {
    tenhang = "";
    soluong = 0;
    dongia = 0.0;
    donvi = "";
}

void MatHang::Nhap() {
    cout << "Nhap ten mat hang: ";
    getline(cin, tenhang);
    cout << "Nhap so luong: ";
    cin >> soluong;
    cout << "Nhap don gia: ";
    cin >> dongia;
    cin.ignore();
    cout << "Nhap don vi: ";
    getline(cin, donvi);
}

void MatHang::in() {
    cout << "Ten mat hang: " << tenhang << endl;
    cout << "So luong: " << soluong << endl;
    cout << "Don gia: " << dongia << endl;
    cout << "Don vi: " << donvi << endl;
    cout << "Thanh tien: " << ThanhTien() << endl;
}

class HoaDon {
    NguoiBan x;
    NguoiMua y;
    int soloaihang;
    MatHang *a;

public:
    HoaDon();
    void Nhap();
    void in();

    double TongTien() {
        double tong = 0;
        for (int i = 0; i < soloaihang; i++) {
            tong += a[i].ThanhTien();
        }
        return tong;
    }
};

HoaDon::HoaDon() {
    soloaihang = 0;
    a = NULL;
}

void HoaDon::Nhap() {
    cout << "Nhap thong tin nguoi ban:\n";
    x.Nhap();
    cout << "\nNhap thong tin nguoi mua:\n";
    y.Nhap();
    cout << "\nNhap so loai mat hang: ";
    cin >> soloaihang;
    cin.ignore();
    a = new MatHang[soloaihang];

    for (int i = 0; i < soloaihang; i++) {
        cout << "\nNhap mat hang thu " << i + 1 << ":\n";
        a[i].Nhap();
    }
}

void HoaDon::in() {
    cout << "\n========== HOA DON ==========\n";

    cout << "\nThong tin nguoi ban:\n";
    x.in();

    cout << "\nThong tin nguoi mua:\n";
    y.in();

    cout << "\nThong tin mat hang:\n";

    for (int i = 0; i < soloaihang; i++) {
        cout << "\nMat hang thu " << i + 1 << ":\n";
        a[i].in();
    }

    cout << "\n=============================\n";
    cout << "TONG TIEN HOA DON: " << TongTien() << endl;
}

int main() {
    HoaDon hd1;
    hd1.Nhap();
    hd1.in();

    return 0;
}
