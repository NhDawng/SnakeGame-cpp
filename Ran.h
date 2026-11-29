
#ifndef RAN_H
#define RAN_H

#include <SFML/Graphics.hpp>

struct DotRan
{
    int x, y;
    DotRan* truoc;
    DotRan* sau;

    DotRan(int px, int py);
};

class Ran
{
private:
    DotRan* dau;
    DotRan* duoi;

public:
    Ran();
    ~Ran();

    void ThemDau(int x, int y);
    void ThemDuoi(int x, int y);
    void DiChuyen(int dx, int dy, bool anThucAn);

    bool CoTai(int x, int y) const;
    bool VaChamThan() const;

    int LayDauX() const;
    int LayDauY() const;

    void Ve(sf::RenderWindow& cuaSo, int kichThuocO) const;
};

#endif
