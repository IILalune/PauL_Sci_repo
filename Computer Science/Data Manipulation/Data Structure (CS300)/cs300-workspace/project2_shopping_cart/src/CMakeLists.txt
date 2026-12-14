add_library(project2_shopping_cart STATIC
    ArrayShoppingCart.cpp
    ArrayShoppingCart.h
    Product.h
    ResizeableArrayBag.h
    ShoppingCartInterface.h
)

target_include_directories(project2_shopping_cart PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(project2_shopping_cart_app
    main.cpp
)

target_link_libraries(project2_shopping_cart_app PRIVATE
    project2_shopping_cart
)
