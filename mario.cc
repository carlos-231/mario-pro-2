#include "mario.hh"
#include "utils.hh"
using namespace std;
using namespace pro2;

const int _ = -1;
const int v = pro2::green;
const int r = pro2::red;
const int s = 0xecc49b;
const int b = 0x5e6ddc;
const int y = pro2::yellow;
const int h = pro2::black;
const int g = 0xaaaaaa;
const int w = 0x8d573c;

// clang-format off
const vector<vector<int>> Mario::mario_sprite_luigi_ = {
    {_, _, _, v, v, v, v, v, _, _, _, _},
    {_, _, v, v, v, v, v, v, v, v, v, _},
    {_, _, h, h, h, s, s, h, s, _, _, _},
    {_, h, s, h, s, s, s, h, s, s, s, _},
    {_, h, s, h, h, s, s, s, h, s, s, s},
    {_, h, h, s, s, s, s, h, h, h, h, _},
    {_, _, _, s, s, s, s, s, s, s, _, _},
    {_, _, v, v, b, v, v, v, _, _, _, _},
    {_, v, v, v, b, v, v, b, v, v, v, _},
    {v, v, v, v, b, b, b, b, v, v, v, v},
    {g, g, v, b, y, b, b, y, b, v, g, g},
    {g, g, g, b, b, b, b, b, b, g, g, g},
    {g, g, b, b, b, b, b, b, b, b, g, g},
    {_, _, b, b, b, _, _, b, b, b, _, _},
    {_, w, w, w, _, _, _, _, w, w, w, _},
    {w, w, w, w, _, _, _, _, w, w, w, w},
};
const vector<vector<int>> Mario::mario_sprite_normal_ = {
    {_, _, _, r, r, r, r, r, _, _, _, _},
    {_, _, r, r, r, r, r, r, r, r, r, _},
    {_, _, h, h, h, s, s, h, s, _, _, _},
    {_, h, s, h, s, s, s, h, s, s, s, _},
    {_, h, s, h, h, s, s, s, h, s, s, s},
    {_, h, h, s, s, s, s, h, h, h, h, _},
    {_, _, _, s, s, s, s, s, s, s, _, _},
    {_, _, r, r, b, r, r, r, _, _, _, _},
    {_, r, r, r, b, r, r, b, r, r, r, _},
    {r, r, r, r, b, b, b, b, r, r, r, r},
    {g, g, r, b, y, b, b, y, b, r, g, g},
    {g, g, g, b, b, b, b, b, b, g, g, g},
    {g, g, b, b, b, b, b, b, b, b, g, g},
    {_, _, b, b, b, _, _, b, b, b, _, _},
    {_, w, w, w, _, _, _, _, w, w, w, _},
    {w, w, w, w, _, _, _, _, w, w, w, w},
};
// clang-format on

void Mario::paint(pro2::Window& window) const {
    const Pt top_left = {pos_.x - 6, pos_.y - 15};
    if (luigi_) {
        paint_sprite(window, top_left, mario_sprite_luigi_, looking_left_);
    } else
    paint_sprite(window, top_left, mario_sprite_normal_, looking_left_);
}

void Mario::apply_physics_() {
    if (grounded_) {
        speed_.y = 0;
        accel_.y = 0;
    }

    // Always falling to check if we aren't grounded
    // If we are, we will return to the same spot

    const int gravity = 1;  // gravity = 1 pixel / frame_time^2
    speed_.y += gravity;

    if (accel_time_ > 0) {
        speed_.y += accel_.y;
        accel_time_--;
    }

    pos_.x += speed_.x;
    pos_.y += speed_.y;
}

void Mario::jump() {
    if (grounded_) {
        accel_.y = -6 - jump_value;
        grounded_ = false;
        accel_time_ = 2;
    }
}


void Mario::update(pro2::Window& window, const vector<Platform>& platforms, list<Coin>& coins, Finder<Coin>& coin_finder_, Mario& mario, Mario& luigi, bool finish) {
   
    int mario_x = mario.pos_.x;
    int luigi_x = luigi.pos_.x;
    int distancia;
    int distancia_vertical;
    if  (luigi_) {
        distancia_vertical = luigi.pos_.y - mario.pos_.y;
    } else {
        distancia_vertical =  mario.pos_.y - luigi.pos_.y;
    }

    if (luigi_) {
        distancia = luigi_x - mario_x;
    } else {
        distancia = mario_x - luigi_x;
    }

    last_pos_ = pos_;

    // si alguno de los dos personajes esta en el limite de la pantalla superior (la distancia entre ambos personajes es de 300), no se le permite saltar
    if (window.is_key_down(jump_key) and distancia_vertical > -300) {
        jump();
    }

    // Velocitat horitzontal
    speed_.x = 0; 

    
    // Luigi y mario no pueden estar fuera de la pantalla, limito el movimiento de ambos cuando estan en el borde (su distancia es de 480), tambien he puesto los bordes del mapa para que los personajes no puedan caer al vacio (bordes en x=0 y en x=2200 + un pequeño margen de 6 pixeles para que no queden tan al borde)
    // velocidad extra x se modifica cuando el personaje coje la estrella, si no es 0
    if (window.is_key_down(left_key) and distancia > -480 and pos_.x > 6) {
        speed_.x = -4 - velocidad_extra_x_;
    } else if (window.is_key_down(right_key) and distancia < 480 and pos_.x <2194) {
        speed_.x = 4 + velocidad_extra_x_;
    }

    if (speed_.x != 0) {
        looking_left_ = speed_.x < 0;
    }

    // Apply acceleration and speed
    apply_physics_();

    // Check position
    set_grounded(false);

    for (const Platform& platform : platforms) {
        if (platform.has_crossed_floor_downwards(last_pos_, pos_)) {
            set_grounded(true);
            set_y(platform.top());
        }
    }

    // Elimina las monedas cuando son recogidas (si mario esta encima)
    for (auto it = coins.begin(); it != coins.end(); ) {
        const Coin& coin = *it;
        if ((coin.pos().x - pos_.x) <= 12 + rango_extra_monedas_ and
            (coin.pos().x - pos_.x) >= -12 - rango_extra_monedas_ and
            (coin.pos().y - pos_.y) <= 15 + rango_extra_monedas_ and
            (coin.pos().y - pos_.y) >= -15 - rango_extra_monedas_) {
            
            if (&coin != NULL) {
                coin_finder_.remove(&coin);
            }
            it = coins.erase(it);
            ++collected_coins;
        } else {
            ++it;
        }
    }
    // antes de que acabe el juego se anuncian los resultados y el ganador
    if (finish and luigi_) {
        if (mario.collected_coins > luigi.collected_coins) {
            cout << "Mario gana con " << mario.collected_coins << " monedas!, Luigi tiene " << luigi.collected_coins << " monedas." << endl;
        } else if (luigi.collected_coins > mario.collected_coins) {
            cout << "Luigi gana con " << luigi.collected_coins << " monedas!, Mario tiene " << mario.collected_coins << " monedas." << endl;
        } else {
            cout << "Empate con " << mario.collected_coins << " monedas cada uno!" << endl;
        }
    }



}



void Mario::set_speed_y(int vel) { 
    speed_.y = vel;
}
void Mario::set_speed_x(int vel) {
    speed_.x = vel;
}
void Mario::set_x(int x) { 
    pos_.x = x; 
}
void Mario::set_y(int y) { 
    pos_.y = y; 
}