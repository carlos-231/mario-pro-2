#include "coin.hh"
using namespace pro2;

const int _ = transparent;
const int b = black;       
const int y = yellow;

//Dibujo moneda de cara
const std::vector<std::vector<int>> Coin::coin_frame1 {
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, b, _, _, _, _},
    {_, _, _, b, y, y, y, y, b, _, _, _},
    {_, _, b, y, y, y, y, y, y, b, _, _},
    {_, b, y, y, y, y, y, y, y, y, b, _},
    {_, b, y, y, y, y, y, y, y, y, b, _},
    {_, b, y, y, y, y, y, y, y, y, b, _},
    {_, b, y, y, y, y, y, y, y, y, b, _},
    {_, b, y, y, y, y, y, y, y, y, b, _},
    {_, _, b, y, y, y, y, y, y, b, _, _},
    {_, _, _, b, y, y, y, y, b, _, _, _},
    {_, _, _, _, b, b, b, b, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _}
};

//Dibujo moneda de semiladeada
const std::vector<std::vector<int>> Coin::coin_frame2 {
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, b, b, _, _, _, _, _},
    {_, _, _, _, b, y, y, b, _, _, _, _},
    {_, _, _, b, y, y, y, y, b, _, _, _},
    {_, _, _, b, y, y, y, y, b, _, _, _},
    {_, _, _, b, y, y, y, y, b, _, _, _},
    {_, _, _, b, y, y, y, y, b, _, _, _},
    {_, _, _, b, y, y, y, y, b, _, _, _},
    {_, _, _, b, y, y, y, y, b, _, _, _},
    {_, _, _, b, y, y, y, y, b, _, _, _},
    {_, _, _, _, b, y, y, b, _, _, _, _},
    {_, _, _, _, _, b, b, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _}
};

//Dibujo moneda de lado
const std::vector<std::vector<int>> Coin::coin_frame3 {
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, b, _, _, _, _, _},
    {_, _, _, _, _, _, b, _, _, _, _, _},
    {_, _, _, _, _, _, b, _, _, _, _, _},
    {_, _, _, _, _, _, b, _, _, _, _, _},
    {_, _, _, _, _, _, b, _, _, _, _, _},
    {_, _, _, _, _, _, b, _, _, _, _, _},
    {_, _, _, _, _, _, b, _, _, _, _, _},
    {_, _, _, _, _, _, b, _, _, _, _, _},
    {_, _, _, _, _, _, b, _, _, _, _, _},
    {_, _, _, _, _, _, b, _, _, _, _, _},
    {_, _, _, _, _, _, b, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _}
};

void Coin::paint(pro2::Window& window) const {
    const Pt top_left = {pos_.x - 6, pos_.y - 15};
    if (count_ <= 10) {
        paint_sprite(window, top_left, coin_frame1, false);
        ++count_;
    }
    else if (count_ <= 20) {
        paint_sprite(window, top_left, coin_frame2, false);
        ++count_;
    }
    else if (count_ <= 30) {
        paint_sprite(window, top_left, coin_frame3, false);
        ++count_;
    }
    else if (count_ <= 40) {
        paint_sprite(window, top_left, coin_frame2, false);
        ++count_;
    }
    else {
        count_ = 0;
    }
};

