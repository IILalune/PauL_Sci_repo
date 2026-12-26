/**@file ToyBox.cpp */ 

#include "ToyBox.h"

template<class ItemType>
ToyBox<ItemType>:: ToyBox() 
    : boxColor(BLACK) {
}

template<class ItemType> 
ToyBox<ItemType>::ToyBox(const Color& color) {
    boxColor = color;
}

template<class ItemType>
ToyBox<ItemType>::ToyBox(const Color& color, const ItemType& item)
    : PlainBox<ItemType>(item),
      boxColor(color) {
}

template<class ItemType>
Color ToyBox<ItemType>::getColor() const {
    return boxColor;
}

template<class ItemType>
void ToyBox<ItemType>::setColor(const Color& color) {
    boxColor = color;
}