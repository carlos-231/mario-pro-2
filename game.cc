#include "game.hh"
using namespace pro2;

Game::Game(int width, int height)
    : mario_({width / 2, 150}, Keys::Up, Keys::Left, Keys::Right, false),
     luigi_({width / 2, 150}, Keys::W, Keys::A, Keys::D, true),
     contador_(90),
      platforms_{
          Platform(100, 300, 250, 261),
          Platform(0, 2200, 350, 366),
          Platform(0, 100, 300, 311)
      },
     
      finished_(false),
      pausa_(false) 
      {
    
    for (int i = 1; i < 26; i++) {
        platforms_.push_back(Platform(225 + i * 75, 250 + i * 75, 250, 261));
        platforms_.push_back(Platform(250 + i * 75, 275 + i * 75, 200, 211));
        platforms_.push_back(Platform(225 + i * 75, 250 + i * 75, 150, 161));
        platforms_.push_back(Platform(250 + i * 75, 275 + i * 75, 100, 111));
        platforms_.push_back(Platform(225 + i * 75, 250 + i * 75, 50, 61));
        platforms_.push_back(Platform(250 + i * 75, 275 + i * 75, 0, 11));

        coin_.push_back(Coin({237 + i * 75, 250}));
        coin_.push_back(Coin({262 + i * 75, 200}));
        coin_.push_back(Coin({237 + i * 75, 150}));
        coin_.push_back(Coin({262 + i * 75, 100}));
        coin_.push_back(Coin({237 + i * 75, 50}));
        coin_.push_back(Coin({262 + i * 75, 0}));

    };
    //Añadimos las plataformas al finder
    for (const auto& platform : platforms_) {
            platform_finder_.add(&platform);
        };

    for (int i = 0; i < 10; i++) {
        lucky_blocks_.push_back(LuckyBlock(pro2::Pt{200 + i * 200, 307}, platforms_, platform_finder_));
    }

    //Añadimos los lucky blocks al finder
    for (const auto& lucky_block : lucky_blocks_) {
            lucky_block_finder_.add(&lucky_block);
        };
    
    //Añadimos las monedas al finder
    for (const auto& coin : coin_) {
            coin_finder_.add(&coin);
        };
}
    

    

void Game::process_keys(pro2::Window& window) {
    if (window.is_key_down(Keys::Escape)) {
        finished_ = true;
        return;
    }
    if (window.was_key_pressed(Keys::P)) {
        pausa_ = !pausa_;
     }
}

