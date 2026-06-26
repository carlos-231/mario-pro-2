#ifndef CONTADOR_HH
#define CONTADOR_HH

#include <iostream>
#include <vector>
#include "platform.hh"
#include "window.hh"
#include "geometry.hh"
#include "utils.hh"

class Contador {
 private:
    int time_;
    int contador_ = 0;
    int frames_ = 0;
    static const std::vector<std::vector<int>> num_1;
    static const std::vector<std::vector<int>> num_2;
    static const std::vector<std::vector<int>> num_3;
    static const std::vector<std::vector<int>> num_4;
    static const std::vector<std::vector<int>> num_5;
    static const std::vector<std::vector<int>> num_6;
    static const std::vector<std::vector<int>> num_7;
    static const std::vector<std::vector<int>> num_8;
    static const std::vector<std::vector<int>> num_9;
    static const std::vector<std::vector<int>> num_0;

 public:
    //creador de contador
    Contador(int time) {
        time_ = time;
    }
    //cuenta cada vez que se hace el update (que es a cada frame), y al llegar a 48 frames, suma uno al contador que es cuando ha pasado un segundo (el juego va a 48 fps)
    void update();

    //solo se usa para el contador principal de game y imprime los sprites correspondiente al tiempo restante (time_ - contador_)
    void paint(pro2::Window& window, pro2::Pt pos);

    // una consultora que dice si ha pasado el tiempo
    bool finish() {
        if (contador_ >= time_) {
            return true;
        }
        return false;
    }
    
};

#endif