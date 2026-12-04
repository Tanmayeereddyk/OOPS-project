#ifndef TEACHER_H
#define TEACHER_H
#include <string>
#include <vector>

struct Teacher {
    int id = 0;
    std::string name, email, department, password;
};

class TeacherStore {
    std::vector<Teacher> teachers;
    const std::string path;
public:
    explicit TeacherStore(const std::string& file = "data/teachers.txt");
    bool load();
    bool save() const;
    Teacher* find(int id);
    const std::vector<Teacher>& all() const { return teachers; }
    int registerTeacher(const Teacher& teacher);
    bool changePassword(int id, const std::string& password);
};
#endif
