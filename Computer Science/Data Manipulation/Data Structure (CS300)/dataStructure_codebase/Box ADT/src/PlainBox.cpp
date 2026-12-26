/** @file PlainBox.cpp */
#include "PlainBox.h"

template<class ItemType>
PlainBox<ItemType>::PlainBox() {}

template<class ItemType>
PlainBox<ItemType>::PlainBox(const ItemType& item) {
    this->item = item;
}

template<class ItemType>
void PlainBox<ItemType>::setItem(const ItemType& item) {
    this->item = item;
}

template<class ItemType>
ItemType PlainBox<ItemType>::getItem() const {
    return item;
}