#pragma once

#include <string>

namespace miit::university
{
    /**
     * @brief хранит ФИО студента или преподавателя
     */
    class Person
    {
    private:
        std::string fullName;

    protected:
        /**
         * @brief запоминает фамилию, имя и отчество
         * @param fullName ФИО одной строкой
         * @throws std::invalid_argument если ФИО не указано
         */
        explicit Person(const std::string& fullName);

    public:
        /**
         * @brief позволяет удалить студента или преподавателя через указатель на Person
         */
        virtual ~Person();

        /**
         * @brief получает полное имя
         * @return фамилия, имя и отчество
         */
        const std::string& getFullName() const noexcept;

        /**
         * @brief собирает сведения о человеке в одну строку
         * @return ФИО и данные студента или преподавателя
         */
        virtual std::string toString() const = 0;
    };
}
