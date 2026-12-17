#include "University.h"

#include <stdexcept>

namespace miit::university
{
    void University::addGroup(const std::string& group, const std::string& specialty,
        const std::string& department)
    {
        if (group.empty() || specialty.empty() || department.empty())
        {
            throw std::invalid_argument("укажите группу, специальность и кафедру");
        }

        if (!groups.emplace(group, std::make_pair(specialty, department)).second)
        {
            throw std::invalid_argument("такая группа уже есть");
        }
    }

    void University::addSubject(const std::string& department, const std::string& subject)
    {
        if (department.empty() || subject.empty())
        {
            throw std::invalid_argument("укажите кафедру и предмет");
        }

        subjects[department].insert(subject);
    }

    const Student& University::addStudent(const Student& student)
    {
        if (groups.find(student.getGroup()) == groups.end())
        {
            throw std::invalid_argument("группа студента не найдена");
        }

        const auto result = students.emplace(student.getRecordBook(), student);
        if (!result.second)
        {
            throw std::invalid_argument("номер зачетки уже занят");
        }

        return result.first->second;
    }

    const Teacher& University::addTeacher(const Teacher& teacher)
    {
        const auto result = teachers.emplace(teacher.getNumber(), teacher);
        if (!result.second)
        {
            throw std::invalid_argument("табельный номер уже занят");
        }

        return result.first->second;
    }

    void University::addLesson(const Lesson& lesson)
    {
        if (groups.find(lesson.getGroup()) == groups.end())
        {
            throw std::invalid_argument("группа для занятия не найдена");
        }

        for (const int number : lesson.getTeacherNumbers())
        {
            const auto teacher = teachers.find(number);
            if (teacher == teachers.end())
            {
                throw std::invalid_argument("преподаватель не найден");
            }

            const auto department = subjects.find(teacher->second.getDepartment());
            if (department == subjects.end() || department->second.count(lesson.getSubject()) == 0)
            {
                throw std::invalid_argument("кафедра преподавателя не ведет этот предмет");
            }
        }

        lessons.push_back(lesson);
    }

    std::optional<std::reference_wrapper<const Student>> University::findStudentByRecordBook(const std::string& recordBook) const
    {
        const auto student = students.find(recordBook);
        if (student == students.end())
        {
            return std::nullopt;
        }

        return std::cref(student->second);
    }

    std::vector<std::reference_wrapper<const Student>> University::findStudentsByName(const std::string& fullName) const
    {
        std::vector<std::reference_wrapper<const Student>> result;
        for (const auto& [number, student] : students)
        {
            if (student.getFullName() == fullName)
            {
                result.push_back(student);
            }
        }

        return result;
    }

    std::vector<std::string> University::getSubjects(const std::string& department) const
    {
        const auto found = subjects.find(department);
        if (found == subjects.end())
        {
            return {};
        }

        return std::vector<std::string>(found->second.begin(), found->second.end());
    }

    std::vector<std::reference_wrapper<const Teacher>> University::getTeachers(const std::string& group) const
    {
        std::set<int> numbers;
        for (const Lesson& lesson : lessons)
        {
            if (lesson.getGroup() == group)
            {
                const auto& current = lesson.getTeacherNumbers();
                numbers.insert(current.begin(), current.end());
            }
        }

        std::vector<std::reference_wrapper<const Teacher>> result;
        for (const int number : numbers)
        {
            result.push_back(teachers.at(number));
        }

        return result;
    }

    const std::string& University::getSpecialty(const std::string& group) const
    {
        return groups.at(group).first;
    }

    const std::string& University::getDepartment(const std::string& group) const
    {
        return groups.at(group).second;
    }

    std::vector<std::string> University::getGroups(const std::string& specialty) const
    {
        std::vector<std::string> result;
        for (const auto& [group, data] : groups)
        {
            if (data.first == specialty)
            {
                result.push_back(group);
            }
        }

        return result;
    }
}
