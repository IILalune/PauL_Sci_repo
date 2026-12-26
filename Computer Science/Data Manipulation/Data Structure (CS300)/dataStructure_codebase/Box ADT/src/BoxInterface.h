/** @file BoxInterface.h */

#ifndef BOX_INTERFACE_
#define BOX_INTERFACE_

template <class ItemType>
class BoxInterface {
    public: 
        virtual void setItem(const ItemType& item)  = 0;
        virtual ItemType getItem() const = 0;
        virtual ~BoxInterface() {}
};

#endif // BOX_INTERFACE_