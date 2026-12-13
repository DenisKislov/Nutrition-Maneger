#include "Person.h"
#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSettings>
#include <QVariant>

#include <list>
#include <optional>

QDoubleSpinBox* number_field(QFormLayout& form, const QString& label,
                             double value = 0, double minimum = 0, int decimals = 0)
{
    auto* field = new QDoubleSpinBox;
    field->setDecimals(decimals);
    field->setRange(minimum, 100000);
    field->setValue(value);
    form.addRow(label, field);
    return field;
}

Recipe make_recipe(const QVariantMap& data)
{
    std::list<Food> products;
    for (const QVariant& item : data.value("products").toList())
    {
        const QVariantMap food = item.toMap();
        products.emplace_back(food.value("name").toString().toStdString(),
                              food.value("weight").toInt(),
                              food.value("protein").toDouble(),
                              food.value("fat").toDouble(),
                              food.value("carbs").toDouble());
    }

    return Recipe(data.value("name").toString().toStdString(),
                  data.value("instructions").toString().toStdString(), products);
}

std::optional<QVariantMap> read_recipe(QWidget& parent)
{
    QDialog dialog(&parent);
    dialog.setWindowTitle("Новый рецепт");
    QFormLayout form(&dialog);

    QLineEdit name, instructions, product_name;
    QListWidget products;
    QPushButton add("Добавить продукт"), remove("Удалить продукт");
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

    form.addRow("Название", &name);
    form.addRow("Приготовление", &instructions);
    form.addRow("Продукт", &product_name);
    auto* weight = number_field(form, "Масса, г", 100, 1);
    auto* protein = number_field(form, "Белки на 100 г", 0, 0, 2);
    auto* fat = number_field(form, "Жиры на 100 г", 0, 0, 2);
    auto* carbs = number_field(form, "Углеводы на 100 г", 0, 0, 2);
    protein->setMaximum(100);
    fat->setMaximum(100);
    carbs->setMaximum(100);
    form.addRow(&add, &remove);
    form.addRow("Состав", &products);
    form.addRow(&buttons);

    QVariantList ingredients;

    QObject::connect(&add, &QPushButton::clicked, &dialog, [&] {
        const QString label = product_name.text().trimmed();
        if (label.isEmpty())
        {
            QMessageBox::warning(&dialog, "Продукт", "Введи название продукта.");
            return;
        }

        const int grams = static_cast<int>(weight->value());
        ingredients.append(QVariantMap{
            {"name", label}, {"weight", grams}, {"protein", protein->value()},
            {"fat", fat->value()}, {"carbs", carbs->value()}
        });
        products.addItem(QString("%1 · %2 г").arg(label).arg(grams));
        product_name.clear();
    });

    QObject::connect(&remove, &QPushButton::clicked, &dialog, [&] {
        const int row = products.currentRow();
        if (row >= 0)
        {
            ingredients.removeAt(row);
            delete products.takeItem(row);
        }
    });

    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog, [&] {
        if (name.text().trimmed().isEmpty()
            || instructions.text().trimmed().isEmpty()
            || ingredients.isEmpty())
        {
            QMessageBox::warning(&dialog, "Рецепт",
                                 "Введи название и приготовление, добавь продукт.");
            return;
        }
        dialog.accept();
    });
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return std::nullopt;

    return QVariantMap{
        {"name", name.text().trimmed()},
        {"instructions", instructions.text().trimmed()},
        {"products", ingredients}
    };
}

