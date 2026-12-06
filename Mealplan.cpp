#include"Mealplan.h"
#include<stdexcept>
#include<iterator>

//сеттеры
void MealPlan::recalculate_pfc()
{
    protein = 0.0;
    fat = 0.0;
    carbs = 0.0;
    for(const Recipe &x:recipes)
    {
        protein = protein + x.get_all_protein();
        fat = fat + x.get_all_fat();
        carbs = carbs + x.get_all_carbs();
    }
}
void MealPlan::add_recipe(const Recipe& recipe)
{
    recipes.push_back(recipe);
    recalculate_pfc();
}
void MealPlan::delete_from_recipes(int pos)
{
    int count_recipes =static_cast<int>(recipes.size());
    if (pos>count_recipes || pos<1)
    {
        throw std::invalid_argument("invalid_value");
    }
    std::list<Recipe>::iterator it = std::next(recipes.begin(), pos-1);
    recipes.erase(it);
    recalculate_pfc();
}

//геттеры

const std::list<Recipe>& MealPlan::get_recipes() const
{
    return recipes;
}

double MealPlan::get_all_carbs()const
{
    return carbs;
}
double MealPlan::get_all_fat()const
{
    return fat;
}
double MealPlan::get_all_protein()const
{
    return protein;
}
int MealPlan::get_cal()
{
    return static_cast<int>(protein * 4 + fat * 9 + carbs * 4);
}