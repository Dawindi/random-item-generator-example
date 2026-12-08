add_library(item_generator STATIC
    base_item.cc
    base_item.h
    interface_item.h
    item.h
    item_builder.cc
    item_builder.h
    item_builder_base.h
    item_factory.cc
    item_factory.h
    item_serialization.cc
    item_serialization.h
    weapon_item.cc
    weapon_item.h
    weapon_item_builder.cc
    weapon_item_builder.h
    armor_item.cc
    armor_item.h
    armor_item_builder.cc
    armor_item_builder.h
)

target_include_directories(item_generator PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
add_library(item_generator::item_generator ALIAS item_generator)

add_subdirectory(item_data_types)
add_subdirectory(item_preset)

target_link_libraries(item_generator
    PUBLIC
        uuid::uuid
        nlohmann_json::nlohmann_json
        OpenSSL::Crypto
        item_data_types::item_data_types
        item_preset::item_preset
)

if(BUILD_TESTS)
    add_subdirectory(test)
endif()
