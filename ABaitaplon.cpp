#include <iostream>
#include <string>
using namespace std;

const int MAX_LOP = 100;
const int MAX_SINHVIEN = 1000;

class QuanLy {
public:
    virtual void hienThi() const = 0;
    virtual void themMoi() = 0;
    virtual void xoa() = 0;
    virtual void capNhat() = 0;
    virtual ~QuanLy() {}
};

class LopHoc {
private:
    string maLop;
    string tenLop;
    string chuyenNganh;
    string phanLoai;

public:
    LopHoc() {}

    LopHoc(string ma, string ten, string cn, string pl) {
        maLop = ma;
        tenLop = ten;
        chuyenNganh = cn;
        phanLoai = pl;
    }

    string getMaLop() const {
        return maLop;
    }

    void setTenLop(string ten) {
        tenLop = ten;
    }

    void setChuyenNganh(string cn) {
        chuyenNganh = cn;
    }

    void setPhanLoai(string pl) {
        phanLoai = pl;
    }

    void hienThiThongTin() const {
        cout << "Ma lop: " << maLop << endl;
        cout << "Ten lop: " << tenLop << endl;
        cout << "Chuyen nganh: " << chuyenNganh << endl;
        cout << "Phan loai: " << phanLoai << endl;
        cout << "------------------------" << endl;
    }
};

class SinhVien {
private:
    string maSV;
    string tenSV;
    string ngaySinh;
    string email;
    string soDT;
    string maLop;

public:
    SinhVien() {}

    SinhVien(string ma, string ten, string ns, string em, string sdt, string ml) {
        maSV = ma;
        tenSV = ten;
        ngaySinh = ns;
        email = em;
        soDT = sdt;
        maLop = ml;
    }

    string getMaSV() const {
        return maSV;
    }

    string getMaLop() const {
        return maLop;
    }

    void setTenSV(string ten) {
        tenSV = ten;
    }

    void setNgaySinh(string ns) {
        ngaySinh = ns;
    }

    void setEmail(string em) {
        email = em;
    }

    void setSoDT(string sdt) {
        soDT = sdt;
    }

    void setMaLop(string ml) {
        maLop = ml;
    }

    void hienThiThongTin() const {
        cout << "Ma SV: " << maSV << endl;
        cout << "Ten SV: " << tenSV << endl;
        cout << "Ngay sinh: " << ngaySinh << endl;
        cout << "Email: " << email << endl;
        cout << "So DT: " << soDT << endl;
        cout << "Ma lop: " << maLop << endl;
        cout << "------------------------" << endl;
    }
};

class QuanLyLopHoc : public QuanLy {
private:
    LopHoc ds[MAX_LOP];
    int soLuong = 0;

public:
    void hienThi() const override {
        if (soLuong == 0) {
            cout << "Danh sach lop rong\n";
            return;
        }
        for (int i = 0; i < soLuong; i++) {
            ds[i].hienThiThongTin();
        }
    }

    void themMoi() override {
        if (soLuong >= MAX_LOP) return;

        string ma, ten, cn, pl;

        cout << "Nhap ma lop: ";
        getline(cin, ma);

        for (int i = 0; i < soLuong; i++) {
            if (ds[i].getMaLop() == ma) {
                cout << "Ma lop da ton tai\n";
                return;
            }
        }

        cout << "Nhap ten lop: ";
        getline(cin, ten);
        cout << "Nhap chuyen nganh: ";
        getline(cin, cn);
        cout << "Nhap phan loai: ";
        getline(cin, pl);

        ds[soLuong++] = LopHoc(ma, ten, cn, pl);
    }

    void xoa() override {}
    void capNhat() override {}

    LopHoc* timLopTheoMa(string ma) {
        for (int i = 0; i < soLuong; i++) {
            if (ds[i].getMaLop() == ma)
                return &ds[i];
        }
        return nullptr;
    }
};

class QuanLySinhVien : public QuanLy {
private:
    SinhVien ds[MAX_SINHVIEN];
    int soLuong = 0;
    QuanLyLopHoc* qlLop;

public:
    QuanLySinhVien(QuanLyLopHoc* ql) {
        qlLop = ql;
    }

    void hienThi() const override {
        if (soLuong == 0) {
            cout << "Danh sach sinh vien rong\n";
            return;
        }
        for (int i = 0; i < soLuong; i++) {
            ds[i].hienThiThongTin();
        }
    }

    void themMoi() override {
        string ma, ten, ns, em, sdt, ml;

        cout << "Nhap ma SV: ";
        getline(cin, ma);
        cout << "Nhap ten SV: ";
        getline(cin, ten);
        cout << "Nhap ngay sinh: ";
        getline(cin, ns);
        cout << "Nhap email: ";
        getline(cin, em);
        cout << "Nhap so DT: ";
        getline(cin, sdt);
        cout << "Nhap ma lop: ";
        getline(cin, ml);

        if (qlLop->timLopTheoMa(ml) == nullptr) {
            cout << "Lop khong ton tai\n";
            return;
        }

        ds[soLuong++] = SinhVien(ma, ten, ns, em, sdt, ml);
    }

    void xoa() override {}
    void capNhat() override {}
};

int main() {
    QuanLyLopHoc qlLop;
    QuanLySinhVien qlSV(&qlLop);

    int chon;
    do {
        cout << "\n======== MENU ========";
        cout << "\n1. Quan ly lop hoc";
        cout << "\n2. Quan ly sinh vien";
        cout << "\n0. Thoat";
        cout << "\n======================";
        cout << "\nChon: ";
        cin >> chon;
        cin.ignore();

        if (chon == 1) {
            qlLop.themMoi();
            qlLop.hienThi();
        }
        else if (chon == 2) {
            qlSV.themMoi();
            qlSV.hienThi();
        }

    } while (chon != 0);

    return 0;
}