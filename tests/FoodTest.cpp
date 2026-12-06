#include "Food.h"
#include <gtest/gtest.h>
#include <stdexcept>

TEST(FoodTest, RecalculatesPfcAfterWeightChange)
{
    Food food("Овсянка", 100, 10.0, 4.0, 8.0);
    food.set_weight(150);

    EXPECT_DOUBLE_EQ(food.get_all_protein(), 15.0);
    EXPECT_DOUBLE_EQ(food.get_all_fat(), 6.0);
    EXPECT_DOUBLE_EQ(food.get_all_carbs(), 12.0);
}

TEST(FoodTest, StoresAndUpdatesName)
{
    Food food("Овсянка", 100, 10.0, 4.0, 8.0);
    EXPECT_EQ(food.get_name(), "Овсянка");
    EXPECT_EQ(food.get_weight(), 100);

    food.set_name("Хлопья");
    EXPECT_EQ(food.get_name(), "Хлопья");
}

TEST(FoodTest, RecalculatesPfcAfterChangingValuesPer100Grams)
{
    Food food("Овсянка", 150, 10.0, 4.0, 8.0);
    food.set_PFC(12.0, 2.0, 14.0);

    EXPECT_DOUBLE_EQ(food.get_all_protein(), 18.0);
    EXPECT_DOUBLE_EQ(food.get_all_fat(), 3.0);
    EXPECT_DOUBLE_EQ(food.get_all_carbs(), 21.0);
}

TEST(FoodTest, RejectsInvalidConstructorArguments)
{
    EXPECT_THROW(Food("", 100, 10.0, 4.0, 8.0), std::invalid_argument);
    EXPECT_THROW(Food("Овсянка", 0, 10.0, 4.0, 8.0), std::invalid_argument);
    EXPECT_THROW(Food("Овсянка", 100, -1.0, 4.0, 8.0), std::invalid_argument);
    EXPECT_THROW(Food("Овсянка", 100, 10.0, -1.0, 8.0), std::invalid_argument);
    EXPECT_THROW(Food("Овсянка", 100, 10.0, 4.0, -1.0), std::invalid_argument);
}

TEST(FoodTest, AcceptsZeroNutrients)
{
    Food food("Вода", 150, 0.0, 0.0, 0.0);
    EXPECT_DOUBLE_EQ(food.get_all_protein(), 0.0);
    EXPECT_DOUBLE_EQ(food.get_all_fat(), 0.0);
    EXPECT_DOUBLE_EQ(food.get_all_carbs(), 0.0);

    food.set_PFC(0.0, 0.0, 8.0);
    EXPECT_DOUBLE_EQ(food.get_all_protein(), 0.0);
    EXPECT_DOUBLE_EQ(food.get_all_fat(), 0.0);
    EXPECT_DOUBLE_EQ(food.get_all_carbs(), 12.0);
}

TEST(FoodTest, RejectsNonPositiveWeight)
{
    Food food("Овсянка", 100, 10.0, 4.0, 8.0);
    EXPECT_THROW(food.set_weight(0), std::invalid_argument);
    EXPECT_THROW(food.set_weight(-1), std::invalid_argument);
    EXPECT_EQ(food.get_weight(), 100);
    EXPECT_DOUBLE_EQ(food.get_all_protein(), 10.0);
}

TEST(FoodTest, RejectsEmptyNameAndNegativePfc)
{
    Food food("Овсянка", 100, 10.0, 4.0, 8.0);
    EXPECT_THROW(food.set_name(""), std::invalid_argument);
    EXPECT_THROW(food.set_PFC(-1.0, 4.0, 8.0), std::invalid_argument);
    EXPECT_THROW(food.set_PFC(10.0, -1.0, 8.0), std::invalid_argument);
    EXPECT_THROW(food.set_PFC(10.0, 4.0, -1.0), std::invalid_argument);
    EXPECT_EQ(food.get_name(), "Овсянка");
    EXPECT_DOUBLE_EQ(food.get_all_protein(), 10.0);
    EXPECT_DOUBLE_EQ(food.get_all_fat(), 4.0);
    EXPECT_DOUBLE_EQ(food.get_all_carbs(), 8.0);
}
