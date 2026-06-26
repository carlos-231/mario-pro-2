#include "star.hh"


const int _ = -1;
const int v = pro2::green;
const int r = pro2::red;
const int s = 0xecc49b;
const int b = pro2::black;
const int y = pro2::yellow;
const int h = pro2::black;
const int g = 0xaaaaaa;
const int w = pro2::white;

const std::vector<std::vector<int>> Star::star_sprite_grounded_{
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, b, _, _, _, _, _, _},
    {_, _, _, _, b, y, b, _, _, _, _, _},
    {_, _, _, b, y, y, y, b, _, _, _, _},
    {_, _, _, b, y, y, y, b, _, _, _, _},
    {b, b, b, b, y, y, y, b, b, b, b, _},
    {b, y, y, y, b, y, b, y, y, y, b, _},
    {_, b, y, y, b, y, b, y, y, b, _, _},
    {_, _, b, y, y, y, y, y, b, _, _, _},
    {_, _, b, y, y, y, y, y, b, _, _, _},
    {_, b, y, y, b, b, b, y, y, b, _, _},
    {_, b, y, b, _, _, _, b, y, b, _, _},
    {_, _, b, _, _, _, _, _, b, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
};

const std::vector<std::vector<int>> Star::star_sprite_ = {
    {_, _, _, y, y, y, y, y, y, y, _, _, _, _},
    {_, _, y, y, _, _, _, _, _, y, y, y, y, _},
    {_, _, y, _, _, _, _, _, _, _, _, _, y, _},
    {_, y, y, _, _, _, _, _, _, _, y, y, y, _},
    {_, y, _, _, _, _, _, _, _, _, _, _, y, y},
    {_, y, _, _, _, _, _, _, _, _, _, _, _, y},
    {_, y, _, _, _, _, _, _, _, _, _, _, y, y},
    {_, y, y, y, _, _, _, _, _, _, _, y, y, _},
    {_, y, y, _, _, _, _, _, _, y, y, y, y, _},
    {y, y, _, _, _, _, _, _, _, _, _, _, y, y},
    {y, _, _, _, _, _, _, _, _, _, _, _, _, y},
    {y, _, _, _, _, _, _, _, _, _, _, _, _, y},
    {y, _, _, _, _, _, _, _, _, _, _, _, _, y},
    {y, _, _, _, _, _, _, _, _, _, _, _, _, y},
    {y, y, y, _, _, _, y, y, _, _, _, y, y, y},
    {y, y, _, _, _, y, y, y, y, _, _, _, y, y},
    {y, _, _, _, _, y, _, _, y, _, _, _, _, y},
    {y, y, y, y, y, y, _, _, y, y, y, y, y, y},

};


void Star::paint(pro2::Window& window) const {
    if (!paint_) return;

    if (!picked_) {
        pro2::Pt top_left = {pos_.x-6, pos_.y - 15};
        paint_sprite(window, top_left, star_sprite_grounded_, false);
        return;
    }
    else {
        pro2::Pt top_left = {pos_.x-6, pos_.y - 15};
        paint_sprite(window, top_left, star_sprite_, mirar_izquierda_);
    }
}

void Star::update(Mario& mario, Mario& luigi) {
    if (!picked_) {
        for (Mario* m : {&mario, &luigi}) {
            int left   = pos_.x - 6;
            int right  = pos_.x + 6;
            int top    = pos_.y - 8;
            int bottom = pos_.y + 8;

            if ((pos_.x - m->pos().x) <= 12  and
                (pos_.x - m->pos().x) >= -12  and
                (pos_.y - m->pos().y) <= 15 and
                (pos_.y - m->pos().y) >= -15 ) {
                activated_ = true;
                picked_ = true;
                player_ = m;
                m-> velocidad_extra_x(4);
                break;
            }
        }
    }
    if (picked_ and player_ != NULL) {
        pos_ = player_-> pos();
        mirar_izquierda_ = player_-> mirar_izquierda();
    }

    if (picked_ and contador_ != NULL) {
        if (contador_->finish()) {
            delete contador_;
            contador_ = NULL;
            player_->resetear_velocidad_extra_x();
            activated_ = false;
            paint_ = false;

        } else {
            contador_->update();
            player_-> velocidad_extra_x(4);
        }
    }
}