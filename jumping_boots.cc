#include "jumping_boots.hh"


const int _ = -1;
const int v = pro2::green;
const int r = pro2::red;
const int s = 0xecc49b;
const int b = 0x5e6ddc;
const int y = pro2::yellow;
const int h = pro2::black;
const int g = 0xaaaaaa;
const int w = pro2::white;

const std::vector<std::vector<int>> JumpingBoots::jumping_boots_ = {
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, r, r, r, _, _, r, r, r, _, _},
    {_, _, r, r, r, _, _, r, r, r, _, _},
    {_, r, r, r, r, _, _, r, r, r, r, _},
    {w, w, w, w, w, _, _, w, w, w, w, w},
};


void JumpingBoots::paint(pro2::Window& window) const {
    if(!paint_) return;
    pro2::Pt top_left = {pos_.x-6, pos_.y - 15};
    paint_sprite(window, top_left, jumping_boots_, false);
}

void JumpingBoots::update(Mario& mario, Mario& luigi) {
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
                m->modify_jump_value(4);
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
            player_->modify_jump_value(0);
            activated_ = false;
            paint_ = false;

        } else {
            contador_->update();
            player_->modify_jump_value(4);
        }
    }
}