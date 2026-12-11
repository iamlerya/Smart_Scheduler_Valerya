

#include "scheduler.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>



static std::string trim(const std::string& s) {
    
    std::size_t a = s.find_first_not_of(" \t\r\n");
    
    std::size_t b = s.find_last_not_of(" \t\r\n");
    
    return (a == std::string::npos) ? "" : s.substr(a, b - a + 1);
}

int toMinutes(const std::string& hhmm) {
    
    std::size_t p = hhmm.find(':');
    
    if (p == std::string::npos) throw std::runtime_error("Invalid time: " + hhmm);
    
    return std::stoi(hhmm.substr(0, p)) * 60 + std::stoi(hhmm.substr(p + 1));
}

std::string toText(int minutes) {
    
    std::string h = std::to_string(minutes / 60);
    
    std::string m = std::to_string(minutes % 60);
    
    if (h.size() < 2) h = "0" + h;
    
    if (m.size() < 2) m = "0" + m;
    
    return h + ":" + m;
}

unsigned daysToMask(const std::string& d) {
    
    const std::string valid = "LMWJV";   
    
    unsigned m = 0;
    
    for (char c : d) {
        
        std::size_t pos = valid.find(c);
        
        if (pos == std::string::npos)
        
            throw std::runtime_error(std::string("Invalid day: ") + c);
            
        m |= 1u << pos;
    }
    return m;
}

Section makeSection(const std::string& course, const std::string& sec,

                    const std::string& days, const std::string& start,
                    
                    const std::string& end) {
                        
    Section s;
    
    s.course = course;
    
    s.section = sec;
    
    s.daysText = days;
    
    s.days = daysToMask(days);
    
    s.start = toMinutes(start);
    
    s.end = toMinutes(end);
    
    if (s.start >= s.end)
    
        throw std::runtime_error("Invalid interval in " + s.name());
        
    return s;
}

std::vector<Course> loadCSV(const std::string& path) {
    
    std::ifstream f(path);
    
    if (!f) throw std::runtime_error("Could not open " + path);

    std::vector<Course> courses;
    
    std::string line;
    
    std::getline(f, line); 

    // se supone que acepte comas o punto y coma 
    
    char sep = (line.find(';') != std::string::npos &&
    
                line.find(',') == std::string::npos) ? ';' : ',';
                
    while (std::getline(f, line)) {
        
        line = trim(line);
        
        if (line.empty()) continue;
        
        std::vector<std::string> fields;
        
        std::stringstream ss(line);
        
        std::string field;
        
        while (std::getline(ss, field, sep)) {
            
            field = trim(field);
            
            
            if (field.size() >= 2 && field.front() == '"' && field.back() == '"')
            
                field = field.substr(1, field.size() - 2);   // ELIMINA LA COMILLAS ""
                
            fields.push_back(field);
            
        }
        
        if (fields.size() != 5) throw std::runtime_error("Invalid row: " + line);

        Section s = makeSection(fields[0], fields[1], fields[2], fields[3], fields[4]);
        
        // Se agrupa por curso, pero manteniendo el orden que aparecen
        
        Course* target = nullptr;
        
        for (Course& c : courses)
        
            if (c.code == s.course) target = &c;
            
        if (!target) {
            
            courses.push_back({s.course, {}});
            
            target = &courses.back();
            
        }
        target->sections.push_back(s);
    }
    return courses;
}

    /* Seccion de deteccion de los conflictos 
    Dos secciones chocan si comparten al menos un día (AND de máscaras != 0) y
    sus intervalos chocan. Los intervalos son semiabiertos que es si una termina 
    justo cuando otra empieza no hay conflictos */

bool hasConflict(const Section& a, const Section& b) {
    
    if ((a.days & b.days) == 0) return false;
    
    return a.start < b.end && b.start < a.end;
}

int conflictsWithSchedule(const Section& candidate, const std::vector<const Section*>& schedule) {
    
    for (std::size_t j = 0; j < schedule.size(); ++j)
    
        if (hasConflict(candidate, *schedule[j])) return static_cast<int>(j);
        
    return -1;
}

bool verify(const std::vector<const Section*>& schedule) {
    
    for (std::size_t x = 0; x < schedule.size(); ++x)
    
        for (std::size_t y = x + 1; y < schedule.size(); ++y)
        
            if (hasConflict(*schedule[x], *schedule[y])) return false;
            
    return true;
}

long long totalCombinations(const std::vector<Course>& courses) {
    
    long long t = 1;
    
    for (const Course& c : courses) t *= static_cast<long long>(c.sections.size());
    
    return t;
}


    /* seccion de backtracking
    Cada vez que una sección se considera candidata para el curso actual
    cada arista evaluada en el árbol de búsqueda
    intentos rechazados porque la sección choca con alguna ya
    Para la elegida esa rama y todo su subarbol se descartan.
    Las llamadas son las invocaciones de backtrack().
    Se cumple si sus intentos = podas + (llamadas - 1). */

Scheduler::Scheduler(const std::vector<Course>& courses, bool trace)

    : courses_(courses), trace_(trace) {}

const std::vector<std::vector<const Section*>>& Scheduler::search() {
    
    attempts = prunes = calls = 0;
    
    solutions_.clear();
    
    schedule_.clear();
    
    backtrack(0);
    
    return solutions_;
    
}

void Scheduler::log(std::size_t level, const std::string& text) const {
    
    if (trace_) std::cout << std::string(2 * level, ' ') << text << '\n';
    
}

    /*i = indice del curso que toca escoger,
    horario_ = secciones elegidas para los cursos 0, i-1,todas son compatibles 
    i == numero de cursos -> horario completo y valido.*/

void Scheduler::backtrack(std::size_t i) {
    
    ++calls;

    if (i == courses_.size()) {                             // caso base
    
        solutions_.push_back(schedule_);
        
        if (trace_) {
            
            std::string t = "SOLUTION #" + std::to_string(solutions_.size()) + ":";
            
            for (const Section* s : schedule_) t += " " + s->name();
            
            log(i, t);
            
        }
        return;
    }

    for (const Section& sec : courses_[i].sections) {       // decision al nivel i
    
        ++attempts;
        
        int clash = conflictsWithSchedule(sec, schedule_);
        
        if (clash >= 0) {                                   // prune
        
            ++prunes;
            log(i, "x " + sec.name() + " conflicts with " +
            
                       schedule_[clash]->name() + " -> prune");
                       
            continue;
            
        }
        
        log(i, "+ " + sec.name());
        
        schedule_.push_back(&sec);                          // seleccionar 
        
        backtrack(i + 1);                                   // explorar 
        
        schedule_.pop_back();                               // backtrack  
        
        log(i, "< backtrack: remove " + sec.name());
    }
}
