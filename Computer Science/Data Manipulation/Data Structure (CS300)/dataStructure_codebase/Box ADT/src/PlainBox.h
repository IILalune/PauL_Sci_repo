/** file PlainBox.h */
#ifndef PLAIN_BOX_    
#define PLAIN_BOX_
#include "BoxInterface.h"

template<class ItemType>

class PlainBox : public BoxInterface<ItemType> {
    private:
        ItemType item;

    public: 
        PlainBox();
        PlainBox(const ItemType& item);
        virtual void setItem(const ItemType& item) override;
        ItemType getItem() const override;
     
};

#include "PlainBox.cpp"
#endif  // PLAIN_BOX_