void show_recipe(QWidget& parent, const Recipe& recipe)
{
    QDialog dialog(&parent);
    dialog.setWindowTitle(QString::fromStdString(recipe.get_name()));
    dialog.resize(420, 320);
    QFormLayout form(&dialog);

    QString text = "Состав\n";
    for (const Food& food : recipe.get_compound())
    {
        text += QString::fromStdString(food.get_name()) + " · "
                + QString::number(food.get_weight()) + " г\n";
    }
    text += "\nПриготовление\n" + QString::fromStdString(recipe.get_plan());

    QPlainTextEdit details;
    details.setReadOnly(true);
    details.setPlainText(text);
    form.addRow(&details);

    QDialogButtonBox buttons(QDialogButtonBox::Close);
    buttons.button(QDialogButtonBox::Close)->setText("Закрыть");
    form.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    dialog.exec();
}

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QSettings settings("NutritionCourse", "NutritionApp");
    const QVariantMap saved = settings.value("state").toMap();

    QVariantMap profile = saved.value("profile").toMap();
    QVariantMap plans = saved.value("plans").toMap();

    QWidget window;
    window.setWindowTitle("План питания");
    window.resize(520, 580);
    QFormLayout form(&window);

    QLineEdit name(profile.value("name").toString());
    form.addRow("Имя", &name);
    auto* age = number_field(form, "Возраст", profile.value("age", 18).toInt(), 1);
    auto* height = number_field(form, "Рост, см", profile.value("height", 170).toInt(), 1);
    auto* weight = number_field(form, "Вес, кг", profile.value("weight", 70).toDouble(), 0.01, 2);
    auto* protein = number_field(form, "Цель по белкам, г", profile.value("protein").toDouble(), 0, 2);
    auto* fat = number_field(form, "Цель по жирам, г", profile.value("fat").toDouble(), 0, 2);
    auto* carbs = number_field(form, "Цель по углеводам, г", profile.value("carbs").toDouble(), 0, 2);
    auto* calories = number_field(form, "Цель, ккал", profile.value("calories").toInt());

    QPushButton save_profile("Сохранить профиль"), remove_profile("Удалить профиль");
    QPushButton add_plan("Создать план"), remove_plan("Удалить план");
    QPushButton add_recipe("Добавить рецепт"), remove_recipe("Удалить рецепт");
    QPushButton view_recipe("Открыть рецепт");
    QComboBox plan_choice;
    QListWidget recipes;
    QLabel totals;
    totals.setWordWrap(true);

    form.addRow(&save_profile, &remove_profile);
    form.addRow("План на день", &plan_choice);
    form.addRow(&add_plan, &remove_plan);
    form.addRow("Рецепты", &recipes);
    form.addRow(&view_recipe);
    form.addRow(&add_recipe, &remove_recipe);
    form.addRow(&totals);

    plan_choice.addItems(plans.keys());
    const int last_plan = plan_choice.findText(saved.value("selected_plan").toString());
    if (last_plan >= 0)
        plan_choice.setCurrentIndex(last_plan);

    auto save = [&] {
        settings.setValue("state", QVariantMap{
            {"profile", profile}, {"plans", plans},
            {"selected_plan", plan_choice.currentText()}
        });
        settings.sync();

        if (settings.status() != QSettings::NoError)
            QMessageBox::warning(&window, "Сохранение", "Не удалось сохранить данные.");
    };

    auto update = [&] {
        const QString selected = plan_choice.currentText();
        const bool has_profile = !profile.isEmpty();
        const bool has_plan = plans.contains(selected);

        recipes.clear();
        remove_profile.setEnabled(has_profile);
        add_plan.setEnabled(has_profile);
        remove_plan.setEnabled(has_plan);
        add_recipe.setEnabled(has_plan);
        view_recipe.setEnabled(false);
        remove_recipe.setEnabled(false);

        if (!has_plan)
        {
            totals.setText(has_profile ? "Создай план." : "Сохрани профиль.");
            return;
        }

        MealPlan meal_plan;
        for (const QVariant& item : plans.value(selected).toList())
        {
            const Recipe recipe = make_recipe(item.toMap());
            meal_plan.add_recipe(recipe);
            recipes.addItem(QString::fromStdString(recipe.get_name()));
        }

        Person person(profile.value("name").toString().toStdString(),
                      profile.value("age").toInt(), profile.value("height").toInt(),
                      profile.value("weight").toDouble(), profile.value("protein").toDouble(),
                      profile.value("fat").toDouble(), profile.value("carbs").toDouble(),
                      profile.value("calories").toInt(), meal_plan);

        totals.setText(QString("ИМТ %1\nПлан · Б %2 г · Ж %3 г · У %4 г · %5 ккал\nЦель · %6 ккал")
                           .arg(person.get_BMI(), 0, 'f', 1)
                           .arg(meal_plan.get_all_protein())
                           .arg(meal_plan.get_all_fat())
                           .arg(meal_plan.get_all_carbs())
                           .arg(meal_plan.get_cal())
                           .arg(person.get_plan_cal()));
    };

    QObject::connect(&save_profile, &QPushButton::clicked, &window, [&] {
        const QString entered_name = name.text().trimmed();
        if (entered_name.isEmpty())
        {
            QMessageBox::warning(&window, "Профиль", "Введи имя.");
            return;
        }

        profile = QVariantMap{
            {"name", entered_name}, {"age", static_cast<int>(age->value())},
            {"height", static_cast<int>(height->value())}, {"weight", weight->value()},
            {"protein", protein->value()}, {"fat", fat->value()}, {"carbs", carbs->value()},
            {"calories", static_cast<int>(calories->value())}
        };
        update();
        save();
    });

    QObject::connect(&remove_profile, &QPushButton::clicked, &window, [&] {
        if (QMessageBox::question(&window, "Удаление", "Удалить профиль и все его планы?")
            != QMessageBox::Yes)
            return;

        profile.clear();
        plans.clear();
        plan_choice.clear();
        name.clear();
        age->setValue(18);
        height->setValue(170);
        weight->setValue(70);
        protein->setValue(0);
        fat->setValue(0);
        carbs->setValue(0);
        calories->setValue(0);
        update();
        save();
    });

    QObject::connect(&add_plan, &QPushButton::clicked, &window, [&] {
        bool accepted;
        const QString title = QInputDialog::getText(
            &window, "Новый план", "Название", QLineEdit::Normal, {}, &accepted).trimmed();
        if (!accepted || title.isEmpty())
            return;

        if (plans.contains(title))
        {
            QMessageBox::warning(&window, "План", "Такое название уже есть.");
            return;
        }

        plans.insert(title, QVariantList{});
        plan_choice.addItem(title);
        plan_choice.setCurrentText(title);
        save();
    });

    QObject::connect(&remove_plan, &QPushButton::clicked, &window, [&] {
        plans.remove(plan_choice.currentText());
        plan_choice.removeItem(plan_choice.currentIndex());
        update();
        save();
    });

    QObject::connect(&plan_choice, &QComboBox::currentIndexChanged, &window, update);
    QObject::connect(&recipes, &QListWidget::currentRowChanged, &window, [&](int row) {
        view_recipe.setEnabled(row >= 0);
        remove_recipe.setEnabled(row >= 0);
    });
    QObject::connect(&recipes, &QListWidget::itemDoubleClicked, &view_recipe, &QPushButton::click);

    QObject::connect(&view_recipe, &QPushButton::clicked, &window, [&] {
        const QVariantList items = plans.value(plan_choice.currentText()).toList();
        const int row = recipes.currentRow();
        if (row >= 0 && row < items.size())
            show_recipe(window, make_recipe(items.at(row).toMap()));
    });

    QObject::connect(&add_recipe, &QPushButton::clicked, &window, [&] {
        const auto recipe = read_recipe(window);
        if (!recipe)
            return;

        const QString selected = plan_choice.currentText();
        QVariantList items = plans.value(selected).toList();
        items.append(*recipe);
        plans.insert(selected, items);
        update();
        save();
    });

    QObject::connect(&remove_recipe, &QPushButton::clicked, &window, [&] {
        const QString selected = plan_choice.currentText();
        const int row = recipes.currentRow();
        if (row < 0)
            return;

        QVariantList items = plans.value(selected).toList();
        items.removeAt(row);
        plans.insert(selected, items);
        update();
        save();
    });

    QObject::connect(&app, &QCoreApplication::aboutToQuit, &window, save);
    update();
    window.show();
    return app.exec();
}