void Game::update_objects(pro2::Window& window) {
    // cuando el contador llega a 0, se acaba el juego
    if (!contador_.finish()) { 
        contador_.update();
    }
    if (contador_.finish()) {
        finished_ = true;
    }

    if (!luigi_.stop_other_player()) {
        mario_.update(window, platforms_, coin_, coin_finder_, mario_, luigi_, finished_);
    }
    if (!mario_.stop_other_player()) {
        luigi_.update(window, platforms_, coin_, coin_finder_, mario_, luigi_, finished_);
    }

    // hacemos update de todos los luky blocks en pantalla
    for (auto& lucky_block : lucky_blocks_) {
        lucky_block.update(mario_, luigi_, jumping_boots_, jumping_boots_finder_, magnet_, magnet_finder_, star_, star_finder_, stop_, stop_finder_, super_coins_, super_coin_finder_);
    }

    // actualizamos el objeto y si el objeto esta desactivado (se ha acabado el tiempo de uso) y esta recogido, lo eliminamos.
    for (auto it = jumping_boots_.begin(); it != jumping_boots_.end(); ) {
        if (it != jumping_boots_.end()) { 
            it->update(mario_, luigi_);
            if (!it->is_activated() and it->is_picked()) {
                jumping_boots_finder_.remove(&(*it));
                it = jumping_boots_.erase(it);
            } else {
                ++it;
            }
        }
    }

    // actualizamos el objeto y si el objeto esta desactivado (se ha acabado el tiempo de uso) y esta recogido, lo eliminamos.
     for (auto it = stop_.begin(); it != stop_.end(); ) {
        if (it != stop_.end()) { 
            it->update(mario_, luigi_);
            if (!it->is_activated() and it->is_picked()) {
                stop_finder_.remove(&(*it));
                it = stop_.erase(it);
            } else {
                ++it;
            }
        }
    }

    // actualizamos el objeto y si el objeto esta desactivado (se ha acabado el tiempo de uso) y esta recogido, lo eliminamos.
    for (auto it = magnet_.begin(); it != magnet_.end(); ) {
        if (it != magnet_.end()) {  
            it->update(mario_, luigi_);
            if (!it->is_activated() and it->is_picked()) {
                magnet_finder_.remove(&(*it));
                it = magnet_.erase(it);
            } else {
                ++it;
            }
        }
    }

    // actualizamos el objeto y si el objeto esta desactivado (se ha acabado el tiempo de uso) y esta recogido, lo eliminamos.
    for (auto it = star_.begin(); it != star_.end(); ) {
        if (it != star_.end()) {
            it->update(mario_, luigi_);
            if (!it->is_activated() and it->is_picked()) {
                star_finder_.remove(&(*it));
                it = star_.erase(it);
            } else {
                ++it;
            }
        }
    }

    // actualizamos el objeto y si el objeto, en este caso siempre esta desactivado asi que si esta recogido, lo eliminamos.
    for (auto it = super_coins_.begin(); it != super_coins_.end(); ) {
        if (it != super_coins_.end()) {
            it->update(mario_, luigi_);
            if (it->is_picked()) {
                super_coin_finder_.remove(&(*it));
                it = super_coins_.erase(it);
            } else {
                ++it;
            }
        }
    }
}


void Game::update_camera(pro2::Window& window) {


    // la camara esta centrada en el putno medio entre mario y luigi
    Pt pos = mario_.pos();
    Pt pos2 = luigi_.pos();
    pos.x = (pos.x + pos2.x) / 2;
    pos.y = (pos.y + pos2.y) / 2;
    pos.x -= window.width()/2;
    pos.y -= window.height()/2;


    window.set_camera_topleft(pos);
}      

void Game::update(pro2::Window& window) {
    process_keys(window);
    if (!pausa_) {
        update_objects(window);
        update_camera(window);
    }
}
void Game::paint(pro2::Window& window) {
    window.clear(sky_blue);

    pro2::Rect visible = window.camera_rect();
    
    //pinta la lista de plataformas visibles
    for (const Platform* p : platform_finder_.query(visible)) {
        p->paint(window);
    }
    
    // Pinta la lista de monedas visibles
    for (const Coin* c : coin_finder_.query(window.camera_rect())) {
        c->paint(window);
    }

    // Pinta la lista de LuckyBlocks visibles
    for (const LuckyBlock* c : lucky_block_finder_.query(window.camera_rect())) {
        c->paint(window);
    }

    // Pintamos a mario y a luigi
    mario_.paint(window);
    luigi_.paint(window);


    // Pinta la lista de jumping_boots visibles
    for (const JumpingBoots* c : jumping_boots_finder_.query(window.camera_rect())) {
        c->paint(window);
    }
    // Pinta la lista de magnets visibles
    for (const Magnet* c : magnet_finder_.query(window.camera_rect())) {
        c->paint(window);
    }
    // Pinta la lista de stars visibles
    for (const Star* c : star_finder_.query(window.camera_rect())) {
        c->paint(window);
    }
    // Pinta la lista de stops visibles
    for (const Stop* c : stop_finder_.query(window.camera_rect())) {
        c->paint(window);
    }
    // Pinta la lista de super coins visibles
    for (const SuperCoin* c : super_coin_finder_.query(window.camera_rect())) {
        c->paint(window);
    }


    //calcula la posicion donde pintar el contador
    Pt pos = mario_.pos();
    Pt pos2 = luigi_.pos();
    pos.x = (pos.x + pos2.x) / 2;
    pos.y = (pos.y + pos2.y) / 2;
    pos.y -= 150;

    // se pinta el contador en la parte superior de la pantalla centrado
    contador_.paint(window, {pos});


}
