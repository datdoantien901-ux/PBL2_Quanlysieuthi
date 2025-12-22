#include"SIEUTHI.h"
void SieuThi<SanPham,100>::themSanPham() {
    SanPham sp;
    cout<<"Nhap ma san pham: "; cin>>sp.maSP;
    cout<<"Ma san pham "; cin>>sp.maSP;
    cin.ignore();
    cout<<"Ten san pham: ";cin.getline(sp.tenSP,100);
    cout<<"Loai san pham: ";cin.getline(sp.loai,50);
    cout<<"Gia san pham: ";cin>>sp.gia;
    cout<<"So luong san pham: ";cin>>sp.soLuong;
    them(sp);
}
void SieuThi<NhanVien,100>::themNhanVien() {
    NhanVien nv;
    cout<<"Nhap ma nhan vien: "; cin>>nv.maNV;
    cin.ignore();
    cout<<"Ten nhan vien: ";cin.getline(nv.tenNV,100);
    cout<<"Chuc vu: ";cin.getline(nv.chucVu,50);
    cout<<"Luong: ";cin>>nv.luong;
    them(nv);
}
void SieuThi<KhachHang,100>::themKhachHang() {
    KhachHang kh;
    cout<<"Nhap ma khach hang: "; cin>>kh.maKH;
    cin.ignore();
    cout<<"Ten khach hang: ";cin.getline(kh.tenKH,100);
    cout<<"The thanh vien (1-Co, 0-Khong): ";cin>>kh.theThanhVien;
    them(kh);
}
void SieuThi<SanPham,100>::xoaSanPham(SieuThi<SanPham,100>& ds){
    if(ds.rong()){
        cout<<"Danh sach san pham rong, khong the xoa!"<<endl;
        return;
    }
    cout<<"Nhap ma san pham can xoa: ";
    char ma[20];
    cin>>ma;
    ds.xoa(ds, ma, &SanPham::getMa);
    cout<<"Da xoa san pham co ma: "<<ma<<endl;
}
void SieuThi<NhanVien,100>::xoaNhanVien(SieuThi<NhanVien,100>& ds){
    if(ds.rong()){
        cout<<"Danh sach nhan vien rong, khong the xoa!"<<endl;
        return;
    }
    cout<<"Nhap ma nhan vien can xoa: ";
    char ma[20];
    cin>>ma;
    ds.xoa(ds, ma, &NhanVien::getMa);
    cout<<"Da xoa nhan vien co ma: "<<ma<<endl;
}
void SieuThi<KhachHang,100>::xoaKhachHang(SieuThi<KhachHang,100>& ds){
   if(ds.rong()){
        cout<<"Danh sach khach hang rong, khong the xoa!"<<endl;
        return;
    }
    cout<<"Nhap ma khach hang can xoa: ";
    char ma[20];
    cin>>ma;
    ds.xoa(ds, ma, &KhachHang::getMa);
    cout<<"Da xoa khach hang co ma: "<<ma<<endl;
}
void SieuThi<SanPham,100>::suaSanPham(SieuThi<SanPham,100>&ds){
    cout<<"Nhap ma san pham can sua: ";
    char ma[20];
    cin>>ma;
    Node<SanPham>* cur=ds.head;
    while(cur!=nullptr){
        if(cmpSanPham(cur->Data,ma)){
            cout<<"===Thong tin san pham hien tai==="<<endl;
            cout<<"Ma san pham: "<<cur->Data.maSP<<endl;
            cout<<"Ten san pham: "<<cur->Data.tenSP<<endl;
            cout<<"Loai san pham: "<<cur->Data.loai<<endl;
            cout<<"Gia san pham: "<<cur->Data.gia<<endl;
            cout<<"So luong san pham: "<<cur->Data.soLuong<<endl;
            int choice;
            SanPham spMoi;
            cout<<"===Nhap thong tin moi cho san pham==="<<endl;
            cout<<"Ma san pham: "; cin>>spMoi.maSP;
            cin.ignore();
            cout<<"Ten san pham: ";cin.getline(spMoi.tenSP,100);
            cout<<"Loai san pham: ";cin.getline(spMoi.loai,50);
            cout<<"Gia san pham: ";cin>>spMoi.gia;
            cout<<"So luong san pham: ";cin>>spMoi.soLuong;
            ds.sua(ma, spMoi, cmpSanPham);
            return;
        }
        cur=cur->pNext;
    }
    cout<<"Khong tim thay san pham co ma: "<<ma<<endl;
}
void SieuThi<NhanVien,100>::suaNhanVien(SieuThi<NhanVien,100>&ds){
    cout<<"Nhap ma nhan vien can sua: ";
    char ma[20];
    cin>>ma;
    Node<NhanVien>* cur=ds.head;
    while(cur!=nullptr){
        if(cmpNhanVien(cur->Data,ma)){
            cout<<"===Thong tin nhan vien hien tai==="<<endl;
            cout<<"Ma nhan vien: "<<cur->Data.maNV<<endl;
            cout<<"Ten nhan vien: "<<cur->Data.tenNV<<endl;
            cout<<"Chuc vu: "<<cur->Data.chucVu<<endl;
            cout<<"Luong: "<<cur->Data.luong<<endl;
            NhanVien nvMoi;
            cout<<"===Nhap thong tin moi cho nhan vien==="<<endl;
            cout<<"Ma nhan vien: "; cin>>nvMoi.maNV;
            cin.ignore();
            cout<<"Ten nhan vien: ";cin.getline(nvMoi.tenNV,100);
            cout<<"Chuc vu: ";cin.getline(nvMoi.chucVu,50);
            cout<<"Luong: ";cin>>nvMoi.luong;
            ds.sua(ma, nvMoi, cmpNhanVien);
            return;
        }
        cur=cur->pNext;
    }
    cout<<"Khong tim thay nhan vien co ma: "<<ma<<endl;
}
void SieuThi<KhachHang,100>::suaKhachHang(SieuThi<KhachHang,100>&ds){
    cout<<"Nhap ma khach hang can sua: ";
    char ma[20];
    cin>>ma;
    Node<KhachHang>* cur=ds.head;
    while(cur!=nullptr){
        if(cmpKhachHang(cur->Data,ma)){
            cout<<"===Thong tin khach hang hien tai==="<<endl;
            cout<<"Ma khach hang: "<<cur->Data.maKH<<endl;
            cout<<"Ten khach hang: "<<cur->Data.tenKH<<endl;
            cout<<"The thanh vien: "<<(cur->Data.theThanhVien ? "Co" : "Khong")<<endl;
            KhachHang khMoi;
            cout<<"===Nhap thong tin moi cho khach hang==="<<endl;
            cout<<"Ma khach hang: "; cin>>khMoi.maKH;
            cin.ignore();
            cout<<"Ten khach hang: ";cin.getline(khMoi.tenKH,100);
            cout<<"The thanh vien (1-Co, 0-Khong): ";cin>>khMoi.theThanhVien;
            ds.sua(ma, khMoi, cmpKhachHang);
            return;
        }
        cur=cur->pNext;
    }
    cout<<"Khong tim thay khach hang co ma: "<<ma<<endl;
}
void SieuThi::xuatSanPham(const SanPham& sp){
    cout<<"Ma san pham: "<<sp.maSP<<", Ten san pham: "<<sp.tenSP<<", Loai: "<<sp.loai
    <<", Gia: "<<sp.gia<<", So luong: "<<sp.soLuong
    <<", Ngay nhap: "<<sp.ngayNhap<<", Han su dung: "<<sp.hanSuDung<<endl;
}
void SieuThi::xuatNhanVien(const NhanVien& nv){
    cout<<"Ma nhan vien: "<<nv.maNV<<", Ten nhan vien: "<<nv.tenNV
    <<", Chuc vu: "<<nv.chucVu<<", Luong: "<<nv.luong<<endl;
}
void SieuThi::xuatKhachHang(const KhachHang& kh){
    cout<<"Ma khach hang: "<<kh.maKH<<", Ten khach hang: "<<kh.tenKH
    <<", The thanh vien: "<<(kh.theThanhVien ? "Co" : "Khong")<<endl;
}