#include "contador.hh"
using namespace pro2;
const int b = black;
const int _ = transparent;

const std::vector<std::vector<int>> Contador::num_0 = {
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _}
};

const std::vector<std::vector<int>> Contador::num_1 = {
    {_, _, _, _, _, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, b, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, b, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, b, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _}
};

const std::vector<std::vector<int>> Contador::num_2 = {
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, b, b, b, _},
    {_, _, _, _, _, _, _, _, _, _, _, b, b, b, _, _},
    {_, _, _, _, _, _, _, _, _, _, b, b, b, _, _, _},
    {_, _, _, _, _, _, _, _, b, b, b, _, _, _, _, _},
    {_, _, _, _, _, _, _, b, b, b, _, _, _, _, _, _},
    {_, _, _, _, _, _, b, b, b, _, _, _, _, _, _, _},
    {_, _, _, _, _, b, b, b, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, b, b, b, _, _, _, _, _, _, _, _, _, _},
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, b, b},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b}
};

const std::vector<std::vector<int>> Contador::num_3 = {
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, b, b, b, _},
    {_, _, _, _, _, _, _, _, b, b, b, b, b, b, _, _},
    {_, _, _, _, _, _, _, _, b, b, b, b, b, b, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, b, b, b, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _}
};

const std::vector<std::vector<int>> Contador::num_4 = {
    {_, _, _, _, _, _, _, b, b, b, _, _, _, _, _, _},
    {_, _, _, _, _, b, b, b, b, b, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, b, b, b, _, _, _, _, _, _},
    {_, _, _, b, b, _, _, b, b, b, _, _, _, _, _, _},
    {_, _, b, b, _, _, _, b, b, b, _, _, _, _, _, _},
    {_, b, b, _, _, _, b, b, b, b, _, _, _, _, _, _},
    {b, b, _, _, _, b, b, b, b, b, _, _, _, _, _, _},
    {b, b, _, _, b, b, b, b, b, b, _, _, _, _, _, _},
    {b, b, b, b, b, b, b, b, b, b, b, b, _, _, _, _},
    {b, b, b, b, b, b, b, b, b, b, b, b, _, _, _, _},
    {_, _, _, _, _, _, _, b, b, b, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, b, b, b, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, b, b, b, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, b, b, b, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, b, b, b, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _}
};

const std::vector<std::vector<int>> Contador::num_5 = {
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {b, b, b, _, _, _, _, _, _, _, _, _, _, _, _, _},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
    {b, b, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _}
};

const std::vector<std::vector<int>> Contador::num_6 = {
    {_, _, _, _, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {_, b, b, b, _, _, _, _, _, _, _, _, _, _, _, _},
    {b, b, b, _, _, _, _, _, _, _, _, _, _, _, _, _},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
    {b, b, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _}
};

const std::vector<std::vector<int>> Contador::num_7 = {
    {b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b},
    {b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, b, b, b, _},
    {_, _, _, _, _, _, _, _, _, _, _, b, b, b, _, _},
    {_, _, _, _, _, _, _, _, _, _, b, b, b, _, _, _},
    {_, _, _, _, _, _, _, _, _, b, b, b, _, _, _, _},
    {_, _, _, _, _, _, _, _, b, b, b, _, _, _, _, _},
    {_, _, _, _, _, _, _, b, b, b, _, _, _, _, _, _},
    {_, _, _, _, _, _, b, b, b, _, _, _, _, _, _, _},
    {_, _, _, _, _, b, b, b, _, _, _, _, _, _, _, _},
    {_, _, _, _, b, b, b, _, _, _, _, _, _, _, _, _},
    {_, _, _, b, b, b, _, _, _, _, _, _, _, _, _, _},
    {_, _, b, b, b, _, _, _, _, _, _, _, _, _, _, _},
    {_, b, b, b, _, _, _, _, _, _, _, _, _, _, _, _},
    {b, b, b, _, _, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _}
};

const std::vector<std::vector<int>> Contador::num_8 = {
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _}
};

const std::vector<std::vector<int>> Contador::num_9 = {
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b},
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, _, _, _, _, _, _, _, _, _, _, _, b, b, b},
    {b, b, b, _, _, _, _, _, _, _, _, _, b, b, b, b},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {_, _, b, b, b, b, b, b, b, b, b, b, b, b, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _}
};

    void Contador::update() { 
        frames_++;
        if (frames_ >= 48) {
            contador_ += 1;
            frames_ = 0;
        }
    }

    void Contador::paint(pro2::Window& window, pro2::Pt pos) {
        int time = time_ - contador_;
         // para evitar que se muestren numeros negativos
        if (time < 0) {
            time = 0;
        }
        int unidades = time % 10;
        int decenas = (time / 10) % 10;

        const std::vector<std::vector<int>>* left_;
        const std::vector<std::vector<int>>* right_;

        // Decenas
        if (decenas == 0) left_ = &Contador::num_0;
        else if (decenas == 1) left_ = &Contador::num_1;
        else if (decenas == 2) left_ = &Contador::num_2;
        else if (decenas == 3) left_ = &Contador::num_3;
        else if (decenas == 4) left_ = &Contador::num_4;
        else if (decenas == 5) left_ = &Contador::num_5;
        else if (decenas == 6) left_ = &Contador::num_6;
        else if (decenas == 7) left_ = &Contador::num_7;
        else if (decenas == 8) left_ = &Contador::num_8;
        else if (decenas == 9) left_ = &Contador::num_9;
        else left_ = &Contador::num_0;

        // Unidades
        if (unidades == 0) right_ = &Contador::num_0;
        else if (unidades == 1) right_ = &Contador::num_1;
        else if (unidades == 2) right_ = &Contador::num_2;
        else if (unidades == 3) right_ = &Contador::num_3;
        else if (unidades == 4) right_ = &Contador::num_4;
        else if (unidades == 5) right_ = &Contador::num_5;
        else if (unidades == 6) right_ = &Contador::num_6;
        else if (unidades == 7) right_ = &Contador::num_7;
        else if (unidades == 8) right_ = &Contador::num_8;
        else if (unidades == 9) right_ = &Contador::num_9;
        else right_ = &Contador::num_0;

        pro2::paint_sprite(window, {pos.x -10, pos.y}, *left_, false);
        pro2::paint_sprite(window, {pos.x +10, pos.y}, *right_, false);
    }
