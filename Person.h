#pragma once
#include<string>
#include"Mealplan.h"

/// @file
/// @brief user profile.

/// @brief profile and plan.
class Person
{
    std::string name;
    int age;
    int height;
    double weight;
    double plan_protein;
    double plan_fat;
    double plan_carbs;
    int plan_cal;
    MealPlan day_recipes;

    public:
    /// @brief change name.
    /// @param n new name.
    /// @throws std::invalid_argument no name.
    void set_name(std::string n);
    /// @brief change age.
    /// @param a age.
    /// @throws std::invalid_argument age ≤ 0.
    void set_age(int a);
    /// @brief change height.
    /// @param h height sm.
    /// @throws std::invalid_argument height ≤ 0.
    void set_height(int h);
    /// @brief change weight.
    /// @param w weight, kg.
    /// @throws std::invalid_argument weight ≤ 0.
    void set_weight(double w);
    /// @brief plan protein.
    /// @param p plan, g.
    /// @throws std::invalid_argument negative plan.
    void set_plan_protein(double p);
    /// @brief fat plan.
    /// @param f plan, g.
    /// @throws std::invalid_argument negative plan.
    void set_plan_fat(double f);
    /// @brief carbs plan.
    /// @param c plan, g.
    /// @throws std::invalid_argument negative plan.
    void set_plan_carbs(double c);
    /// @brief calories plan.
    /// @param cl calories plan.
    /// @throws std::invalid_argument negative plan.
    void set_plan_cal(int cl);
    /// @brief change plna.
    /// @param dr plan on day.
    void set_day_recipes(MealPlan dr);
    /// @return name.
    std::string get_name()const;
    /// @return age.
    int get_age()const;
    /// @return height, sm.
    int get_height()const;
    /// @return plan proteins, g.
    double get_plan_protein()const;
    /// @return plan fat, g.
    double get_plan_fat()const;
    /// @return plan carbs, g.
    double get_plan_carbs()const;
    /// @return plan, calories.
    int get_plan_cal()const;
    /// @return copy plan.
    MealPlan get_day_recipes()const;
    /// @return BMI, rg/m².
    double get_BMI();
    /// @brief create profile.
    /// @param name name.
    /// @param age age.
    /// @param height height, sm.
    /// @param weight weight, kg.
    /// @param plan_protein plan protein, g.
    /// @param plan_fat plan fat, g.
    /// @param plan_carbs plan carbs, g.
    /// @param plan_cal plan calories.
    /// @param day_recipes plan recipe on day.
    /// @throws std::invalid_argument.
    Person(std::string name, int age, int height, double weight, double plan_protein, double plan_fat,
           double plan_carbs, int plan_cal, MealPlan day_recipes);
};
