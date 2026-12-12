#include "Student.h"

#include <stdexcept>

namespace miit::university
{
    Student::Student(const std::string& fullName, const std::string& recordBook,
        const std::string& group)
        : Person{fullName}, recordBook{recordBook}, group{group}
    {
        if (recordBook.empty() || group.empty())
        {
            throw std::invalid_argument("укажите номер зачетки и группу");
        }
    }

    const std::string& Student::getRecordBook() const noexcept
    {
        return recordBook;
    }

    const std::string& Student::getGroup() const noexcept
    {
        return group;
    }

    std::string Student::toString() const
    {
        return "студент: " + getFullName() + ", зачетка " + recordBook + ", группа " + group;
    }
}
