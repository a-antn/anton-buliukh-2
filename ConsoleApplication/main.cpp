#include "University.h"
#include "../Tests/Tests.h"

#include <exception>
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{
    using namespace miit::university;

    enum MenuChoice : char
    {
        EXIT = '0', BY_RECORD_BOOK = '1', BY_NAME = '2', SUBJECTS = '3',
        TEACHERS = '4', GROUPS = '5'
    };

    void printPerson(const Person& person)
    {
        std::cout << person.toString() << '\n';
    }

    /**
     * @brief выводит названия предметов или групп по одному в строке
     * @param names найденные названия
     */
    void printNames(const std::vector<std::string>& names)
    {
        if (names.empty())
        {
            std::cout << "ничего не найдено\n";
        }

        for (const std::string& name : names)
        {
            std::cout << name << '\n';
        }
    }

    /**
     * @brief выводит сведения о студенте, его специальности и кафедре
     * @param university вуз в котором учится студент
     * @param student найденный студент
     */
    void printStudent(const University& university, const Student& student)
    {
        std::cout << student.toString() << ", специальность "
                  << university.getSpecialty(student.getGroup()) << ", кафедра "
                  << university.getDepartment(student.getGroup()) << '\n';
    }

    /**
     * @brief читает строку и убирает лишние пробелы по краям
     * @param message подсказка для ввода
     * @return введенная строка
     */
    std::string readLine(const char* message)
    {
        std::cout << message;
        std::string line;
        std::getline(std::cin, line);
        const auto first = line.find_first_not_of(" \t\r");
        if (first == std::string::npos)
        {
            return {};
        }

        const auto last = line.find_last_not_of(" \t\r");
        return line.substr(first, last - first + 1);
    }

    /**
     * @brief выполняет выбранный поиск и выводит результат
     * @param university вуз в котором ищем данные
     * @param choice выбранный пункт меню
     * @param value то, что ввел пользователь
     */
    void showResult(const University& university, const char choice, const std::string& value)
    {
        switch (choice)
        {
        case BY_RECORD_BOOK:
        {
            if (university.hasStudent(value))
            {
                const Student& student = university.findStudentByRecordBook(value);
                printStudent(university, student);
            }
            else
            {
                std::cout << "студент не найден\n";
            }
            break;
        }
        case BY_NAME:
        {
            const auto students = university.findStudentsByName(value);
            if (students.empty())
            {
                std::cout << "студенты не найдены\n";
            }
            for (const Student& student : students)
            {
                printStudent(university, student);
            }
            break;
        }
        case SUBJECTS:
            printNames(university.getSubjects(value));
            break;
        case TEACHERS:
        {
            const auto teachers = university.getTeachers(value);
            if (teachers.empty())
            {
                std::cout << "преподаватели не найдены\n";
            }
            for (const Teacher& teacher : teachers)
            {
                std::cout << teacher.toString() << '\n';
            }
            break;
        }
        case GROUPS:
            printNames(university.getGroups(value));
            break;
        }
    }

    /**
     * @brief показывает меню и запрашивает данные для поиска
     * @param university вуз с заполненным расписанием
     */
    void runMenu(const University& university)
    {
        const char* const messages[] =
        {
            "номер зачетки, например 00101: ",
            "ФИО целиком, например Иванов Иван Сергеевич: ",
            "кафедра (ИЖТ, ИУиИБ, СУТИ, ВМЕН РОАТ, УТП или СГиЕН): ",
            "группа, например ТКИ-241: ",
            "специальность (Компьютерная безопасность, Прикладная информатика"
            " или Эксплуатация железных дорог): "
        };

        while (std::cin)
        {
            std::cout << '\n' << BY_RECORD_BOOK << " - студент по номеру зачетки\n"
                      << BY_NAME << " - студенты по ФИО\n"
                      << SUBJECTS << " - предметы кафедры\n"
                      << TEACHERS << " - преподаватели группы\n"
                      << GROUPS << " - группы по специальности\n"
                      << EXIT << " - выход\n";

            const std::string choice = readLine("номер пункта: ");
            if (!std::cin || (choice.size() == 1 && choice[0] == EXIT))
            {
                return;
            }
            if (choice.size() != 1 || choice[0] < BY_RECORD_BOOK || choice[0] > GROUPS)
            {
                std::cout << "выберите пункт от " << EXIT << " до " << GROUPS << "\n";
                continue;
            }

            const std::string value = readLine(messages[choice[0] - BY_RECORD_BOOK]);
            if (!std::cin)
            {
                return;
            }
            if (value.empty())
            {
                std::cout << "введите данные для поиска\n";
                continue;
            }

            showResult(university, choice[0], value);
        }
    }
}

/**
 * @brief заполняет вуз, выводит общий список людей и запускает поиск
 * @return 0 если программа завершилась без ошибок иначе 1
 */
