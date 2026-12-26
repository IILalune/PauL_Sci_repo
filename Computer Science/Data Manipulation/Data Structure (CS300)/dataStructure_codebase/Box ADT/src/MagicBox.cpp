/** @file MagicBox.cpp */

#include "MagicBox.h"

template<class ItemType>
MagicBox<ItemType>::MagicBox()
    :   firstItemStored(false) {
}

template<class ItemType>
MagicBox<ItemType>::MagicBox(const ItemType& item) 
    :   firstItemStored(false) {
    setItem(item);
}

template<class ItemType>
void MagicBox<ItemType>::setItem(const ItemType& item) {
    if (!firstItemStored) {
        PlainBox<ItemType>::setItem(item);
    }
    firstItemStored = true;
}