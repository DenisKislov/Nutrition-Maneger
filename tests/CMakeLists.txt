find_package(GTest REQUIRED)

add_executable(nutrition_tests
    FoodTest.cpp
    RecipeTest.cpp
    MealPlanTest.cpp
    PersonTest.cpp
    NutritionItemTest.cpp
)
target_link_libraries(nutrition_tests PRIVATE nutrition GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(nutrition_tests)
