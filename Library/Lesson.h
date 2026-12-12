#pragma once

#include <string>
#include <vector>

namespace miit::university
{
    /**
     * @brief виды занятий в вузе
     */
    enum class LessonType { LECTURE, PRACTICE, LABORATORY };

    /**
     * @brief хранит сведения об одном занятии группы
     */
    class Lesson
    {
    private:
        std::string group;
        std::string subject;
        LessonType type;
        std::vector<int> teacherNumbers;

    public:
        /**
         * @brief проверяет кто ведет занятие и запоминает его данные
         * @param group группа у которой проходит занятие
         * @param subject название предмета
         * @param type вид занятия
         * @param teacherNumbers табельные номера преподавателей
         * @throws std::invalid_argument если нет группы, предмета или неверно указаны преподаватели
         * @note лабораторную ведут два разных преподавателя, остальные занятия ведет один
         */
        Lesson(const std::string& group, const std::string& subject, const LessonType type,
            const std::vector<int>& teacherNumbers);

        /**
         * @brief узнает, у кого проходит занятие
         * @return название группы
         */
        const std::string& getGroup() const noexcept;

        /**
         * @brief получает предмет занятия
         * @return название предмета
         */
        const std::string& getSubject() const noexcept;

        /**
         * @brief определяет вид занятия
         * @return лекция, практика или лабораторная работа
         */
        LessonType getType() const noexcept;

        /**
         * @brief узнает кто ведет занятие
         * @return табельные номера преподавателей
         */
        const std::vector<int>& getTeacherNumbers() const noexcept;
    };
}
