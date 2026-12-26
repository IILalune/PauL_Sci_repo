/** @file ToyBox.h */

#ifndef TOY_BOX_H_
#define TOY_BOX_H_

#include "PlainBox.h"
enum Color {BLACK, RED, BLUE, GREEN, YELLOW, WHITE};

template<class ItemType>

class ToyBox : public PlainBox<ItemType> {
    private: 
        Color boxColor;

    public:
        ToyBox();
        ToyBox(const Color& color);
        ToyBox(const Color& color, const ItemType& item);
        Color getColor() const;
        void setColor(const Color& color);
};

#include "ToyBox.cpp"
#endif // TOY_BOX_H_