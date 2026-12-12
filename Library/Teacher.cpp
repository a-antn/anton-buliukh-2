#include "Teacher.h"

#include <stdexcept>

namespace miit::university
{
    Teacher::Teacher(const std::string& fullName, const int number, const std::string& department)
        : Person{fullName}, number{number}, department{department}
    {
        if (number <= 0)
        {
            throw std::invalid_argument("табельный номер должен быть положительным");
        }

        if (department.empty())
        {
            throw std::invalid_argument("не указана кафедра");
        }
    }

    int Teacher::getNumber() const noexcept
    {
        return number;
    }

    const std::string& Teacher::getDepartment() const noexcept
    {
        return department;
    }

    std::string Teacher::toString() const
    {
        return "преподаватель: " + getFullName() + ", табельный номер " +
            std::to_string(number) + ", кафедра " + department;
    }
}
