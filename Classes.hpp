#pragma once

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include "json.hpp"

using json = nlohmann::json;
namespace fs = std::filesystem;

class Book
{
public:
    Book(const int& id, const std::string& name, const std::string& author,
         const std::string& genre, const std::string& name_list, int year)
        : id(id), name(name), author(author), genre(genre), name_list(name_list), year(year) {}

    bool add_book(const int& id, const std::string& name, const std::string& author,
                  const std::string& genre, const std::string& name_list, int year)
    {
        json books = json::array();
        json book{{"id", id}, {"name", name}, {"year", year},
                  {"author", author}, {"genre", genre}};
        books.push_back(book);
        return write_json(name_list, books);
    }

    bool add_book_to_list(const int& id, const std::string& name_list,
                          const std::string& name, const std::string& author,
                          const std::string& genre, int year)
    {
        json books = json::array();
        const std::string filename = name_list + ".json";
        std::ifstream input(filename);

        if (!input.is_open())
        {
            std::cerr << "Ошибка: список не найден: " << filename << '\n';
            return false;
        }

        try
        {
            input >> books;
        }
        catch (const json::parse_error& e)
        {
            std::cerr << "Ошибка: некорректный JSON: " << e.what() << '\n';
            return false;
        }

        if (!books.is_array())
        {
            std::cerr << "Ошибка: файл списка должен содержать JSON-массив.\n";
            return false;
        }

        json book{{"id", id}, {"name", name}, {"year", year},
                  {"author", author}, {"genre", genre}};
        books.push_back(book);
        return write_json(name_list, books);
    }

private:
    int id;
    std::string name;
    std::string author;
    std::string genre;
    std::string name_list;
    int year;

    static bool write_json(const std::string& name_list, const json& data)
    {
        std::ofstream output(name_list + ".json");
        if (!output.is_open())
        {
            std::cerr << "Ошибка: не удалось открыть файл для записи.\n";
            return false;
        }

        output << data.dump(4);
        if (!output.good())
        {
            std::cerr << "Ошибка: не удалось записать файл.\n";
            return false;
        }
        return true;
    }
};

class List
{
public:
    List(const std::string& new_name_list, const std::string& old_name_list)
        : new_name_list(new_name_list), old_name_list(old_name_list) {}

    bool change_name_list(const std::string& old_name_list,
                          const std::string& new_name_list)
    {
        try
        {
            fs::rename(old_name_list + ".json", new_name_list + ".json");
            return true;
        }
        catch (const fs::filesystem_error& e)
        {
            std::cerr << "Ошибка переименования списка: " << e.what() << '\n';
            return false;
        }
    }

private:
    std::string new_name_list;
    std::string old_name_list;
};

class New_data
{
public:
    New_data(const std::string& name, const std::string& name_json,
             const std::string& old_name, const std::string& new_name,
             const int& target_id)
        : name(name), name_json(name_json), old_name(old_name),
          new_name(new_name), target_id(target_id) {}

    bool change_data(const std::string& name, const std::string& name_json,
                     const std::string& old_name, const std::string& new_name,
                     const int& target_id)
    {
        std::ifstream input(name_json + ".json");
        if (!input.is_open())
        {
            std::cerr << "Ошибка: не удалось открыть список.\n";
            return false;
        }

        json books;
        try
        {
            input >> books;
        }
        catch (const json::parse_error& e)
        {
            std::cerr << "Ошибка: некорректный JSON: " << e.what() << '\n';
            return false;
        }

        if (!books.is_array())
        {
            std::cerr << "Ошибка: файл списка должен содержать JSON-массив.\n";
            return false;
        }

        bool changed = false;
        for (auto& book : books)
        {
            if (!book.contains("id") || book["id"] != target_id)
                continue;

            if (!book.contains(name))
            {
                std::cerr << "Ошибка: неизвестное поле: " << name << '\n';
                return false;
            }

            if (book[name].is_string() && book[name].get<std::string>() != old_name)
            {
                std::cerr << "Ошибка: старое значение не совпадает.\n";
                return false;
            }

            if (name == "year")
            {
                try
                {
                    book[name] = std::stoi(new_name);
                }
                catch (const std::invalid_argument&)
                {
                    std::cerr << "Ошибка: год должен быть числом.\n";
                    return false;
                }
                catch (const std::out_of_range&)
                {
                    std::cerr << "Ошибка: год выходит за допустимый диапазон.\n";
                    return false;
                }
            }
            else
            {
                book[name] = new_name;
            }

            changed = true;
            break;
        }

        if (!changed)
        {
            std::cerr << "Ошибка: книга с указанным ID не найдена.\n";
            return false;
        }

        std::ofstream output(name_json + ".json");
        if (!output.is_open())
        {
            std::cerr << "Ошибка: не удалось открыть список для записи.\n";
            return false;
        }

        output << books.dump(4);
        if (!output.good())
        {
            std::cerr << "Ошибка: не удалось сохранить изменения.\n";
            return false;
        }

        return true;
    }

private:
    std::string name;
    std::string name_json;
    std::string old_name;
    std::string new_name;
    int target_id;
};
