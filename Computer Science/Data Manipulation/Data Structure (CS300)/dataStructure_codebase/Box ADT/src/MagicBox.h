/** @file MagicBox.h */

#ifndef MAGIC_BOX_H
#define MAGIC_BOX_H

#include "PlainBox.h"
template<class ItemType>

class MagicBox : public PlainBox<ItemType> {
    private:
        bool firstItemStored;

    public:
        MagicBox();
        MagicBox(const ItemType& item);
        void setItem(const ItemType& item) override;
};

#include "MagicBox.cpp"
#endif // MAGIC_BOX_H