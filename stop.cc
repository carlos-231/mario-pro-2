#include "stop.hh"


const int _ = -1;
const int v = pro2::green;
const int r = pro2::red;
const int s = 0xecc49b;
const int b = 0x5e6ddc;
const int y = pro2::yellow;
const int h = pro2::black;
const int g = 0xaaaaaa;
const int w = pro2::white;

const std::vector<std::vector<int>> Stop::stop_ = {
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, _, _, _, _},
    {_, _, _, w, r, r, r, r, w, _, _, _},
    {_, _, w, r, r, r, r, r, r, w, _, _},
    {_, _, w, r, r, r, r, r, r, w, _, _},
    {_, _, w, r, w, w, w, w, r, w, _, _},
    {_, _, w, r, w, w, w, w, r, w, _, _},
    {_, _, w, r, r, r, r, r, r, w, _, _},
    {_, _, w, r, r, r, r, r, r, w, _, _},
    {_, _, _, w, r, r, r, r, w, _, _, _},
    {_, _, _, _, w, w, w, w, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
};


void Stop::paint(pro2::Window& window) const {
    if (picked_) {
        return;
    }
    pro2::Pt top_left = {pos_.x-6, pos_.y - 15};
    paint_sprite(window, top_left, stop_, false);
}

void Stop::update(Mario& mario, Mario& luigi) {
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
                m->stop_other_play(true);
                break;
            }
        }
    }
    if (picked_ and player_ != NULL) {
        pos_ = player_->pos();
    }

    if (picked_ and contador_ != NULL) {
        if (contador_->finish()) {
            delete contador_;
            contador_ = NULL;
            player_->stop_other_play(false);
            activated_ = false;

        } else {
            contador_->update();
            player_->stop_other_play(true);
        }
    }
}