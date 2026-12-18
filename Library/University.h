#pragma once

#include "Lesson.h"
#include "Student.h"
#include "Teacher.h"

#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace miit::university
{
    /**
     * @brief хранит данные вуза и находит сведения об учебе и занятиях
     * @note ссылки на людей действуют пока существует вуз
     */
    class University
    {
    private:
        std::map<std::string, Student> students;
        std::map<int, Teacher> teachers;
        std::map<std::string, std::pair<std::string, std::string>> groups;
        std::map<std::string, std::set<std::string>> subjects;
        std::vector<Lesson> lessons;

    public:
        /**
         * @brief запоминает специальность и кафедру группы
         * @param group название группы
         * @param specialty название специальности
         * @param department кафедра к которой относится группа
         * @throws std::invalid_argument если название пустое или такая группа уже есть
         */
        void addGroup(const std::string& group, const std::string& specialty,
            const std::string& department);

        /**
         * @brief добавляет предмет к тем, которые ведет кафедра
         * @param department название кафедры
         * @param subject название предмета
         * @throws std::invalid_argument если одно из названий пустое
         */
        void addSubject(const std::string& department, const std::string& subject);

        /**
         * @brief зачисляет студента в его группу
         * @param student данные студента
         * @return ссылка на добавленного студента
         * @throws std::invalid_argument если группы нет или номер зачетки уже занят
         */
        const Student& addStudent(const Student& student);

        /**
         * @brief добавляет преподавателя в вуз
         * @param teacher данные преподавателя
         * @return ссылка на добавленного преподавателя
         * @throws std::invalid_argument если табельный номер уже занят
         */
        const Teacher& addTeacher(const Teacher& teacher);

        /**
         * @brief проверяет данные занятия и добавляет его в расписание
         * @param lesson занятие которое нужно добавить
         * @throws std::invalid_argument если нет группы, преподавателя или его кафедра не ведет предмет
         */
        void addLesson(const Lesson& lesson);

        /**
         * @brief проверяет наличие студента по номеру зачетки
         */
        bool hasStudent(const std::string& recordBook) const;

        /**
         * @brief ищет студента по номеру зачетной книжки
         * @param recordBook номер зачетки
         * @return ссылка на студента
         * @throws std::out_of_range если такой зачетки нет
         */
        const Student& findStudentByRecordBook(const std::string& recordBook) const;

        /**
         * @brief ищет всех студентов у которых совпадает ФИО
         * @param fullName фамилия, имя и отчество целиком
         * @return список найденных студентов
         */
        std::vector<Student> findStudentsByName(const std::string& fullName) const;

        /**
         * @brief находит предметы, которые ведет кафедра
         * @param department название кафедры
         * @return названия предметов без повторов
         */
        std::vector<std::string> getSubjects(const std::string& department) const;

        /**
         * @brief находит преподавателей по занятиям группы
         * @param group название группы
         * @return список преподавателей без повторов
         */
        std::vector<Teacher> getTeachers(const std::string& group) const;

        /**
         * @brief узнает по какой специальности учится группа
         * @param group название группы
         * @return название специальности
         * @throws std::out_of_range если такой группы нет
         */
        const std::string& getSpecialty(const std::string& group) const;

        /**
         * @brief узнает, к какой кафедре относится группа
         * @param group название группы
         * @return название кафедры
         * @throws std::out_of_range если такой группы нет
         */
        const std::string& getDepartment(const std::string& group) const;

        /**
         * @brief находит группы, которые учатся по одной специальности
         * @param specialty название специальности
         * @return названия подходящих групп
         */
        std::vector<std::string> getGroups(const std::string& specialty) const;
    };
}
