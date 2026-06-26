#include "lucky_block.hh"


const int _ = pro2::transparent;
const int y = pro2::yellow;
const int w = pro2::white;
const int g = 0xaaaaaa;
const int b = pro2:: black;

const std::vector<std::vector<int>> LuckyBlock::lucky_block = {
    {y, y, y, y, y, y, y, y, y, y, y, y, y, y, y, y},
    {y, y, y, y, y, y, y, y, y, y, y, y, y, y, y, y},
    {y, y, y, y, y, y, y, y, y, y, y, y, y, y, y, y},
    {y, y, y, y, y, b, b, b, b, b, y, y, y, y, y, y},
    {y, y, y, y, b, b, y, y, y, b, b, y, y, y, y, y},
    {y, y, y, y, b, b, y, y, y, b, b, y, y, y, y, y},
    {y, y, y, y, b, b, y, y, y, b, b, y, y, y, y, y},
    {y, y, y, y, y, y, y, y, y, b, b, y, y, y, y, y},
    {y, y, y, y, y, y, y, y, b, b, b, y, y, y, y, y},
    {y, y, y, y, y, y, y, b, b, y, y, y, y, y, y, y},
    {y, y, y, y, y, y, y, b, b, y, y, y, y, y, y, y},
    {y, y, y, y, y, y, y, y, y, y, y, y, y, y, y, y},
    {y, y, y, y, y, y, y, b, b, y, y, y, y, y, y, y},
    {y, y, y, y, y, y, y, b, b, y, y, y, y, y, y, y},
    {y, y, y, y, y, y, y, y, y, y, y, y, y, y, y, y},
    {y, y, y, y, y, y, y, y, y, y, y, y, y, y, y, y}
};

const std::vector<std::vector<int>> LuckyBlock::picked_lucky_block = {
    {g, g, g, g, g, g, g, g, g, g, g, g, g, g, g, g},
    {g, g, g, g, g, g, g, g, g, g, g, g, g, g, g, g},
    {g, g, g, g, g, g, g, g, g, g, g, g, g, g, g, g},
    {g, g, g, g, g, w, w, w, w, w, g, g, g, g, g, g},
    {g, g, g, g, w, w, g, g, g, w, w, g, g, g, g, g},
    {g, g, g, g, w, w, g, g, g, w, w, g, g, g, g, g},
    {g, g, g, g, w, w, g, g, g, w, w, g, g, g, g, g},
    {g, g, g, g, g, g, g, g, g, w, w, g, g, g, g, g},
    {g, g, g, g, g, g, g, g, w, w, w, g, g, g, g, g},
    {g, g, g, g, g, g, g, w, w, g, g, g, g, g, g, g},
    {g, g, g, g, g, g, g, w, w, g, g, g, g, g, g, g},
    {g, g, g, g, g, g, g, g, g, g, g, g, g, g, g, g},
    {g, g, g, g, g, g, g, w, w, g, g, g, g, g, g, g},
    {g, g, g, g, g, g, g, w, w, g, g, g, g, g, g, g},
    {g, g, g, g, g, g, g, g, g, g, g, g, g, g, g, g},
    {g, g, g, g, g, g, g, g, g, g, g, g, g, g, g, g}
};

void LuckyBlock::activate(Mario& mario, std::list<JumpingBoots>& jumping_boots, Finder<JumpingBoots>& jumping_boots_finder, std::list<Magnet>& magnet, Finder<Magnet>& magnet_finder, std::list<Star>& star, Finder<Star>& star_finder, std::list<Stop>& stop, Finder<Stop>& stop_finder, std::list<SuperCoin>& super_coins, Finder<SuperCoin>& super_coin_finder) {

    if(picked_) return;

    picked_ = true;
    int random = random_number_ % 5;
    if (random == 0) {
        jumping_boots.push_back(JumpingBoots({pos_.x, pos_.y - 15}));
        jumping_boots_finder.add(&jumping_boots.back());
    } 
    else if (random == 1) {
        magnet.push_back(Magnet({pos_.x, pos_.y - 15}));
        magnet_finder.add(&magnet.back());
    }
    else if (random == 2) {
        star.push_back(Star({pos_.x, pos_.y - 15}));
        star_finder.add(&star.back());
    }
    else if (random == 3) {
        stop.push_back(Stop({pos_.x, pos_.y - 15}));
        stop_finder.add(&stop.back());
    }
    else if (random == 4){
        super_coins.push_back(SuperCoin({pos_.x, pos_.y - 15}));
        super_coin_finder.add(&super_coins.back());
    }
}

void LuckyBlock::update(Mario& mario, Mario& luigi, std::list<JumpingBoots>& jumping_boots, Finder<JumpingBoots>& jumping_boots_finder, std::list<Magnet>& magnet, Finder<Magnet>& magnet_finder, std::list<Star>& star, Finder<Star>& star_finder, std::list<Stop>& stop, Finder<Stop>& stop_finder, std::list<SuperCoin>& super_coins, Finder<SuperCoin>& super_coin_finder) {
    int left   = pos_.x - 6;
    int right  = pos_.x + 6;
    int top    = pos_.y - 8;
    int bottom = pos_.y + 8;

    for (Mario* m : {&mario, &luigi}) {
        int m_left   = m->pos().x - 8;
        int m_right  = m->pos().x + 8;
        int m_top    = m->pos().y - 15;
        int m_bottom = m->pos().y;


        // colision inferior
        if (m_right > left + 1 && m_left < right - 1 &&
            m_top < bottom && m_bottom > top &&
            m->speed().y < 0) {
            
            if (!picked_) {
                activate(*m, jumping_boots, jumping_boots_finder, magnet, magnet_finder, star, star_finder, stop, stop_finder, super_coins, super_coin_finder);
            }
            m->set_speed_y(0);
            m->set_grounded(false);
        }

        // colision superior, al crear el lucky block, se crea una plataforma invisible que sirve como colision superior
        
        // colision izquierda
        if (m_bottom > top and m_top < bottom and
            m_right > left -1 and m_left < left -1 and
            m->speed().x > 0) {
            m->set_x(left - 8);
        }

        // colision derecha
        if (m_bottom > top and m_top < bottom and
            m_left < right +1 and m_right > right +1 and
            m->speed().x < 0) {
            m->set_x(right + 8);
        }
    }
    if (!picked_) ++ random_number_;

}


void LuckyBlock::paint(pro2::Window& window) const {
    if (picked_) {
        pro2::paint_sprite(window, {pos_.x - 8, pos_.y -8}, picked_lucky_block, false);
    } else {
        pro2::paint_sprite(window, {pos_.x - 8, pos_.y -8}, lucky_block, false);
    }
}
