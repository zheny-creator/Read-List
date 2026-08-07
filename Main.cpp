#include "Classes.hpp"
#include <limits>
#include <iostream>
#include <string>

int main()
{
    int choice;
    std::string name, author, genre, name_list, new_name_list, new_data, old_data, old_name_list;
    int year, id;

    while (true)
    {
        std::cout << "\n=== Меню ===\n"
                  << "1: Создать список книг\n"
                  << "2: Добавить книгу в существующий список\n"
                  << "3: Изменить книгу в списке\n"
                  << "4: Выйти\n"
                  << "5: О программе\n"
                  << "6: Изменение названия списка\n"
                  << "Введите номер действия: ";

        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка ввода! Введите число от 1 до 6.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1)
        {
            std::cout << "Введите id: ";
            if (!(std::cin >> id))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Ошибка ввода! Введите число.\n";
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Введите название списка: ";
            std::getline(std::cin, name_list);
            if (name_list.empty())
            {
                std::cout << "Название списка не может быть пустым!\n";
                continue;
            }

            std::cout << "Введите название книги: ";
            std::getline(std::cin, name);
            if (name.empty())
            {
                std::cout << "Название книги не может быть пустым!\n";
                continue;
            }

            std::cout << "Введите автора: ";
            std::getline(std::cin, author);
            if (author.empty())
            {
                std::cout << "Автор не может быть пустым!\n";
                continue;
            }

            std::cout << "Введите жанр: ";
            std::getline(std::cin, genre);
            if (genre.empty())
            {
                std::cout << "Жанр не может быть пустым!\n";
                continue;
            }

            std::cout << "Введите год издания: ";
            if (!(std::cin >> year))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Ошибка ввода! Введите число.\n";
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            Book book(id, name, author, genre, name_list, year);
            if (book.add_book(id, name, author, genre, name_list, year))
                std::cout << "Список создан!\n";
            continue;
        }

        if (choice == 2)
        {
            std::cout << "Введите название списка: ";
            std::getline(std::cin, name_list);
            if (name_list.empty())
            {
                std::cout << "Название списка не может быть пустым!\n";
                continue;
            }

            std::cout << "Введите id: ";
            if (!(std::cin >> id))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Ошибка ввода! Введите число.\n";
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Введите название книги: ";
            std::getline(std::cin, name);
            if (name.empty())
            {
                std::cout << "Название книги не может быть пустым!\n";
                continue;
            }

            std::cout << "Введите автора: ";
            std::getline(std::cin, author);
            if (author.empty())
            {
                std::cout << "Автор не может быть пустым!\n";
                continue;
            }

            std::cout << "Введите жанр: ";
            std::getline(std::cin, genre);
            if (genre.empty())
            {
                std::cout << "Жанр не может быть пустым!\n";
                continue;
            }

            std::cout << "Введите год издания: ";
            if (!(std::cin >> year))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Ошибка ввода! Введите число.\n";
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            Book book(id, name, author, genre, name_list, year);
            if (book.add_book_to_list(id, name_list, name, author, genre, year))
                std::cout << "Список обновлен!\n";
            continue;
        }

        if (choice == 3)
        {
            std::cout << "Введите название списка: ";
            std::getline(std::cin, name_list);
            if (name_list.empty())
            {
                std::cout << "Название списка не может быть пустым!\n";
                continue;
            }

            std::cout << "Введите id книги: ";
            if (!(std::cin >> id))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Ошибка ввода! Введите число.\n";
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Введите поле (name, genre, year, author): ";
            std::getline(std::cin, name);
            if (name != "name" && name != "genre" && name != "year" && name != "author")
            {
                std::cout << "Ошибка: неизвестное поле.\n";
                continue;
            }

            std::cout << "Введите новое значение: ";
            std::getline(std::cin, new_data);
            if (new_data.empty())
            {
                std::cout << "Новое значение не может быть пустым!\n";
                continue;
            }

            std::cout << "Введите старое значение: ";
            std::getline(std::cin, old_data);

            New_data data(id == id ? name : name, name_list, old_data, new_data, id);
            if (data.change_data(name, name_list, old_data, new_data, id))
                std::cout << "Книга обновлена!\n";
            continue;
        }

        if (choice == 4)
        {
            std::cout << "Выход из программы...\n";
            break;
        }

        if (choice == 5)
        {
            std::cout << "Программа для создания списка книг.\n"
                      << "Автор: Женя Бородин\n"
                      << "Версия: 1.0\n";
            continue;
        }

        if (choice == 6)
        {
            std::cout << "Введите старое название списка: ";
            std::getline(std::cin, old_name_list);
            if (old_name_list.empty())
            {
                std::cout << "Старое название не может быть пустым!\n";
                continue;
            }

            std::cout << "Введите новое название списка: ";
            std::getline(std::cin, new_name_list);
            if (new_name_list.empty())
            {
                std::cout << "Новое название не может быть пустым!\n";
                continue;
            }

            List list(old_name_list, new_name_list);
            if (list.change_name_list(old_name_list, new_name_list))
                std::cout << "Название списка изменено!\n";
            continue;
        }

        std::cout << "Ошибка: неизвестный пункт меню.\n";
    }

    return 0;
}
