#include "Person.h"
#include <gtest/gtest.h>
#include <stdexcept>

namespace
{
Person create_person()
{
    return Person("Денис", 19, 170, 64.9, 130.0, 70.0, 260.0, 2200, MealPlan{});
}
}

TEST(PersonTest, StoresProfileAndDailyGoals)
{
    const Person person = create_person();
    EXPECT_EQ(person.get_name(), "Денис");
    EXPECT_EQ(person.get_age(), 19);
    EXPECT_EQ(person.get_height(), 170);
    EXPECT_DOUBLE_EQ(person.get_plan_protein(), 130.0);
    EXPECT_DOUBLE_EQ(person.get_plan_fat(), 70.0);
    EXPECT_DOUBLE_EQ(person.get_plan_carbs(), 260.0);
    EXPECT_EQ(person.get_plan_cal(), 2200);
}

TEST(PersonTest, CalculatesBmiWithFractionalWeight)
{
    Person person = create_person();
    EXPECT_NEAR(person.get_BMI(), 22.45675, 0.00001);

    person.set_height(180);
    person.set_weight(81.0);
    EXPECT_NEAR(person.get_BMI(), 25.0, 0.00001);
}

TEST(PersonTest, UpdatesProfileAndDailyGoals)
{
    Person person = create_person();
    person.set_name("Иван");
    person.set_age(20);
    person.set_plan_protein(140.0);
    person.set_plan_fat(75.0);
    person.set_plan_carbs(270.0);
    person.set_plan_cal(2300);

    EXPECT_EQ(person.get_name(), "Иван");
    EXPECT_EQ(person.get_age(), 20);
    EXPECT_DOUBLE_EQ(person.get_plan_protein(), 140.0);
    EXPECT_DOUBLE_EQ(person.get_plan_fat(), 75.0);
    EXPECT_DOUBLE_EQ(person.get_plan_carbs(), 270.0);
    EXPECT_EQ(person.get_plan_cal(), 2300);
}

TEST(PersonTest, StoresAndReplacesDailyMealPlan)
{
    MealPlan plan;
    plan.add_recipe(Recipe("Каша", "Сварить", {Food("Овсянка", 100, 10.0, 4.0, 8.0)}));
    Person person("Денис", 19, 170, 64.9, 130.0, 70.0, 260.0, 2200, plan);
    EXPECT_DOUBLE_EQ(person.get_day_recipes().get_all_protein(), 10.0);

    person.set_day_recipes(MealPlan{});
    EXPECT_TRUE(person.get_day_recipes().get_recipes().empty());
}

TEST(PersonTest, RejectsInvalidProfileValues)
{
    Person person = create_person();
    EXPECT_THROW(person.set_name(""), std::invalid_argument);
    EXPECT_THROW(person.set_age(0), std::invalid_argument);
    EXPECT_THROW(person.set_height(0), std::invalid_argument);
    EXPECT_THROW(person.set_weight(0.0), std::invalid_argument);
    EXPECT_EQ(person.get_name(), "Денис");
    EXPECT_EQ(person.get_age(), 19);
    EXPECT_EQ(person.get_height(), 170);
    EXPECT_NEAR(person.get_BMI(), 22.45675, 0.00001);
}

TEST(PersonTest, RejectsNegativeDailyGoals)
{
    Person person = create_person();
    EXPECT_THROW(person.set_plan_protein(-1.0), std::invalid_argument);
    EXPECT_THROW(person.set_plan_fat(-1.0), std::invalid_argument);
    EXPECT_THROW(person.set_plan_carbs(-1.0), std::invalid_argument);
    EXPECT_THROW(person.set_plan_cal(-1), std::invalid_argument);
    EXPECT_DOUBLE_EQ(person.get_plan_protein(), 130.0);
    EXPECT_DOUBLE_EQ(person.get_plan_fat(), 70.0);
    EXPECT_DOUBLE_EQ(person.get_plan_carbs(), 260.0);
    EXPECT_EQ(person.get_plan_cal(), 2200);
}

TEST(PersonTest, RejectsInvalidConstructorArguments)
{
    const MealPlan plan;
    EXPECT_THROW(Person("", 19, 170, 64.9, 130.0, 70.0, 260.0, 2200, plan), std::invalid_argument);
    EXPECT_THROW(Person("Денис", 0, 170, 64.9, 130.0, 70.0, 260.0, 2200, plan), std::invalid_argument);
    EXPECT_THROW(Person("Денис", 19, 0, 64.9, 130.0, 70.0, 260.0, 2200, plan), std::invalid_argument);
    EXPECT_THROW(Person("Денис", 19, 170, 0.0, 130.0, 70.0, 260.0, 2200, plan), std::invalid_argument);
    EXPECT_THROW(Person("Денис", 19, 170, 64.9, -1.0, 70.0, 260.0, 2200, plan), std::invalid_argument);
    EXPECT_THROW(Person("Денис", 19, 170, 64.9, 130.0, -1.0, 260.0, 2200, plan), std::invalid_argument);
    EXPECT_THROW(Person("Денис", 19, 170, 64.9, 130.0, 70.0, -1.0, 2200, plan), std::invalid_argument);
    EXPECT_THROW(Person("Денис", 19, 170, 64.9, 130.0, 70.0, 260.0, -1, plan), std::invalid_argument);
}

TEST(PersonTest, AcceptsZeroDailyGoals)
{
    const Person person("Денис", 19, 170, 64.9, 0.0, 0.0, 0.0, 0, MealPlan{});
    EXPECT_DOUBLE_EQ(person.get_plan_protein(), 0.0);
    EXPECT_DOUBLE_EQ(person.get_plan_fat(), 0.0);
    EXPECT_DOUBLE_EQ(person.get_plan_carbs(), 0.0);
    EXPECT_EQ(person.get_plan_cal(), 0);
}
