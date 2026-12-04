#include "Teacher.h"
#include <fstream>
#include <iomanip>
#include <sstream>

TeacherStore::TeacherStore(const std::string& file) : path(file) {}
bool TeacherStore::load() {
    teachers.clear(); std::ifstream in(path); if (!in) return true;
    std::string line;
    while (std::getline(in,line)) {
        std::istringstream row(line); Teacher t;
        if (!(row >> t.id >> std::quoted(t.name) >> std::quoted(t.email) >> std::quoted(t.department) >> std::quoted(t.password)) || t.id<=0) return false;
        teachers.push_back(t);
    }
    return !in.bad();
}
bool TeacherStore::save() const {
    std::ofstream out(path,std::ios::trunc); if (!out) return false;
    for (const auto& t:teachers) out << t.id << ' ' << std::quoted(t.name) << ' ' << std::quoted(t.email) << ' ' << std::quoted(t.department) << ' ' << std::quoted(t.password) << '\n';
    return static_cast<bool>(out);
}
Teacher* TeacherStore::find(int id) { for (auto& t:teachers) if(t.id==id) return &t; return nullptr; }
int TeacherStore::registerTeacher(const Teacher& input) {
    for (const auto& t:teachers) if(t.email==input.email) return -1;
    Teacher t=input; t.id=1001; for(const auto& x:teachers) if(x.id>=t.id) t.id=x.id+1;
    teachers.push_back(t); return t.id;
}
bool TeacherStore::changePassword(int id,const std::string& password) { Teacher* t=find(id); if(!t||password.empty()) return false; t->password=password; return true; }
