#include "Tests.h"

#include "University.h"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
    using namespace miit::university;

    /**
     * @brief прерывает тест, если условие не выполнилось
     * @param condition что проверяем
     * @param message описание ошибки
     */
    void require(const bool condition, const char* message)
    {
        if (!condition)
        {
            throw std::runtime_error(message);
        }
    }

    /**
     * @brief проверяет что программа отклоняет неверные данные
     * @tparam T тип переданной функции
     * @param action действие которое должно вызвать ошибку
     * @param message что пошло не так, если ошибки не было
     */
    template <typename T>
    void requireInvalidArgument(const T& action, const char* message)
    {
        try
        {
            action();
        }
        catch (const std::invalid_argument&)
        {
            return;
        }

        throw std::runtime_error(message);
    }

    /**
     * @brief создает вуз с двумя кафедрами и тремя группами
     * @return данные для проверки поиска и расписания
     */
    University makeUniversity()
    {
        University university;
        university.addGroup("ТКИ-241", "Компьютерная безопасность", "ИЖТ");
        university.addGroup("ТКИ-242", "Компьютерная безопасность", "ИЖТ");
        university.addGroup("ЗИИ-331", "Прикладная информатика", "СУТИ");
        university.addSubject("ИУиИБ", "Дискретная математика");
        university.addSubject("ИУиИБ", "Языки программирования");
        university.addSubject("ВМ", "Алгебра");
        university.addTeacher(Teacher("Орлов Иван Олегович", 1, "ИУиИБ"));
        university.addTeacher(Teacher("Петрова Анна Ильинична", 2, "ИУиИБ"));
        university.addTeacher(Teacher("Васильев Петр Олегович", 3, "ВМ"));
        return university;
    }

    /**
     * @brief проверяет данные студента и преподавателя через общий класс
     */
    void testPeople()
    {
        const Student student("Котов Иван Олегович", "0031", "ТКИ-241");
        const Teacher teacher("Орлова Анна Ильинична", 7, "ВМ");
        const std::vector<std::reference_wrapper<const Person>> people = {student, teacher};

        require(people[0].get().getFullName() == "Котов Иван Олегович", "потерялось ФИО студента");
        require(people[0].get().toString() == "студент: Котов Иван Олегович, зачетка 0031, группа ТКИ-241",
            "неверно показаны данные студента");
        require(people[1].get().toString() ==
            "преподаватель: Орлова Анна Ильинична, табельный номер 7, кафедра ВМ",
            "неверно показаны данные преподавателя");
    }

    /**
     * @brief проверяет создание студента и преподавателя с неверными данными
     */
    void testInvalidPeople()
    {
        requireInvalidArgument([] { Student("", "01", "ЗИИ-331"); }, "принято пустое ФИО");
        requireInvalidArgument([] { Student("Иванов", "", "ЗИИ-331"); }, "не проверен номер зачетки");
        requireInvalidArgument([] { Student("Иванов", "01", ""); }, "принят студент без группы");
        requireInvalidArgument([] { Teacher("Иванов", 0, "ИУиИБ"); }, "принят нулевой номер");
        requireInvalidArgument([] { Teacher("Иванов", 1, ""); }, "принят преподаватель без кафедры");
    }

    /**
     * @brief проверяет поиск по номеру с нулями в начале
     */
    void testRecordBook()
    {
        University university = makeUniversity();
        const Student& student = university.addStudent(Student("Иванов Иван Сергеевич", "001", "ТКИ-241"));
        university.addStudent(Student("Котов Олег Петрович", "1", "ЗИИ-331"));

        const auto found = university.findStudentByRecordBook("001");
        require(found && &found->get() == &student, "найден другой студент");
        require(found->get().getGroup() == "ТКИ-241" && found->get().getRecordBook() == "001",
            "неверная группа или номер зачетки");
        require(university.findStudentByRecordBook("01") == std::nullopt, "найдена чужая зачетка");
    }

    /**
     * @brief проверяет поиск двух студентов, у которых полностью совпало ФИО
     */
    void testFullName()
    {
        University university = makeUniversity();
        const std::string name = "Иванов Иван Сергеевич";
        const Student& first = university.addStudent(Student(name, "11", "ТКИ-241"));
        university.addStudent(Student("Иванов Иван Андреевич", "12", "ТКИ-241"));
        const Student& second = university.addStudent(Student(name, "13", "ЗИИ-331"));

        const auto found = university.findStudentsByName(name);
        require(found.size() == 2 && &found[0].get() == &first && &found[1].get() == &second,
            "нужно найти обоих студентов с указанным ФИО");
        require(university.findStudentsByName("Иванов").empty(), "совпала только фамилия");
    }

    /**
     * @brief проверяет что одна зачетка не может принадлежать двум студентам
     */
    void testDuplicateRecordBook()
    {
        University university = makeUniversity();
        const Student& first = university.addStudent(Student("Петров", "1", "ЗИИ-331"));
        requireInvalidArgument([&university]
        {
            university.addStudent(Student("Сидоров", "1", "ТКИ-241"));
        }, "принят повторный номер зачетки");
        require(&university.findStudentByRecordBook("1").value().get() == &first, "первого студента заменили");
    }

    /**
     * @brief проверяет попытку зачислить студента в неизвестную группу
     */
    void testMissingGroup()
    {
        University university;
        requireInvalidArgument([&university]
        {
            university.addStudent(Student("Петров", "1", "ЗИИ-331"));
        }, "студент добавлен в несуществующую группу");
        require(university.findStudentByRecordBook("1") == std::nullopt, "студент остался в списке");
    }

    /**
     * @brief проверяет что у преподавателей разные табельные номера
     */
    void testDuplicateTeacher()
    {
        University university = makeUniversity();
        requireInvalidArgument([&university]
        {
            university.addTeacher(Teacher("Петров", 1, "ВМ"));
        }, "принят повторный табельный номер");
    }

    /**
     * @brief проверяет список предметов кафедры даже если занятий еще нет
     */
    void testSubjects()
    {
        University university = makeUniversity();
        university.addSubject("ИУиИБ", "Дискретная математика");
        const std::vector<std::string> expected = {"Дискретная математика", "Языки программирования"};
        require(university.getSubjects("ИУиИБ") == expected, "неверный список предметов");
        require(university.getSubjects("Физика").empty(), "найдена неизвестная кафедра");
    }

    /**
     * @brief проверяет выбор групп по специальности
     */
    void testGroups()
    {
        const University university = makeUniversity();
        const std::vector<std::string> expected = {"ТКИ-241", "ТКИ-242"};
        require(university.getGroups("Компьютерная безопасность") == expected,
            "неверный список групп");
        require(university.getGroups("Экономика").empty(), "найдена неизвестная специальность");
    }

    /**
     * @brief проверяет кафедры обеих групп ТКИ и группы другого направления
     */
    void testGroupDepartment()
    {
        const University university = makeUniversity();
        require(university.getDepartment("ТКИ-241") == "ИЖТ", "неверная кафедра у ТКИ-241");
        require(university.getDepartment("ТКИ-242") == "ИЖТ", "неверная кафедра у ТКИ-242");
        require(university.getDepartment("ЗИИ-331") == "СУТИ", "неверная кафедра у ЗИИ-331");
    }

    /**
     * @brief проверяет как определяется специальность студента по его группе
     */
    void testSpecialty()
    {
        University university = makeUniversity();
        const Student& student = university.addStudent(Student("Петров", "1", "ЗИИ-331"));
        require(university.getSpecialty(student.getGroup()) == "Прикладная информатика",
            "найдена другая специальность");

        try
        {
            university.getSpecialty("нет такой группы");
        }
        catch (const std::out_of_range&)
        {
            return;
        }

        throw std::runtime_error("найдена специальность несуществующей группы");
    }

    /**
     * @brief проверяет, что группу нельзя записать на две специальности
     */
    void testDuplicateGroup()
    {
        University university = makeUniversity();
        requireInvalidArgument([&university]
        {
            university.addGroup("ЗИИ-331", "Экономика", "ЭИФ");
        }, "группа добавлена второй раз");
        require(university.getGroups("Экономика").empty(), "у группы сменилась специальность");
        require(university.getDepartment("ЗИИ-331") == "СУТИ", "у группы сменилась кафедра");
    }

    /**
     * @brief проверяет пустые названия при заполнении вуза
     */
    void testEmptyNames()
    {
        University university;
        requireInvalidArgument([&university] { university.addGroup("", "Экономика", "ЭИФ"); },
            "принята группа без названия");
        requireInvalidArgument([&university] { university.addGroup("ЗИИ-331", "", "СУТИ"); },
            "принята группа без специальности");
        requireInvalidArgument([&university] { university.addGroup("ТКИ-242", "Компьютерная безопасность", ""); },
            "принята группа без кафедры");
        requireInvalidArgument([&university] { university.addSubject("", "Алгебра"); },
            "принят предмет без кафедры");
        requireInvalidArgument([&university] { university.addSubject("ВМ", ""); },
            "принят предмет без названия");
    }

    /**
     * @brief проверяет данные лабораторной и поиск обоих преподавателей
     */
    void testLaboratory()
    {
        University university = makeUniversity();
        const Lesson lesson("ТКИ-241", "Языки программирования", LessonType::LABORATORY, {1, 2});
        require(lesson.getType() == LessonType::LABORATORY, "потерялся вид занятия");
        require(lesson.getSubject() == "Языки программирования", "изменился предмет");
        university.addLesson(lesson);

        const auto teachers = university.getTeachers("ТКИ-241");
        require(teachers.size() == 2, "у лабораторной должно быть два преподавателя");
        require(teachers[0].get().getNumber() == 1 && teachers[1].get().getNumber() == 2,
            "найдены другие преподаватели");
    }

    /**
     * @brief проверяет число преподавателей и повторы на лабораторной
     */
    void testInvalidLaboratory()
    {
        requireInvalidArgument([] { Lesson("ТКИ-241", "Физика", LessonType::LABORATORY, {}); },
            "принята лабораторная без преподавателей");
        requireInvalidArgument([] { Lesson("ТКИ-241", "Физика", LessonType::LABORATORY, {1}); },
            "лабораторную ведет один преподаватель");
        requireInvalidArgument([] { Lesson("ТКИ-241", "Физика", LessonType::LABORATORY, {1, 1}); },
            "один преподаватель записан дважды");
        requireInvalidArgument([] { Lesson("ТКИ-241", "Физика", LessonType::LABORATORY, {1, 2, 3}); },
            "лабораторную ведут трое");
    }

    /**
     * @brief проверяет неверные данные лекции и практики
     */
    void testInvalidLesson()
    {
        requireInvalidArgument([] { Lesson("", "Физика", LessonType::LECTURE, {1}); },
            "принята лекция без группы");
        requireInvalidArgument([] { Lesson("ТКИ-241", "", LessonType::PRACTICE, {1}); },
            "принята практика без предмета");
        requireInvalidArgument([] { Lesson("ТКИ-241", "Физика", LessonType::LECTURE, {}); },
            "принята лекция без преподавателя");
        requireInvalidArgument([] { Lesson("ТКИ-241", "Физика", LessonType::PRACTICE, {1, 2}); },
            "принята практика с двумя преподавателями");
    }

    /**
     * @brief проверяет поиск по группе с занятиями разных кафедр
     */
    void testTeachers()
    {
        University university = makeUniversity();
        university.addLesson(Lesson("ТКИ-241", "Дискретная математика", LessonType::LECTURE, {1}));
        university.addLesson(Lesson("ТКИ-241", "Языки программирования", LessonType::LABORATORY, {1, 2}));
        university.addLesson(Lesson("ТКИ-241", "Алгебра", LessonType::PRACTICE, {3}));
        university.addLesson(Lesson("ТКИ-242", "Алгебра", LessonType::LECTURE, {3}));

        const auto teachers = university.getTeachers("ТКИ-241");
        require(teachers.size() == 3, "преподаватель потерялся или попал в список дважды");
        require(teachers[0].get().getNumber() == 1 && teachers[1].get().getNumber() == 2 &&
            teachers[2].get().getNumber() == 3, "неверный состав преподавателей");
        const auto other = university.getTeachers("ТКИ-242");
        require(other.size() == 1 && other[0].get().getNumber() == 3, "смешаны занятия разных групп");
        require(university.getTeachers("ЗИИ-331").empty(), "у группы еще нет занятий");
    }

    /**
     * @brief проверяет двух преподавателей с одинаковым ФИО
     */
    void testSameTeacherName()
    {
        University university = makeUniversity();
        university.addTeacher(Teacher("Орлов Иван Олегович", 4, "ИУиИБ"));
        university.addLesson(Lesson("ТКИ-241", "Языки программирования", LessonType::LABORATORY, {1, 4}));

        const auto teachers = university.getTeachers("ТКИ-241");
        require(teachers.size() == 2 && teachers[0].get().getNumber() != teachers[1].get().getNumber(),
            "преподавателей с одинаковым ФИО посчитали за одного");
    }

    /**
     * @brief проверяет что занятие с ошибкой не попадает в расписание
     */
    void testMissingLessonData()
    {
        University university = makeUniversity();
        requireInvalidArgument([&university]
        {
            university.addLesson(Lesson("нет такой группы", "Алгебра", LessonType::LECTURE, {3}));
        }, "принято занятие неизвестной группы");
        requireInvalidArgument([&university]
        {
            university.addLesson(Lesson("ТКИ-241", "Языки программирования", LessonType::LABORATORY, {1, 5}));
        }, "не проверен второй преподаватель");
        requireInvalidArgument([&university]
        {
            university.addLesson(Lesson("ТКИ-241", "Алгебра", LessonType::LECTURE, {1}));
        }, "кафедра не ведет этот предмет");
        requireInvalidArgument([&university]
        {
            university.addLesson(Lesson("ТКИ-241", "Физика", LessonType::LECTURE, {3}));
        }, "принят неизвестный предмет");
        require(university.getTeachers("ТКИ-241").empty(), "в расписании осталось неверное занятие");
    }

    /**
     * @brief проверяет все виды поиска в пустом вузе
     */
    void testEmptyUniversity()
    {
        const University university;
        require(university.findStudentByRecordBook("1") == std::nullopt, "найдена лишняя зачетка");
        require(university.findStudentsByName("Иванов").empty(), "найден лишний студент");
        require(university.getSubjects("ВМ").empty(), "найден лишний предмет");
        require(university.getTeachers("ТКИ-241").empty(), "найден лишний преподаватель");
        require(university.getGroups("Экономика").empty(), "найдена лишняя группа");
    }

    /**
     * @brief запускает один тест и учитывает его результат
     * @param name название теста
     * @param test функция с проверками
     * @param total сколько тестов запущено
     * @param failed сколько тестов завершилось с ошибкой
     */
    void runTest(const char* name, void (*test)(), int& total, int& failed)
    {
        ++total;
        try
        {
            test();
            std::cout << "[OK] " << name << '\n';
        }
        catch (const std::exception& error)
        {
            ++failed;
            std::cerr << "[FAIL] " << name << ": " << error.what() << '\n';
        }
        catch (...)
        {
            ++failed;
            std::cerr << "[FAIL] " << name << ": неизвестная ошибка\n";
        }
    }
}

