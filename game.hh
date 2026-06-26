#ifndef GAME_HH
#define GAME_HH

#include <vector>
#include <list>
#include "mario.hh"
#include "platform.hh"
#include "window.hh"
#include "utils.hh"
#include "coin.hh"
#include "finder.hh"
#include "contador.hh"
#include "lucky_block.hh"
#include "jumping_boots.hh"
#include "magnet.hh"
#include "star.hh"
#include "stop.hh"
#include "super_coin.hh"


class Game {
    Mario                 mario_;
    Mario                 luigi_;
    //No creo un Finder<Mario> ya que como solo hay dos marios y uno siempre aparece en pantalla no va a optimizar casi nada el programa y a parte en la version final tengo pensado dejar solo un mario que siempre estará en pantalla y por lo tanto el Finder<Mario> no tendra ningun efecto
    Contador                    contador_;

    std::list<SuperCoin>        super_coins_;
    Finder<SuperCoin>           super_coin_finder_;
    std::list<Stop>             stop_;
    Finder<Stop>                stop_finder_;
    std::list<Star>             star_;
    Finder<Star>                star_finder_;
    std::list<Magnet>           magnet_;
    Finder<Magnet>              magnet_finder_;
    std::list<JumpingBoots>     jumping_boots_;
    Finder<JumpingBoots>        jumping_boots_finder_;
    std::vector<LuckyBlock>     lucky_blocks_;
    Finder<LuckyBlock>          lucky_block_finder_;
    std::vector<Platform>       platforms_;
    Finder<Platform>            platform_finder_;
    Finder<Coin>                coin_finder_;
    std::list<Coin>             coin_;

    bool finished_, pausa_, contador = true;
    void process_keys(pro2::Window& window);
    void update_objects(pro2::Window& window);
    void update_camera(pro2::Window& window);
    bool stop_mario_ = false;
    bool stop_luigi_ = false;
 public:
    Game(int width, int height);

    void update(pro2::Window& window);
    void paint(pro2::Window& window);

    bool is_finished() const {
        return finished_;
    }

    void stop_mario(bool stop) {
        stop_mario_ = stop;
    }

    void stop_luigi(bool stop) {
        stop_luigi_ = stop;
    }

 private:
    static constexpr int sky_blue = 0x5c94fc;
};

#endif