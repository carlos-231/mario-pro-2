#ifndef JUMPING_BOOTS_HH
#define JUMPING_BOOTS_HH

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

class JumpingBoots {
 private:
     Contador* contador_ = NULL; 
     pro2::Pt pos_;
     bool picked_ = false;
     bool activated_ = false;
     bool paint_ = true;
     static const std::vector<std::vector<int>> jumping_boots_;
     Mario* player_ = NULL;

 public:

    JumpingBoots(pro2::Pt pos) {
        pos_=pos;
        contador_ = new Contador(11);
    }


     pro2::Rect get_rect() const {
         return pro2::Rect{pos_.x - 8, pos_.y - 8, pos_.x + 8, pos_.y + 8};
     }
    //pinta el sprite correspondiente (en la posicion pos_) en funcion de si se ha recogido el objeto. En este caso el sprite no varia en funcion de si se ha recogido el objeto o no
     void paint(pro2::Window& window) const;

     //comprueba si el personaje recoje el objeto. Si este lo ha recogido activa la habilidad o caracteristica del objeto (en este caso aumenta el salto del personaje)
     //en caso de que se haya recogido el objeto hace que este siga al personaje, (su posicion es la del personaje)
     //actualiza el contador y cuando este llegue a zero restaura la modificacion hecha en el personaje
     void update(Mario& mariom, Mario& luigi);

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