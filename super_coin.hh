#ifndef SUPER_COIN_HH
#define SUPER_COIN_HH

#include <iostream>
#include <vector>
#include "window.hh"
#include "geometry.hh"
#include "utils.hh"
#include "mario.hh"
#include "contador.hh"
#include "finder.hh"
#include "platform.hh"
#include "jumping_boots.hh"
#include "contador.hh"

class SuperCoin {
 private:
     pro2::Pt pos_;
     bool picked_ = false;
     static const std::vector<std::vector<int>> super_coin;
     Mario* player_ = NULL;

 public:

    SuperCoin(pro2::Pt pos) {
        pos_=pos;
    }


     pro2::Rect get_rect() const {
         return pro2::Rect{pos_.x - 8, pos_.y - 8, pos_.x + 8, pos_.y + 8};
     }

     //pinta el sprite de la supercoin solo cuando esta no ha sido recogida (picked_=false)
     void paint(pro2::Window& window) const;

    //comprueba si el personaje recoje el objeto. Si este lo ha recogido activa la habilidad o caracteristica del objeto (en este caso se le suman 10 monedas recolectadas al personaje)
     void update(Mario& mario, Mario& luigi);

     pro2::Pt pos() const {
         return pos_;
     }

     //consultora, devuelve si el objeto ha sido recogido
     bool is_picked() const {
         return picked_;
     }

};



#endif