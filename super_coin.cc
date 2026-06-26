#include "super_coin.hh"


const int _ = -1;
const int v = pro2::green;
const int r = pro2::red;
const int s = 0xecc49b;
const int b = pro2::black;
const int y = pro2::yellow;
const int h = pro2::black;
const int g = 0xaaaaaa;
const int w = pro2::white;

const std::vector<std::vector<int>> SuperCoin::super_coin = {
    {_, _, _, _, b, b, b, b, b, b, _, _, _, _},
    {_, _, b, b, b, w, w, w, b, b, b, b, _, _},
    {_, b, b, w, w, y, y, y, y, y, b, b, _, _},
    {_, b, w, y, y, w, w, w, b, y, y, b, b, _},
    {b, b, w, y, y, w, y, y, b, y, y, b, b, _},
    {b, w, y, y, y, w, y, y, b, y, y, y, b, b},
    {b, w, y, y, y, w, y, y, b, y, y, y, b, b},
    {b, w, y, y, y, w, y, y, b, y, y, y, b, b},
    {b, w, y, y, y, w, y, y, b, y, y, y, b, b},
    {b, w, y, y, y, w, y, y, b, y, y, y, b, b},
    {b, w, y, y, y, w, y, y, b, y, y, y, b, b},
    {b, b, w, y, y, w, y, y, b, y, y, b, b, _},
    {_, b, w, y, y, b, b, b, b, y, y, b, b, _},
    {_, b, b, w, y, y, y, y, y, y, b, b, _, _},
    {_, _, b, b, b, y, y, y, b, b, b, b, _, _},
    {_, _, _, _, b, b, b, b, b, b, _, _, _, _},
};


void SuperCoin::paint(pro2::Window& window) const {
    if (picked_) {
        return;
    }
    pro2::Pt top_left = {pos_.x-7, pos_.y - 15};
    paint_sprite(window, top_left, super_coin, false);
}

void SuperCoin::update(Mario& mario, Mario& luigi) {
    if (!picked_) {
        for (Mario* m : {&mario, &luigi}) {
            int left   = pos_.x - 7;
            int right  = pos_.x + 7;
            int top    = pos_.y - 8;
            int bottom = pos_.y + 8;

            if ((pos_.x - m->pos().x) <= 13  and
                (pos_.x - m->pos().x) >= -13  and
                (pos_.y - m->pos().y) <= 15 and
                (pos_.y - m->pos().y) >= -15 ) {
                picked_ = true;
                player_ = m;
                player_-> get_super_coin();
                break;
            }
        }
    }
}