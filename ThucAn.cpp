
#include "ThucAn.h"
#include <random>

ThucAn::ThucAn()
{
    x = 20;
    y = 15;
}

void ThucAn::SinhNgauNhien(const Ran& ran)
{
    static std::random_device rd;
    static std::mt19937 boSinh(rd());

    std::uniform_int_distribution<> ngauNhienX(0, 39);
    std::uniform_int_distribution<> ngauNhienY(0, 29);

    do
    {
        x = ngauNhienX(boSinh);
        y = ngauNhienY(boSinh);
    }
    while (ran.CoTai(x, y));
}

int ThucAn::LayX() const
{
    return x;
}

int ThucAn::LayY() const
{
    return y;
}

void ThucAn::Ve(sf::RenderWindow& cuaSo, int kichThuocO) const
{
    sf::RectangleShape hinh({
        (float)kichThuocO - 2,
        (float)kichThuocO - 2
    });

    hinh.setPosition({
        (float)(x * kichThuocO + 1),
        (float)(y * kichThuocO + 1)
    });

    hinh.setFillColor(sf::Color::Red);
    cuaSo.draw(hinh);
}
