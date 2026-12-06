#include "Mealplan.h"
#include <gtest/gtest.h>
#include <stdexcept>

TEST(MealPlanTest, EmptyPlanHasZeroTotals)
{
    MealPlan plan;
    EXPECT_TRUE(plan.get_recipes().empty());
    EXPECT_DOUBLE_EQ(plan.get_all_protein(), 0.0);
    EXPECT_DOUBLE_EQ(plan.get_all_fat(), 0.0);
    EXPECT_DOUBLE_EQ(plan.get_all_carbs(), 0.0);
    EXPECT_EQ(plan.get_cal(), 0);
}

TEST(MealPlanTest, SumsDifferentRecipesAndUpdatesAfterRemoval)
{
    const Recipe oats("Каша", "Сварить", {Food("Овсянка", 150, 10.0, 4.0, 8.0)});
    const Recipe side("Добавка", "Смешать", {Food("Продукт", 50, 20.0, 0.0, 4.0)});
    MealPlan plan;
    plan.add_recipe(oats);
    plan.add_recipe(side);

    ASSERT_EQ(plan.get_recipes().size(), 2u);
    EXPECT_EQ(plan.get_recipes().front().get_name(), "Каша");
    EXPECT_DOUBLE_EQ(plan.get_all_protein(), 25.0);
    EXPECT_DOUBLE_EQ(plan.get_all_fat(), 6.0);
    EXPECT_DOUBLE_EQ(plan.get_all_carbs(), 14.0);
    EXPECT_EQ(plan.get_cal(), 210);

    plan.delete_from_recipes(1);
    ASSERT_EQ(plan.get_recipes().size(), 1u);
    EXPECT_EQ(plan.get_recipes().front().get_name(), "Добавка");
    EXPECT_DOUBLE_EQ(plan.get_all_protein(), 10.0);
    EXPECT_EQ(plan.get_cal(), 48);

    plan.delete_from_recipes(1);
    EXPECT_TRUE(plan.get_recipes().empty());
    EXPECT_EQ(plan.get_cal(), 0);
}

TEST(MealPlanTest, CountsRepeatedRecipeAsTwoPortions)
{
    const Recipe recipe("Каша", "Сварить", {Food("Овсянка", 100, 10.0, 4.0, 8.0)});
    MealPlan plan;
    plan.add_recipe(recipe);
    plan.add_recipe(recipe);
    EXPECT_EQ(plan.get_recipes().size(), 2u);
    EXPECT_EQ(plan.get_cal(), 216);
}

TEST(MealPlanTest, RejectsPositionsOutsideRecipeList)
{
    MealPlan plan;
    EXPECT_THROW(plan.delete_from_recipes(1), std::invalid_argument);
    plan.add_recipe(Recipe("Каша", "Сварить", {Food("Овсянка", 100, 10.0, 4.0, 8.0)}));
    EXPECT_THROW(plan.delete_from_recipes(0), std::invalid_argument);
    EXPECT_THROW(plan.delete_from_recipes(2), std::invalid_argument);
    EXPECT_EQ(plan.get_recipes().size(), 1u);
    EXPECT_EQ(plan.get_cal(), 108);
}

TEST(MealPlanTest, RemovesRecipeAtRequestedPosition)
{
    MealPlan plan;
    plan.add_recipe(Recipe("Каша", "Сварить", {Food("Овсянка", 100, 10.0, 4.0, 8.0)}));
    plan.add_recipe(Recipe("Добавка", "Смешать", {Food("Продукт", 100, 20.0, 0.0, 0.0)}));

    plan.delete_from_recipes(2);

    ASSERT_EQ(plan.get_recipes().size(), 1u);
    EXPECT_EQ(plan.get_recipes().front().get_name(), "Каша");
    EXPECT_DOUBLE_EQ(plan.get_all_protein(), 10.0);
    EXPECT_EQ(plan.get_cal(), 108);
}

TEST(MealPlanTest, TruncatesCaloriesAfterSummingPortions)
{
    const Recipe recipe("Блюдо", "Приготовить", {Food("Продукт", 125, 1.0, 3.0, 1.0)});
    EXPECT_EQ(recipe.get_cal(), 43);

    MealPlan plan;
    plan.add_recipe(recipe);
    plan.add_recipe(recipe);

    EXPECT_EQ(plan.get_cal(), 87);
}
