#ifndef STOP_HH
#define STOP_HH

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

class Stop {
 private:
     Contador* contador_ = NULL; 
     pro2::Pt pos_;
     bool picked_ = false;
     bool activated_ = false;
     static const std::vector<std::vector<int>> stop_;
     Mario* player_ = NULL;

 public:

    Stop(pro2::Pt pos) {
        pos_=pos;
        contador_ = new Contador(5);
    }


     pro2::Rect get_rect() const {
         return pro2::Rect{pos_.x - 8, pos_.y - 8, pos_.x + 8, pos_.y + 8};
     }

     //pinta el sprite del stop solo cuando este no ha sido recogida (picked_=false)
     void paint(pro2::Window& window) const;

    //comprueba si el personaje recoje el objeto. Si este lo ha recogido activa la habilidad o caracteristica del objeto (en este caso detiene al jugador contrario)
    //actualiza el contador y cuando este llegue a zero restaura la modificacion hecha en el personaje contrario
     void update(Mario& mario, Mario& luigi);

     pro2::Pt pos() const {
         return pos_;
     }

     //consultora, devuelve si el objeto ha sido recogido
     bool is_picked() const {
         return picked_;
     }

     // consultora, devuelve si el objeto sigue activado
     bool is_activated() const {
         return activated_;
     }
};



#endif