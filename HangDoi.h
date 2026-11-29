
#ifndef HANGDOI_H
#define HANGDOI_H

enum class HuongDi
{
    Len,
    Xuong,
    Trai,
    Phai
};

struct NutSuKien
{
    HuongDi huong;
    NutSuKien* tiepTheo;

    NutSuKien(HuongDi h);
};

class HangDoi
{
private:
    NutSuKien* dau;
    NutSuKien* cuoi;
    int soLuong;

public:
    HangDoi();
    ~HangDoi();

    void ThemVaoHangDoi(HuongDi huong);
    bool LayKhoiHangDoi(HuongDi& huong);
    bool Rong() const;
    void XoaTatCa();
};

#endif
