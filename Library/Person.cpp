#include "Person.h"

#include <stdexcept>

namespace miit::university
{
    Person::Person(const std::string& fullName)
        : fullName{fullName}
    {
        if (fullName.empty())
        {
            throw std::invalid_argument("не указано ФИО");
        }
    }

    Person::~Person() = default;

    const std::string& Person::getFullName() const noexcept
    {
        return fullName;
    }
}
