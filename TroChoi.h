
#ifndef TROCHOI_H
#define TROCHOI_H

#include <SFML/Graphics.hpp>
#include "Ran.h"
#include "ThucAn.h"
#include "HangDoi.h"

class TroChoi
{
private:
    sf::RenderWindow cuaSo;

    Ran ran;
    ThucAn thucAn;
    HangDoi hangDoi;

    int dx, dy;
    int diemSo;

    bool ketThuc;

    sf::Clock dongHo;
    float thoiGianDiChuyen;

    void XuLySuKien();
    void XuLyDiChuyen();
    void VeBanDo();
    void CapNhatTieuDe();

public:
    TroChoi();
    void Chay();
};

#endif
