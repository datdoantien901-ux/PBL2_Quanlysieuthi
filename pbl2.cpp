#include <iostream>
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
};
struct NodeSP{
    SanPham Data;
    NodeSP *pNext;
    NodeSP *pPrev;
};
class NhanVien{
public:
    char maNV[20];
    char tenNV[50];
    char chucVu[30];
    double luong;
};
struct NodeNV{
    NhanVien Data;
    NodeNV *pNext;
    NodeNV *pPrev;
};
class KhachHang{
public:
    char maKH[20];
    char tenKH[50];
    bool theThanhVien;
};
struct NodeKH{
    KhachHang Data;
    NodeKH *pNext;
    NodeKH *pPrev;
};
class SieuThi{
private:
    NodeSP *headSP;
    NodeNV *headNV;
    NodeKH *headKH;
    int soLuongSP;
    int soLuongNV;
    int soLuongKH;
    public:
    SieuThi(){
        headSP=nullptr;
        headNV=nullptr;
        headKH=nullptr;
        soLuongSP=0;
        soLuongNV=0;
        soLuongKH=0;
    }
    ~SieuThi(){
        NodeSP *curSP=headSP;
        while(curSP!=nullptr){
            NodeSP *nextSP=curSP->pNext;
            delete curSP;
            curSP=nextSP;
        }
        NodeNV *curNV=headNV;
        while(curNV!=nullptr){
            NodeNV *nextNV=curNV->pNext;
            delete curNV;
            curNV=nextNV;
        }
        NodeKH *curKH=headKH;
        while(curKH!=nullptr){
            NodeKH *nextKH=curKH->pNext;
            delete curKH;
            curKH=nextKH;
        }
    }
    SieuThi(const SieuThi &st){
        headSP=nullptr;
        headNV=nullptr;
        headKH=nullptr;
        soLuongSP=0;
        soLuongNV=0;
        soLuongKH=0;
        NodeSP *curSP=st.headSP;
        while(curSP!=nullptr){
            themSanPham(curSP->Data);
            curSP=curSP->pNext;
        }
        NodeNV *curNV=st.headNV;
        while(curNV!=nullptr){
            themNhanVien(curNV->Data);
            curNV=curNV->pNext;
        }
        NodeKH *curKH=st.headKH;
        while(curKH!=nullptr){
            themKhachHang(curKH->Data);
            curKH=curKH->pNext;
        }
    }
    void themSanPham(const SanPham&);
    void themNhanVien(const NhanVien&);
    void themKhachHang(const KhachHang&);
};
void SieuThi::themSanPham(const SanPham &sp) {
    if (soLuongSP>=MAX_SANPHAM) {
        cout<<"Danh sach san pham da day!"<<endl;
        return;
    }
    NodeSP*newNode=new NodeSP;
    newNode->Data=sp;
    newNode->pNext=nullptr;
    newNode->pPrev=nullptr;
    if (headSP==nullptr){
        headSP =newNode;
    } else{
        NodeSP*curSP= headSP;
        while(curSP->pNext != nullptr){
            curSP =curSP->pNext;
        }
        curSP->pNext= newNode;
        newNode->pPrev= curSP;
    }
    soLuongSP++;
}
void SieuThi::themNhanVien(const NhanVien &nv) {
    if (soLuongNV >= MAX_NHANVIEN){
        cout<<"Danh sach nhan vien da day!"<<endl;
        return;
    }
    NodeNV*newNode= new NodeNV;
    newNode->Data= nv;
    newNode->pNext= nullptr;
    newNode->pPrev= nullptr;
    if (headNV== nullptr){
        headNV= newNode;
    }else{
        NodeNV*curNV= headNV;
        while(curNV->pNext != nullptr){
            curNV= curNV->pNext;
        }
        curNV->pNext= newNode;
        newNode->pPrev= curNV;
    }
    soLuongNV++;
}
void SieuThi::themKhachHang(const KhachHang &kh) {
    if(soLuongKH >= MAX_KHACHHANG){
        cout<<"Danh sach khach hang da day!"<<endl;
        return;
    }
    NodeKH* newNode= new NodeKH;
    newNode->Data= kh;
    newNode->pNext= nullptr;
    newNode->pPrev= nullptr;
    if(headKH == nullptr){
        headKH = newNode;
    }else{
        NodeKH*curKH= headKH;
        while(curKH->pNext != nullptr){
            curKH= curKH->pNext;
        }
        curKH->pNext= newNode;
        newNode->pPrev= curKH;
    }
    soLuongKH++;
}
void xoaSanPham(SieuThi &st,const char* maSP){
    NodeSP* curSP=st.headSP;
    while(curSP!=nullptr){
        if(strcmp(curSP->Data.maSP,maSP)==0){
            if(curSP->pPrev!=nullptr)
                curSP->pPrev->pNext=curSP->pNext;
            else
                st.headSP=curSP->pNext;
            if(curSP->pNext!=nullptr)
            curSP->pNext->pPrev=curSP->pPrev;
             delete curSP;
            return; 
        } curSP=curNV->pNext;
    }
}
void SieuThi::xoaNhanVien(const char* maNV){
    NodeNV* curNV=headNV;
    while(curNV!=nullptr){
        if(strcmp(curNV->Data.maNV,maNV)==0){
            if(curNV->pPrev!=nullptr)
                curNV->pPrev->pNext=curNV->pNext;
            else
                headNV=curNV->pNext;
            if(curNV->pNext!=nullptr)
                curNV->pNext->pPrev=curNV->pPrev;
            delete curNV;
            return;
        }
        curNV=curNV->pNext;
    }
}
void SieuThi::xoaKhachHang(const char* maKH){
    NodeKH* curKH=headKH;
    while(curKH!=nullptr){
        if(strcmp(curKH->Data.maKH,maKH)==0){
            if(curKH->pPrev!=nullptr)
                curKH->pPrev->pNext=curKH->pNext;
            else
                headKH=curKH->pNext;
            if(curKH->pNext!=nullptr)
                curKH->pNext->pPrev=curKH->pPrev;
            delete curKH;
            return;
        }
        curKH=curKH->pNext;
    }
}
void SieuThi::xuatDanhSachSanPham(){
    NodeSP* curSP=headSP;
    cout<<"Danh sach san pham:"<<endl;
    while(curSP!=nullptr){
        cout<<"Ma SP: "<<curSP->Data.maSP<<", Ten SP: "<<curSP->Data.tenSP<<", Loai: "<<curSP->Data.loai
        <<", Gia: "<<curSP->Data.gia<<", So luong: "<<curSP->Data.soLuong
        <<", Ngay nhap: "<<curSP->Data.ngayNhap<<", Han su dung: "<<curSP->Data.hanSuDung<<endl;
        curSP=curSP->pNext;
    }
}
void SieuThi::xuatDanhSachNhanVien(){
    NodeNV* curNV=headNV;
    cout<<"Danh sach nhan vien:"<<endl;
    while(curNV!=nullptr){
        cout<<"Ma NV: "<<curNV->Data.maNV<<", Ten NV: "<<curNV->Data.tenNV
        <<", Chuc vu: "<<curNV->Data.chucVu<<", Luong: "<<curNV->Data.luong<<endl;
        curNV=curNV->pNext;
    }
}
void SieuThi::xuatDanhSachKhachHang(){
    NodeKH* curKH=headKH;
    cout<<"Danh sach khach hang:"<<endl;
    while(curKH!=nullptr){
        cout<<"Ma KH: "<<curKH->Data.maKH<<", Ten KH: "<<curKH->Data.tenKH
        <<", The thanh vien: "<<(curKH->Data.theThanhVien ? "Co" : "Khong")<<endl;
        curKH=curKH->pNext;
    }
}
void SieuThi::suaSanPham(const char* maSP, const SanPham &spMoi){
    NodeSP* curSP=headSP;
    while(curSP!=nullptr){
        if(strcmp(curSP->Data.maSP,maSP)==0){
            curSP->Data=spMoi;
            return;
        }
        curSP=curSP->pNext;
    }
}
void SieuThi::suaNhanVien(const char* maNV, const NhanVien &nvMoi){
    NodeNV* curNV=headNV;
    while(curNV!=nullptr){
        if(strcmp(curNV->Data.maNV,maNV)==0){
            curNV->Data=nvMoi;
            return;
        }
        curNV=curNV->pNext;
    }
}
void SieuThi::suaKhachHang(const char* maKH, const KhachHang &khMoi){
    NodeKH* curKH=headKH;
    while(curKH!=nullptr){
        if(strcmp(curKH->Data.maKH,maKH)==0){
            curKH->Data=khMoi;
            return;
        }
        curKH=curKH->pNext;
    }
}