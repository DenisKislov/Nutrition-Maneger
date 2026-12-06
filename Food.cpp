#include "Food.h"
#include <stdexcept>

//конструкторы
Food::Food(std::string n, int w, double p, double f, double c)
{
    if(w>0 && p>=0 && f>=0 && c>=0 && !n.empty())
        {
            name = n;
            weight = w;
            protein_on_100g = p;
            fat_on_100g = f;
            carbs_on_100g = c;
            set_all_PFC();
        }
        else{
            throw std::invalid_argument("invalid values");
        }
}

//сеттеры
void Food::set_weight(int new_weight)
    {
        if(new_weight<=0)
        {
            throw std::invalid_argument("invalid value");
        }
        weight = new_weight;
        set_all_PFC();

    }
void Food::set_name(std::string new_name)
{
    if(new_name.empty())
    {
        throw std::invalid_argument("invalid value");
    }
    name = new_name;
}
void Food::set_all_PFC()
{
    all_protein = weight/100.0 * protein_on_100g;
    all_fat = weight/100.0 * fat_on_100g;
    all_carbs = weight/100.0 * carbs_on_100g;
}
void Food::set_PFC(double p, double f, double c)
{
    if(p<0 || f<0 || c<0)
    {
        throw std::invalid_argument("invalid value");
    }
    protein_on_100g = p;
    fat_on_100g = f;
    carbs_on_100g = c;
    set_all_PFC();
}

//геттеры

double Food::get_all_carbs() const
{
    return all_carbs;
}
double Food::get_all_fat() const
{
    return all_fat;
}
double Food::get_all_protein() const
{
    return all_protein;
}
std::string Food::get_name() const
{
    return name;
}
int Food::get_weight() const
{
    return weight;
}