#pragma once

#include "Person.h"

namespace miit::university
{
    /**
     * @brief хранит номер зачетной книжки и группу студента
     */
    class Student final : public Person
    {
    private:
        std::string recordBook;
        std::string group;

    public:
        /**
         * @brief создает студента с указанной зачеткой и группой
         * @param fullName ФИО студента
         * @param recordBook номер зачетной книжки
         * @param group группа в которой учится студент
         * @throws std::invalid_argument если одно из полей пустое
         */
        Student(const std::string& fullName, const std::string& recordBook,
            const std::string& group);

        /**
         * @brief получает номер зачетной книжки
         * @return номер со всеми нулями в начале
         */
        const std::string& getRecordBook() const noexcept;

        /**
         * @brief узнает, в какой группе учится студент
         * @return название группы
         */
        const std::string& getGroup() const noexcept;

        /**
         * @brief собирает сведения о студенте
         * @return строка с ФИО, номером зачетки и группой
         */
        std::string toString() const override;
    };
}
