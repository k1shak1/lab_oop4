#include <iostream>
#include <memory>
#include <vector>
#include "point.h"
#include "figure.h"
#include "trapezoid.h"
#include "rhombus.h"
#include "pentagon.h"
#include "array.h"

void demonstrateBasicTypes() {
    std::cout << "\n=== Демонстрация Array с базовыми типами ===\n";
    
    Array<int> intArray;
    for (int i = 0; i < 5; ++i) {
        intArray.push_back(i * 10);
    }
    
    std::cout << "Массив целых чисел: ";
    for (size_t i = 0; i < intArray.size(); ++i) {
        std::cout << intArray[i] << " ";
    }
    std::cout << std::endl;
    
    Array<double> doubleArray;
    for (int i = 0; i < 3; ++i) {
        doubleArray.push_back(3.14 * (i + 1));
    }
    
    std::cout << "Массив вещественных чисел: ";
    for (size_t i = 0; i < doubleArray.size(); ++i) {
        std::cout << doubleArray[i] << " ";
    }
    std::cout << std::endl;
}

template<Scalar T>
void printFiguresInfo(const Array<std::shared_ptr<Figure<T>>>& figures) {
    std::cout << "\n=== Информация о фигурах ===\n";
    for (size_t i = 0; i < figures.size(); ++i) {
        std::cout << "Фигура " << i + 1 << ": " << *figures[i] << std::endl;
    }
}

template<Scalar T>
double calculateTotalArea(const Array<std::shared_ptr<Figure<T>>>& figures) {
    double total = 0.0;
    for (size_t i = 0; i < figures.size(); ++i) {
        total += static_cast<double>(*figures[i]);
    }
    return total;
}

int main() {
    demonstrateBasicTypes();
    
    Array<std::shared_ptr<Figure<double>>> figures;
    
    std::cout << "\n===============================================\n";
    std::cout << "Программа для работы с геометрическими фигурами\n";
    std::cout << "===============================================\n";
    
    while (true) {
        std::cout << "\nМеню:\n";
        std::cout << "1. Добавить трапецию\n";
        std::cout << "2. Добавить ромб\n";
        std::cout << "3. Добавить пятиугольник\n";
        std::cout << "4. Показать все фигуры\n";
        std::cout << "5. Вычислить общую площадь\n";
        std::cout << "6. Удалить фигуру по индексу\n";
        std::cout << "7. Выход\n";
        std::cout << "Выберите опцию: ";
        
        int choice;
        std::cin >> choice;
        
        try {
            switch (choice) {
                case 1: {
                    auto trapezoid = std::make_shared<Trapezoid<double>>();
                    std::cout << "Ввод трапеции:\n";
                    std::cin >> *trapezoid;
                    figures.push_back(trapezoid);
                    std::cout << "Трапеция успешно добавлена!\n";
                    break;
                }
                case 2: {
                    auto rhombus = std::make_shared<Rhombus<double>>();
                    std::cout << "Ввод ромба:\n";
                    std::cin >> *rhombus;
                    figures.push_back(rhombus);
                    std::cout << "Ромб успешно добавлен!\n";
                    break;
                }
                case 3: {
                    auto pentagon = std::make_shared<Pentagon<double>>();
                    std::cout << "Ввод пятиугольника:\n";
                    std::cin >> *pentagon;
                    figures.push_back(pentagon);
                    std::cout << "Пятиугольник успешно добавлен!\n";
                    break;
                }
                case 4:
                    printFiguresInfo(figures);
                    break;
                case 5:
                    std::cout << "Общая площадь всех фигур: " << calculateTotalArea(figures) << std::endl;
                    break;
                case 6: {
                    if (figures.empty()) {
                        std::cout << "Нет фигур для удаления.\n";
                        break;
                    }
                    std::cout << "Введите индекс для удаления (1-" << figures.size() << "): ";
                    size_t index;
                    std::cin >> index;
                    if (index >= 1 && index <= figures.size()) {
                        figures.erase(index - 1);
                        std::cout << "Фигура успешно удалена!\n";
                    } else {
                        std::cout << "Неверный индекс!\n";
                    }
                    break;
                }
                case 7:
                    std::cout << "До свидания!\n";
                    return 0;
                default:
                    std::cout << "Неверный выбор!\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
    
    return 0;
}