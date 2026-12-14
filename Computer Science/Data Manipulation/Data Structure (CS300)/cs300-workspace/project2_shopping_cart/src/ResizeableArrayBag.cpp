/** @file ResizeableArrayBag.cpp */

#ifndef RESIZEABLE_ARRAY_BAG_CPP_
#define RESIZEABLE_ARRAY_BAG_CPP_

#include <cstdlib>

template<class ItemType>
ResizeableArrayBag<ItemType>::ResizeableArrayBag() {
    itemCount = 0;
    maxItems = CAPACITY;
    items = new ItemType[maxItems];
}

template<class ItemType>
ResizeableArrayBag<ItemType>::~ResizeableArrayBag() {
    delete[] items;
}

template<class ItemType>
bool ResizeableArrayBag<ItemType>::add(const ItemType& item) {
    if (itemCount == maxItems) {
        resizeArray();
    }

    items[itemCount] = item;
    itemCount++;
    return true;
}

template<class ItemType>
bool ResizeableArrayBag<ItemType>::remove(const ItemType& item) {
    int index = getIndexOf(item);

    if (index == -1) {
        return false;
    }

    return removeAt(index);
}

template<class ItemType>
bool ResizeableArrayBag<ItemType>::removeAt(int index) {
    if (index < 0 || index >= itemCount) {
        return false;
    }

    items[index] = items[itemCount - 1];
    itemCount--;
    return true;
}

template<class ItemType>
bool ResizeableArrayBag<ItemType>::isEmpty() const {
    return itemCount == 0;
}

template<class ItemType>
int ResizeableArrayBag<ItemType>::getCurrentSize() const {
    return itemCount;
}

template<class ItemType>
void ResizeableArrayBag<ItemType>::clear() {
    itemCount = 0;
}

template<class ItemType>
bool ResizeableArrayBag<ItemType>::contains(const ItemType& target) const {
    return getIndexOf(target) != -1;
}

template<class ItemType>
int ResizeableArrayBag<ItemType>::getFrequencyOf(const ItemType& target) const {
    int frequency = 0;

    for (int i = 0; i < itemCount; i++) {
        if (items[i] == target) {
            frequency++;
        }
    }

    return frequency;
}

template<class ItemType>
std::vector<ItemType> ResizeableArrayBag<ItemType>::toVector() const {
    std::vector<ItemType> result;

    for (int i = 0; i < itemCount; i++) {
        result.push_back(items[i]);
    }

    return result;
}

template<class ItemType>
ItemType ResizeableArrayBag<ItemType>::getNext() const {
    if (isEmpty()) {
        return ItemType();
    }

    int randomIndex = rand() % itemCount;
    return items[randomIndex];
}

template<class ItemType>
bool ResizeableArrayBag<ItemType>::removeNext() {
    if (isEmpty()) {
        return false;
    }

    int randomIndex = rand() % itemCount;
    items[randomIndex] = items[itemCount - 1];
    itemCount--;
    return true;
}

template<class ItemType>
int ResizeableArrayBag<ItemType>::getIndexOf(const ItemType& target) const {
    for (int i = 0; i < itemCount; i++) {
        if (items[i] == target) {
            return i;
        }
    }

    return -1;
}

template<class ItemType>
void ResizeableArrayBag<ItemType>::resizeArray() {
    int newCapacity = maxItems * 2;
    ItemType* newItems = new ItemType[newCapacity];

    for (int i = 0; i < itemCount; i++) {
        newItems[i] = items[i];
    }

    delete[] items;
    items = newItems;
    maxItems = newCapacity;
}

#endif  // RESIZEABLE_ARRAY_BAG_CPP_
