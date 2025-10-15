
file(GLOB_RECURSE SOURCES
        "*.c"
        "*.cpp"
)

file(GLOB_RECURSE HEADER_PATHS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "*.hpp" "*.h" "*/*.hpp" "*/*.h" )

set(INCLUDE_DIR ".")


foreach (header ${HEADER_PATHS})
    get_filename_component(dir "${header}" DIRECTORY)
    message("Processing header: ${header} in directory: ${dir}")
    list(APPEND INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/${dir}")
endforeach ()


set(KCONFIG Kconfig.projbuild)

list(REMOVE_DUPLICATES INCLUDE_DIR)

idf_component_register(
        SRCS ${SOURCES}
        INCLUDE_DIRS ${INCLUDE_DIR}
        REQUIRES nvs_flash esp_driver_gpio esp_event lvgl esp_adc esp_wifi mqtt
)


if (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/CMakeListsConfigurations.txt)
    include(${CMAKE_CURRENT_SOURCE_DIR}/CMakeListsConfigurations.txt)
    message(STATUS "Using user-defined CMakeListsConfigurations.txt for configuration.")
else ()
    message(WARNING "No CMakeListsConfigurations.txt found, using default configuration.")
endif ()

if (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/CMakeListsUser.txt)
    include(${CMAKE_CURRENT_SOURCE_DIR}/CMakeListsUser.txt)
    message(STATUS "Using user-defined CMakeListsUser.txt for configuration.")
else ()
    message(WARNING "No CMakeListsUser.txt found, using default configuration.")
endif ()