int Tests::runAll()
{
    int total = 0;
    int failed = 0;
    runTest("общий список студентов и преподавателей", testPeople, total, failed);
    runTest("ошибки в данных людей", testInvalidPeople, total, failed);
    runTest("поиск по зачетке", testRecordBook, total, failed);
    runTest("поиск по полному ФИО", testFullName, total, failed);
    runTest("повтор номера зачетки", testDuplicateRecordBook, total, failed);
    runTest("зачисление в неизвестную группу", testMissingGroup, total, failed);
    runTest("повтор табельного номера", testDuplicateTeacher, total, failed);
    runTest("предметы кафедры", testSubjects, total, failed);
    runTest("группы по специальности", testGroups, total, failed);
    runTest("кафедра группы", testGroupDepartment, total, failed);
    runTest("специальность студента", testSpecialty, total, failed);
    runTest("повтор названия группы", testDuplicateGroup, total, failed);
    runTest("пустые названия", testEmptyNames, total, failed);
    runTest("два преподавателя на лабораторной", testLaboratory, total, failed);
    runTest("ошибки в составе преподавателей", testInvalidLaboratory, total, failed);
    runTest("ошибки в данных занятия", testInvalidLesson, total, failed);
    runTest("преподаватели группы без повторов", testTeachers, total, failed);
    runTest("преподаватели с одинаковым ФИО", testSameTeacherName, total, failed);
    runTest("занятия с неверными данными", testMissingLessonData, total, failed);
    runTest("поиск в пустом вузе", testEmptyUniversity, total, failed);

    std::cout << "\nвсего тестов: " << total << ", ошибок: " << failed << '\n';
    return failed;
}
