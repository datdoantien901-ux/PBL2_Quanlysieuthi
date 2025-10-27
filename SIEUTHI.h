#ifndef SIEUTHI_H
#define SIEUTHI_H
#include <iostream>
#include <cstring>
using namespace std;
const int MAX_SANPHAM=100;
const int MAX_NHANVIEN=100;
const int MAX_KHACHHANG=100;
class SanPham{
public:
    char maSP[20];
    char tenSP[50];
    char loai[30];
    double gia;
    int soLuong;
    char ngayNhap[15];
    char hanSuDung[15];
    const char* getMa() const { return maSP;}
};
class NhanVien{
public:
    char maNV[20];
    char tenNV[50];
    char chucVu[30];
    double luong;
    const char* getMa() const { return maNV;}
};
class KhachHang{
public:
    char maKH[20];
    char tenKH[50];
    bool theThanhVien;
    const char* getMa() const { return maKH;}
};
template<class T>
class Node{
    public:
    T Data;
    Node* pNext;
    Node* pPrev;
    Node(const T& d):Data(d),pNext(nullptr),pPrev(nullptr){}
};
template <class T, int MAX>
class SieuThi{
private:
    Node<T>* head;
    int soLuong;
    public:
    SieuThi(){
        head=nullptr;
        soLuong=0;
    }
    ~SieuThi(){
        Node<T> *cur=head;
        while(cur!=nullptr){
            Node<T> *temp=cur;
            cur=cur->pNext;
            delete temp;
        }
    }
    SieuThi(const SieuThi<T, MAX> &st){
        head=nullptr;
        soLuong=0;
        Node<T> *cur=st.head;
        while(cur!=nullptr){
            them(cur->Data);
            cur=cur->pNext;
        }
    }
    static SieuThi<SanPham, MAX_SANPHAM> dsSP;
    static SieuThi<NhanVien, MAX_NHANVIEN> dsNV;
    static SieuThi<KhachHang, MAX_KHACHHANG> dsKH;
    void them(const T& d){
        if(soLuong>=MAX){
            cout<<"Danh sach da day, khong the them!"<<endl;
            return;
        }
        Node<T>* newNode=new Node<T>(d);
        if(head==nullptr){
            head=newNode;
        }else{
            Node<T>* cur=head;
            while(cur->pNext!=nullptr){
                cur=cur->pNext;
            }
            cur->pNext=newNode;
            newNode->pPrev=cur;
        }
        soLuong++;
    }
    void xuatDanhSach(const char* title, void (*xuat)(const T&)){
        cout<<title<<endl;
        Node<T>* cur=head;
        while(cur!=nullptr){
            xuat(cur->Data);
            cur=cur->pNext;
        }
    }
    void xoa(SieuThi<T, MAX>& ds, const char* ma, const char* (T::*getMa)() const){
        Node<T>* cur=ds.head;
        while(cur!=nullptr){
            if(strcmp((cur->Data.*getMa)(), ma)==0){
                if(cur->pPrev!=nullptr){
                    cur->pPrev->pNext=cur->pNext;
                }else{
                    ds.head=cur->pNext;
                }
                if(cur->pNext!=nullptr){
                    cur->pNext->pPrev=cur->pPrev;
                }
                delete cur;
                ds.soLuong--;
                cout<<"Da xoa phan tu co ma: "<<ma<<endl;
                return;
            }
            cur=cur->pNext;
        }
        cout<<"Khong tim thay phan tu co ma: "<<ma<<endl;
    }
    void sua(const char* ma, const T& moi, bool (*cmp)(const T&, const char*)){
        Node<T>* cur=head;
        while(cur!=nullptr){
            if(cmp(cur->Data, ma)){
                cur->Data=moi;
                cout<<"Da sua phan tu co ma: "<<ma<<endl;
                return;
            }
            cur=cur->pNext;
        }
        cout<<"Khong tim thay phan tu co ma: "<<ma<<endl;
    }
    bool rong() const{
        return head==nullptr;
    }
    static bool cmpSanPham(const SanPham& sp, const char* ma){
        return strcmp(sp.maSP, ma)==0;
    }
    static bool cmpNhanVien(const NhanVien& nv, const char* ma){
        return strcmp(nv.maNV, ma)==0;
    }
    static bool cmpKhachHang(const KhachHang& kh, const char* ma){
        return strcmp(kh.maKH, ma)==0;
    }
    void themSanPham(){dsSP.them(sp);}
    void themNhanVien(){dsNV.them(nv);}
    void themKhachHang(){dsKH.them(KH);} ;
    void xuatDanhSachSanPham(const char* title,void (*xuat)(const T&)) { dsSP.xuatDanhSach("=== Danh sach san pham ===", xuatSanPham); }
    void xuatDanhSachNhanVien(const char* title,void (*xuat)(const T&)) { dsNV.xuatDanhSach("=== Danh sach nhan vien ===", xuatNhanVien); }
    void xuatDanhSachKhachHang(const char* title,void (*xuat)(const T&)) { dsKH.xuatDanhSach("=== Danh sach khach hang ===", xuatKhachHang); }
    void suaSanPham(SieuThi<SanPham,100>& ds) { dsSP.suaPhanTu(maSP, spMoi, cmpSanPham); }
    void suaNhanVien(SieuThi<NhanVien,100>& ds) { dsNV.suaPhanTu(maNV, nvMoi, cmpNhanVien); }
    void suaKhachHang(SieuThi<KhachHang,100>& ds) { dsKH.suaPhanTu(maKH, khMoi, cmpKhachHang); }
    void xoaSanPham(SieuThi<SanPham,100>& ds){ dsSP.xoa(dsSP, ma, &SanPham::getMa);}
    void xoaNhanVien(SieuThi<NhanVien,100>& ds){ dsNV.xoa(dsNV, ma, &NhanVien::getMa);};
    void xoaKhachHang(SieuThi<KhachHang,100>& ds){ dsKH.xoa(dsKH, ma, &KhachHang::getMa);};
};
#endif