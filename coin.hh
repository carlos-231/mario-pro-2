#ifndef COIN_HH
#define COIN_HH

#include <iostream>
#include <vector>
#include "platform.hh"
#include "window.hh"
#include "geometry.hh"
#include "utils.hh"


class Coin {
 private:

    pro2::Pt pos_;
    mutable int count_ = 0;

    static const std::vector<std::vector<int>> coin_frame1;
    static const std::vector<std::vector<int>> coin_frame2;
    static const std::vector<std::vector<int>> coin_frame3;



 public:

    //construstora moneda con las posicion central en la que se va a crear
    Coin (pro2::Pt pos) {
        pos_ = pos;
    }
    
    //pinta la moneda en pantalla
    void paint(pro2::Window& window) const;

    //Devuelve la posición de la moneda
    pro2::Pt pos() const {
        return pos_;
    }

    pro2::Rect get_rect() const {
        return pro2::Rect{pos_.x - 8, pos_.y - 8, pos_.x + 8, pos_.y + 8};
    }

};

#endif