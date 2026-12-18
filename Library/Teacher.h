#pragma once

#include "Person.h"

namespace miit::university
{
    /**
     * @brief хранит табельный номер и кафедру преподавателя
     */
    class Teacher final : public Person
    {
    private:
        int number;
        std::string department;

    public:
        /**
         * @brief создает преподавателя указанной кафедры
         * @param fullName ФИО преподавателя
         * @param number табельный номер
         * @param department название кафедры
         * @throws std::invalid_argument если номер меньше единицы или не указано ФИО либо кафедра
         */
        Teacher(const std::string& fullName, const int number, const std::string& department);

        /**
         * @brief получает табельный номер
         * @return номер по которому можно отличить преподавателей с одинаковым ФИО
         */
        int getNumber() const noexcept;

        /**
         * @brief узнает, где работает преподаватель
         * @return название кафедры
         */
        const std::string& getDepartment() const noexcept;

        /**
         * @brief собирает сведения о преподавателе
         * @return строка с ФИО, табельным номером и кафедрой
         */
        std::string toString() const override;
    };
}
