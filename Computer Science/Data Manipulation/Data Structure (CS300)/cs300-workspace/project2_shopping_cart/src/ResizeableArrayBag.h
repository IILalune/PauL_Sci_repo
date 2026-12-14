/** @file ResizeableArrayBag.h*/
#ifndef RESIZABLE_ARRAY_BAG_H_
#define RESIZABLE_ARRAY_BAG_H_

#include <vector>

template <class ItemType> 
class ResizeableArrayBag {
    public:
        /** @brief Create an empty resizeable array bag */
        ResizeableArrayBag();

        ~ResizeableArrayBag();
        
        /**
        * @brief Adds an item to the bag.
        * @param item The item to add.
        * @return true if the item was added successfully.
        */
        bool add(const ItemType& item);

        /**
        * @brief Removes an item from the bag.
        * @param item The item to remove.
        * @return true if the item was removed successfully.
        */
        bool remove(const ItemType& item);

        bool removeAt(int index);
        
        /** 
         * @brief Check if the array bag is empty
         * @return true if the bag is empty. 
         */
        bool isEmpty() const;

        /** 
        * @brief Get the size of the bag
        * @return The number of items currently in the bag. 
        */
        int getCurrentSize() const;

        /** @brief Removes all items from the bag. */
        void clear();

         /**
        * @param target The item to search for.
        * @return true if the bag contains the target item.
        */
        bool contains(const ItemType& target) const;

        /**
        * @brief Counting the number of time the search target occurs in the bag
        * @param target The item to count.
        * @return The number of times the target appears in the bag.
        */
        int getFrequencyOf(const ItemType& target) const;

        /** 
         * @brief Convert the bag into a vector
         * @return A vector containing the items in the bag. 
         * */
        std::vector<ItemType> toVector() const;

        /**
        * @brief Get an item in the bag.
        * @return A random item in the bag.
        */
        ItemType getNext() const;

        /**
        * @brief Removes a randomly selected item from the bag.
        * @return true if an item was removed.
        */
        bool removeNext();

    
    private: 
    static const int CAPACITY = 7;

    int itemCount;
    int maxItems;
    ItemType* items;
    
    int getIndexOf(const ItemType& target) const;
    void resizeArray();
};

#include "ResizeableArrayBag.cpp"

#endif  // RESIZABLE_ARRAY_BAG_H_
