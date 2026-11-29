
#include "HangDoi.h"

NutSuKien::NutSuKien(HuongDi h)
{
    huong = h;
    tiepTheo = nullptr;
}

HangDoi::HangDoi()
{
    dau = nullptr;
    cuoi = nullptr;
    soLuong = 0;
}

HangDoi::~HangDoi()
{
    XoaTatCa();
}

void HangDoi::ThemVaoHangDoi(HuongDi huong)
{
    // Gioi han hang doi de tranh nhan phim qua nhieu
    if (soLuong >= 10)
        return;

    NutSuKien* moi = new NutSuKien(huong);

    if (dau == nullptr)
    {
        dau = cuoi = moi;
    }
    else
    {
        cuoi->tiepTheo = moi;
        cuoi = moi;
    }

    soLuong++;
}

bool HangDoi::LayKhoiHangDoi(HuongDi& huong)
{
    if (dau == nullptr)
        return false;

    NutSuKien* tam = dau;
    huong = tam->huong;

    dau = dau->tiepTheo;

    if (dau == nullptr)
        cuoi = nullptr;

    delete tam;
    soLuong--;

    return true;
}

bool HangDoi::Rong() const
{
    return dau == nullptr;
}

void HangDoi::XoaTatCa()
{
    while (dau != nullptr)
    {
        NutSuKien* tam = dau;
        dau = dau->tiepTheo;
        delete tam;
    }

    cuoi = nullptr;
    soLuong = 0;
}
