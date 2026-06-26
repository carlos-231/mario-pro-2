#ifndef FINDER_HH
#define FINDER_HH

#include <set>
#include "geometry.hh"

template <class T>
class Finder {
private:
    //Dividimos el espacio en una matriz de sets 10x10 subventanas
    std::set<const T*> subventanas[10][10];
    
    //traduce las coordenadas de un rectangulo al indice de la subventana correspondiente
    void traducir_coordenadas(const pro2::Rect& rect, int& top, int& bottom, int& left, int& right) const {
        left = std::max(0, rect.left/2000);
        right = std::min(9, rect.right/2000);
        top = std::max(0, rect.top/2000);
        bottom = std::min(9, rect.bottom/2000);
    }
    
public:

    Finder() {
    }
    
    void add(const T* t) {
        pro2::Rect rec = t->get_rect();
        int top, bottom, left, right;
        traducir_coordenadas(rec, top, bottom, left, right);
                
        for (int i = top; i <= bottom; ++i) {
            for (int j = left; j <= right; ++j) {
                        subventanas[i][j].insert(t);
            }
        }    
    }
    
    void update(const T* t) {
        for (int i = 0; i < 10; ++i) {
            for (int j = 0; j < 10; ++j) {
                subventanas[i][j].erase(t);
            }
        }
        add(t);
    }
    
    void remove(const T* t) {
        pro2::Rect rec = t->get_rect();
        int top, bottom, left, right;
        traducir_coordenadas(rec, top, bottom, left, right);
        for (int i = top; i <= bottom; ++i) {
            for (int j = left; j <= right; ++j) {
                subventanas[i][j].erase(t);
            }
        }
    }
    
    std::set<const T*> query(pro2::Rect qrect) const {
        std::set<const T*> objects;
        int top, bottom, left, right;
        traducir_coordenadas(qrect, top, bottom, left, right);
        
        for (int i = top; i <= bottom; ++i) {
            for (int j = left; j <= right; ++j) {
                for (const T* object : subventanas[i][j]) {
                    pro2::Rect rec = object->get_rect();
                    if (rec.right >= qrect.left and qrect.right >= rec.left and rec.bottom >= qrect.top and qrect.bottom >= rec.top) {
                        objects.insert(object);
                    }
                }
            }
        }
        return objects;
    }
};

#endif