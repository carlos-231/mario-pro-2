#ifndef MARIO_HH
#define MARIO_HH

#include <iostream>
#include <list>
#include <vector>
#include "platform.hh"
#include "window.hh"
#include "coin.hh"
#include "finder.hh"

class Mario {
 private:
    pro2::Pt pos_, last_pos_;
    pro2::Pt speed_ = {0, 0};
    pro2::Pt accel_ = {0, 0};
    int      accel_time_ = 0;

    bool grounded_ = false;
	bool looking_left_ = false;

	void apply_physics_();
	int collected_coins = 0;
    int jump_key;
    int left_key;
    int right_key;

    bool luigi_ = false;
    bool yoshi_ = false;
    int jump_value = 0;
    int rango_extra_monedas_ = 0;
    int velocidad_extra_x_ = 0;
    bool stop_other_player_ = false;


 public:
    Mario(pro2::Pt pos, int j, int l, int r, bool luigi_) : pos_(pos), last_pos_(pos), jump_key(j), left_key(l), right_key(r), luigi_(luigi_) {}

    void paint(pro2::Window& window) const;

    pro2::Pt pos() const {
        return pos_;
    }

    bool is_grounded() const {
        return grounded_;
    }
    bool mirar_izquierda() const {
        return looking_left_;
    }

    void set_grounded(bool grounded) {
        grounded_ = grounded;
        if (grounded_) {
            speed_.y = 0;
        }
    }

    void toggle_grounded() {
        set_grounded(!grounded_);
    }

    void jump();

    void update(pro2::Window& window, const std::vector<Platform>& platforms, std::list<Coin>& coins, Finder<Coin>& coin_finder_, Mario& mario, Mario& luigi, bool finish);
    
    pro2::Pt speed() {
        return speed_;
    }

    // permite aumentar el rango en el que las monedas se recogen, es el valor extra de rango, se usa al coger el iman
    void magnet_extra(int k) {
        rango_extra_monedas_ = k;
    }

    //devuelve el rango extra al recoger monedas a la normalidad, se usa cuando acaba el efecto del iman
    void magnet_normal() {
        rango_extra_monedas_ = 0;
    }

    //permite modificar la velocidad extra de x, se usa cuando se coge la estrella
    void velocidad_extra_x(int k) {
        velocidad_extra_x_ = k;
    }

    // resetea la velocidad extra de x a 0, se usa cuando se acaba el efecto de la estrella
    void resetear_velocidad_extra_x() {
        velocidad_extra_x_ = 0;
    }

//estas cuatro funciones siguientes se usan para crear la colision de lucky block
    //permite modificar la velocidad de y
    void set_speed_y(int vel);
    //permite modificar la velocidad de x
    void set_speed_x(int vel);
    //permite cambiar la posicion de mario en x
    void set_x(int x);
    //permite cambiar la posicion de mario en y
    void set_y(int y);


    //permite aumentar el salto mediante aumentar la velocidad de salto, se usa en jumping boots
    void modify_jump_value(int value) {
        jump_value = value;
    }

    //es un booleano que devuelve si deberia parar al otro jugador, se usa en el update del jugador contrario de game, se usa en el stop
    bool stop_other_player() const {
        return stop_other_player_;
    }
    //permite modificar el booleano que indica si se debe parar al otro jugador, se usa cuando se acaba el efecto del stop
    void stop_other_play(bool stop) {
        stop_other_player_ = stop;
    }

    //al llamar a la funcion, se sumnan 10 monedas al jugador correspondiente, se usa al recolectar una supercoin
    void get_super_coin() {
        collected_coins += 10;
    }

 private:
    static const std::vector<std::vector<int>> mario_sprite_normal_;
    static const std::vector<std::vector<int>> mario_sprite_luigi_;


    
};

#endif