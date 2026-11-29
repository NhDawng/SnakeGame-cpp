
#ifndef THUCAN_H
#define THUCAN_H

#include <SFML/Graphics.hpp>
#include "Ran.h"

class ThucAn
{
private:
    int x, y;

public:
    ThucAn();

    void SinhNgauNhien(const Ran& ran);
    void Ve(sf::RenderWindow& cuaSo, int kichThuocO) const;

    int LayX() const;
    int LayY() const;
};

#endif
