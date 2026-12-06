cmake_minimum_required(VERSION 3.20)
project(NutritionManager LANGUAGES CXX)
add_library(nutrition STATIC
    Food.cpp
    Recipe.cpp
    Mealplan.cpp
    Person.cpp
)
target_compile_features(nutrition PUBLIC cxx_std_17)
target_include_directories(nutrition PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

option(BUILD_TESTING "Build nutrition tests" OFF)
if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()

option(BUILD_GUI "Build the Qt Widgets application" OFF)

if(BUILD_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    add_executable(nutrition_app MACOSX_BUNDLE main.cpp)
    target_link_libraries(nutrition_app PRIVATE nutrition Qt6::Widgets)
endif()