#ifndef LUCKYBLOCK_HH
#define LUCKYBLOCK_HH

#include <iostream>
#include <vector>
#include "platform.hh"
#include "window.hh"
#include "geometry.hh"
#include "utils.hh"
#include "mario.hh"
#include "contador.hh"
#include "finder.hh"
#include "platform.hh"
#include "jumping_boots.hh"
#include "magnet.hh"
#include "star.hh"
#include "stop.hh"
#include "super_coin.hh"


class LuckyBlock {
 private:
    int random_number_ = 0;
    pro2::Pt pos_;
    bool picked_ = false;
    static const std::vector<std::vector<int>> lucky_block;
    static const std::vector<std::vector<int>> picked_lucky_block;



 public:
   // creador de lucky block, recibe la posicion donde crearse y las tanto el vector como el finder de plataformas ya que crear una plataforma invisible que sirve como colision superior
     LuckyBlock(pro2::Pt pos, std::vector<Platform>& platforms, Finder<Platform>& platform_finder) {
        pos_ = pos;

        // al crear el lucky block se crea una plataforma invisible que sirve como colision superior
        platforms.push_back(Platform(pos_.x - 9, pos_.x + 9, pos_.y - 9, pos_.y + 7));
        platforms.back().not_paint();
        platform_finder.add(&platforms.back());
     }

     pro2::Rect get_rect() const {
        return pro2::Rect{pos_.x - 8, pos_.y - 8, pos_.x + 8, pos_.y + 8};
    }
    //pinta el bloque, tiene dos sprites diferentes y en funcion de si ha sido recogido o no pinta uno u otro
     void paint(pro2::Window& window) const;

    //comprueba colisiones, actualiza el random_number_ en caso de que el objeto no haya sido recogido y en caso de que haya colision inferior y el objeto no haya sido recogido llama a activate 
     void update(Mario& mario, Mario& luigi, std::list<JumpingBoots>& jumping_boots, Finder<JumpingBoots>& jumping_boots_finder, std::list<Magnet>& magnet, Finder<Magnet>& magnet_finder, std::list<Star>& star, Finder<Star>& star_finder, std::list<Stop>& stop, Finder<Stop>& stop_finder, std::list<SuperCoin>& super_coins, Finder<SuperCoin>& super_coin_finder);

     // activa el lucky block creando un objeto aleatorio que el personaje puede usar
     void activate(Mario& mario, std::list<JumpingBoots>& jumping_boots, Finder<JumpingBoots>& jumping_boots_finder, std::list<Magnet>& magnet, Finder<Magnet>& magnet_finder, std::list<Star>& star, Finder<Star>& star_finder, std::list<Stop>& stop, Finder<Stop>& stop_finder, std::list<SuperCoin>& super_coins, Finder<SuperCoin>& super_coin_finder);
    //devuelve la posicion
     pro2::Pt pos() const {
         return pos_;
     }

 
};



#endif