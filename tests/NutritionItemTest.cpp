#include "Mealplan.h"
#include "NutritionItem.h"
#include "Person.h"
#include <gtest/gtest.h>

namespace
{
void expect_macros(const NutritionItem& item, double protein, double fat, double carbs)
{
    EXPECT_DOUBLE_EQ(item.get_all_protein(), protein);
    EXPECT_DOUBLE_EQ(item.get_all_fat(), fat);
    EXPECT_DOUBLE_EQ(item.get_all_carbs(), carbs);
}
}

TEST(NutritionItemTest, ReadsFoodRecipeAndPlanThroughSameInterface)
{
    const Food food("Овсянка", 150, 10.0, 4.0, 8.0);
    const Recipe recipe("Каша", "Сварить", {food, Food("Добавка", 50, 20.0, 0.0, 4.0)});
    MealPlan plan;
    plan.add_recipe(recipe);
    plan.add_recipe(recipe);

    expect_macros(food, 15.0, 6.0, 12.0);
    expect_macros(recipe, 25.0, 6.0, 14.0);
    expect_macros(plan, 50.0, 12.0, 28.0);
}

TEST(NutritionItemTest, KeepsStoredPlanWhenOriginalObjectsChange)
{
    Food food("Овсянка", 100, 10.0, 4.0, 8.0);
    Recipe recipe("Каша", "Сварить", {food});
    MealPlan plan;
    plan.add_recipe(recipe);
    const Person person("Денис", 19, 170, 64.9, 130.0, 70.0, 260.0, 2200, plan);

    food.set_weight(200);
    EXPECT_DOUBLE_EQ(recipe.get_all_protein(), 10.0);

    recipe.add_to_compound(food);
    EXPECT_DOUBLE_EQ(plan.get_all_protein(), 10.0);

    plan.delete_from_recipes(1);
    MealPlan stored_plan = person.get_day_recipes();
    expect_macros(stored_plan, 10.0, 4.0, 8.0);
    EXPECT_EQ(stored_plan.get_cal(), 108);

    stored_plan.delete_from_recipes(1);
    EXPECT_DOUBLE_EQ(person.get_day_recipes().get_all_protein(), 10.0);
}
