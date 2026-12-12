#include "Lesson.h"

#include <stdexcept>

namespace miit::university
{
    Lesson::Lesson(const std::string& group, const std::string& subject, const LessonType type,
        const std::vector<int>& teacherNumbers)
        : group{group}, subject{subject}, type{type}, teacherNumbers{teacherNumbers}
    {
        if (group.empty() || subject.empty())
        {
            throw std::invalid_argument("укажите группу и предмет");
        }

        if (type == LessonType::LABORATORY)
        {
            if (teacherNumbers.size() != 2 || teacherNumbers[0] == teacherNumbers[1])
            {
                throw std::invalid_argument("лабораторную работу ведут два разных преподавателя");
            }
        }
        else if (teacherNumbers.size() != 1)
        {
            throw std::invalid_argument("лекцию или практику ведет один преподаватель");
        }
    }

    const std::string& Lesson::getGroup() const noexcept
    {
        return group;
    }

    const std::string& Lesson::getSubject() const noexcept
    {
        return subject;
    }

    LessonType Lesson::getType() const noexcept
    {
        return type;
    }

    const std::vector<int>& Lesson::getTeacherNumbers() const noexcept
    {
        return teacherNumbers;
    }
}