int main(int argc, char* argv[])
{
    using namespace miit::university;

#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    try
    {
        if (argc == 2 && std::string(argv[1]) == "--test")
        {
            return Tests::runAll() == 0 ? 0 : 1;
        }

        University university;
        university.addGroup("ТКИ-241", "Компьютерная безопасность", "ИЖТ");
        university.addGroup("ТКИ-242", "Компьютерная безопасность", "ИЖТ");
        university.addGroup("ЗИИ-331", "Прикладная информатика", "СУТИ");
        university.addGroup("ЗИИ-332", "Прикладная информатика", "СУТИ");
        university.addGroup("ЗДМ-161", "Эксплуатация железных дорог", "УТП");
        university.addGroup("ЗДМ-162", "Эксплуатация железных дорог", "УТП");

        university.addSubject("ИЖТ", "Общий курс транспорта");
        university.addSubject("ИЖТ", "Общий курс беспилотных транспортных систем");
        university.addSubject("ИУиИБ", "Языки программирования");
        university.addSubject("ИУиИБ", "Дискретная математика");
        university.addSubject("СУТИ", "Базы данных");
        university.addSubject("СУТИ", "Современные технологии программирования");
        university.addSubject("ВМЕН РОАТ", "Дискретная математика");
        university.addSubject("ВМЕН РОАТ", "Теория графов и комбинаторика");
        university.addSubject("УТП", "Общий курс транспорта");
        university.addSubject("УТП", "Грузоведение");
        university.addSubject("СГиЕН", "Математика");
        university.addSubject("СГиЕН", "Физика");

        std::cout << "студенты и преподаватели РУТ (МИИТ)\n";
        printPerson(university.addStudent(Student("Иванов Иван Сергеевич", "00101", "ТКИ-241")));
        printPerson(university.addStudent(Student("Петрова Анна Олеговна", "00102", "ТКИ-242")));
        printPerson(university.addStudent(Student("Смирнов Павел Ильич", "00103", "ЗИИ-331")));
        printPerson(university.addStudent(Student("Иванов Иван Сергеевич", "00104", "ЗИИ-332")));
        printPerson(university.addStudent(Student("Егорова Вера Максимовна", "00105", "ЗДМ-161")));
        printPerson(university.addStudent(Student("Крылов Глеб Антонович", "00106", "ЗДМ-162")));
        printPerson(university.addTeacher(Teacher("Орлов Андрей Петрович", 11, "ИУиИБ")));
        printPerson(university.addTeacher(Teacher("Кузнецова Мария Игоревна", 12, "ИУиИБ")));
        printPerson(university.addTeacher(Teacher("Волков Сергей Львович", 21, "ИЖТ")));
        printPerson(university.addTeacher(Teacher("Белова Ольга Романовна", 31, "СУТИ")));
        printPerson(university.addTeacher(Teacher("Зайцев Илья Олегович", 32, "СУТИ")));
        printPerson(university.addTeacher(Teacher("Громова Ирина Павловна", 41, "ВМЕН РОАТ")));
        printPerson(university.addTeacher(Teacher("Фролов Максим Ильич", 51, "УТП")));
        printPerson(university.addTeacher(Teacher("Титова Елена Андреевна", 61, "СГиЕН")));

        university.addLesson(Lesson("ТКИ-241", "Языки программирования", LessonType::LECTURE, {11}));
        university.addLesson(Lesson("ТКИ-241", "Языки программирования", LessonType::LABORATORY, {11, 12}));
        university.addLesson(Lesson("ТКИ-241", "Общий курс транспорта", LessonType::PRACTICE, {21}));
        university.addLesson(Lesson("ТКИ-242", "Дискретная математика", LessonType::LECTURE, {12}));
        university.addLesson(Lesson("ТКИ-242", "Языки программирования", LessonType::LABORATORY, {11, 12}));
        university.addLesson(Lesson("ТКИ-242", "Общий курс транспорта", LessonType::LECTURE, {21}));

        university.addLesson(Lesson("ЗИИ-331", "Базы данных", LessonType::LABORATORY, {31, 32}));
        university.addLesson(Lesson("ЗИИ-331", "Дискретная математика", LessonType::LECTURE, {41}));
        university.addLesson(Lesson("ЗИИ-332", "Современные технологии программирования",
            LessonType::PRACTICE, {32}));
        university.addLesson(Lesson("ЗИИ-332", "Теория графов и комбинаторика", LessonType::LECTURE, {41}));

        university.addLesson(Lesson("ЗДМ-161", "Общий курс транспорта", LessonType::LECTURE, {51}));
        university.addLesson(Lesson("ЗДМ-161", "Математика", LessonType::PRACTICE, {61}));
        university.addLesson(Lesson("ЗДМ-162", "Грузоведение", LessonType::PRACTICE, {51}));
        university.addLesson(Lesson("ЗДМ-162", "Физика", LessonType::LECTURE, {61}));

        runMenu(university);
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "ошибка: " << error.what() << '\n';
        return 1;
    }
}
