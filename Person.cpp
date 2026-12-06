#include"Person.h"
#include<stdexcept>

//сеттеры
void Person::set_name(std::string n)
{
    if(n.empty())
    {
        throw std::invalid_argument("invalid_value");
    }
    name = n;
}
void Person::set_day_recipes(MealPlan dr)
{
    day_recipes = dr;
}
void Person::set_age(int a)
{
    if (a <= 0)
    {
        throw std::invalid_argument("invalid_value");
    }
    age = a;
}
void Person::set_height(int h)
{
    if (h <= 0)
    {
        throw std::invalid_argument("invalid_value");
    }
    height = h;
}
void Person::set_plan_protein(double p)
{
    if (p < 0)
    {
        throw std::invalid_argument("invalid_value");
    }
    plan_protein = p;
}
void Person::set_plan_fat(double f)
{
    if (f < 0)
    {
        throw std::invalid_argument("invalid_value");
    }
    plan_fat = f;
}
void Person::set_plan_carbs(double c)
{
    if (c < 0)
    {
        throw std::invalid_argument("invalid_value");
    }
    plan_carbs = c;
}
void Person::set_plan_cal(int cl)
{
    if (cl < 0)
    {
        throw std::invalid_argument("invalid_value");
    }
    plan_cal = cl;
}
void Person::set_weight(double w)
{
    if (w <= 0)
    {
        throw std::invalid_argument("invalid_value");
    }
    weight = w;
}

//геттеры

std::string Person::get_name() const
{
    return name;
}
int Person::get_age() const
{
    return age;
}
int Person::get_height() const
{
    return height;
}
double Person::get_plan_protein() const
{
    return plan_protein;
}
double Person::get_plan_fat() const
{
    return plan_fat;
}
double Person::get_plan_carbs() const
{
    return plan_carbs;
}
int Person::get_plan_cal() const
{
    return plan_cal;
}
MealPlan Person::get_day_recipes() const
{
    return day_recipes;
}
double Person::get_BMI()
{
    const double height_m = height / 100.0;
    return weight / (height_m * height_m);
}

//конструкторы
Person::Person(std::string name, int age, int height, double weight,
               double plan_protein, double plan_fat, double plan_carbs,
               int plan_cal, MealPlan day_recipes)
{
    set_name(name);
    set_age(age);
    set_height(height);
    set_weight(weight);
    set_plan_protein(plan_protein);
    set_plan_fat(plan_fat);
    set_plan_carbs(plan_carbs);
    set_plan_cal(plan_cal);
    set_day_recipes(day_recipes);
}
