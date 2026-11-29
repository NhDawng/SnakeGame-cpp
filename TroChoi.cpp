
#include "TroChoi.h"
#include <string>
#include <optional>

TroChoi::TroChoi()
    : cuaSo(sf::VideoMode({800, 600}), "SNAKE GAME")
{
    cuaSo.setFramerateLimit(60);

    dx = 1;
    dy = 0;

    diemSo = 0;
    ketThuc = false;

    thoiGianDiChuyen = 0.15f;
}

void TroChoi::XuLySuKien()
{
    while (const std::optional suKien = cuaSo.pollEvent())
    {
        if (suKien->is<sf::Event::Closed>())
            cuaSo.close();

        if (const auto* phim =
            suKien->getIf<sf::Event::KeyPressed>())
        {
            if (phim->code == sf::Keyboard::Key::Up)
                hangDoi.ThemVaoHangDoi(HuongDi::Len);

            else if (phim->code == sf::Keyboard::Key::Down)
                hangDoi.ThemVaoHangDoi(HuongDi::Xuong);

            else if (phim->code == sf::Keyboard::Key::Left)
                hangDoi.ThemVaoHangDoi(HuongDi::Trai);

            else if (phim->code == sf::Keyboard::Key::Right)
                hangDoi.ThemVaoHangDoi(HuongDi::Phai);
        }
    }
}

void TroChoi::XuLyDiChuyen()
{
    if (ketThuc)
        return;

    if (dongHo.getElapsedTime().asSeconds() < thoiGianDiChuyen)
        return;

    // Lay su kien tu hang doi
    HuongDi huongMoi;

    if (hangDoi.LayKhoiHangDoi(huongMoi))
    {
        switch (huongMoi)
        {
            case HuongDi::Len:
                if (dy != 1)
                {
                    dx = 0;
                    dy = -1;
                }
                break;

            case HuongDi::Xuong:
                if (dy != -1)
                {
                    dx = 0;
                    dy = 1;
                }
                break;

            case HuongDi::Trai:
                if (dx != 1)
                {
                    dx = -1;
                    dy = 0;
                }
                break;

            case HuongDi::Phai:
                if (dx != -1)
                {
                    dx = 1;
                    dy = 0;
                }
                break;
        }
    }

    int xMoi = ran.LayDauX() + dx;
    int yMoi = ran.LayDauY() + dy;

    bool anThucAn =
        (xMoi == thucAn.LayX() &&
         yMoi == thucAn.LayY());

    ran.DiChuyen(dx, dy, anThucAn);

    if (anThucAn)
    {
        diemSo += 10;
        thucAn.SinhNgauNhien(ran);
    }

    // Kiem tra va cham tuong
    if (ran.LayDauX() < 0 || ran.LayDauX() >= 40 ||
        ran.LayDauY() < 0 || ran.LayDauY() >= 30)
    {
        ketThuc = true;
    }

    // Kiem tra va cham than ran
    if (ran.VaChamThan())
    {
        ketThuc = true;
    }

    if (ketThuc)
        hangDoi.XoaTatCa();

    dongHo.restart();
}

void TroChoi::VeBanDo()
{
    cuaSo.clear(sf::Color(15, 15, 15));

    // Ve luoi ngang
    for (int y = 0; y < 600; y += 20)
    {
        sf::RectangleShape duong({800.f, 1.f});
        duong.setPosition({0.f, (float)y});
        duong.setFillColor(sf::Color(35, 35, 35));
        cuaSo.draw(duong);
    }

    // Ve luoi doc
    for (int x = 0; x < 800; x += 20)
    {
        sf::RectangleShape duong({1.f, 600.f});
        duong.setPosition({(float)x, 0.f});
        duong.setFillColor(sf::Color(35, 35, 35));
        cuaSo.draw(duong);
    }

    thucAn.Ve(cuaSo, 20);
    ran.Ve(cuaSo, 20);

    cuaSo.display();
}

void TroChoi::CapNhatTieuDe()
{
    if (ketThuc)
    {
        cuaSo.setTitle(
            "GAME OVER - Diem: " + std::to_string(diemSo)
        );
    }
    else
    {
        cuaSo.setTitle(
            "SNAKE GAME - Diem: " + std::to_string(diemSo)
        );
    }
}

void TroChoi::Chay()
{
    while (cuaSo.isOpen())
    {
        XuLySuKien();
        XuLyDiChuyen();
        CapNhatTieuDe();
        VeBanDo();
    }
}
