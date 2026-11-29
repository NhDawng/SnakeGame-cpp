
#include "Ran.h"

DotRan::DotRan(int px, int py)
{
    x = px;
    y = py;
    truoc = nullptr;
    sau = nullptr;
}

Ran::Ran()
{
    dau = nullptr;
    duoi = nullptr;

    ThemDau(10, 10);
    ThemDuoi(9, 10);
    ThemDuoi(8, 10);
}

Ran::~Ran()
{
    while (dau != nullptr)
    {
        DotRan* tam = dau;
        dau = dau->sau;
        delete tam;
    }
}

void Ran::ThemDau(int x, int y)
{
    DotRan* moi = new DotRan(x, y);

    if (dau == nullptr)
    {
        dau = duoi = moi;
    }
    else
    {
        moi->sau = dau;
        dau->truoc = moi;
        dau = moi;
    }
}

void Ran::ThemDuoi(int x, int y)
{
    DotRan* moi = new DotRan(x, y);

    if (duoi == nullptr)
    {
        dau = duoi = moi;
    }
    else
    {
        duoi->sau = moi;
        moi->truoc = duoi;
        duoi = moi;
    }
}

void Ran::DiChuyen(int dx, int dy, bool anThucAn)
{
    ThemDau(dau->x + dx, dau->y + dy);

    if (!anThucAn)
    {
        DotRan* tam = duoi;
        duoi = duoi->truoc;
        duoi->sau = nullptr;
        delete tam;
    }
}

bool Ran::CoTai(int x, int y) const
{
    DotRan* hienTai = dau;

    while (hienTai != nullptr)
    {
        if (hienTai->x == x && hienTai->y == y)
            return true;

        hienTai = hienTai->sau;
    }

    return false;
}

bool Ran::VaChamThan() const
{
    DotRan* hienTai = dau->sau;

    while (hienTai != nullptr)
    {
        if (dau->x == hienTai->x &&
            dau->y == hienTai->y)
            return true;

        hienTai = hienTai->sau;
    }

    return false;
}

int Ran::LayDauX() const
{
    return dau->x;
}

int Ran::LayDauY() const
{
    return dau->y;
}

void Ran::Ve(sf::RenderWindow& cuaSo, int kichThuocO) const
{
    DotRan* hienTai = dau;

    while (hienTai != nullptr)
    {
        sf::RectangleShape dot({
            (float)kichThuocO - 2,
            (float)kichThuocO - 2
        });

        dot.setPosition({
            (float)(hienTai->x * kichThuocO + 1),
            (float)(hienTai->y * kichThuocO + 1)
        });

        if (hienTai == dau)
            dot.setFillColor(sf::Color::Green);
        else
            dot.setFillColor(sf::Color(0, 180, 0));

        cuaSo.draw(dot);
        hienTai = hienTai->sau;
    }
}
