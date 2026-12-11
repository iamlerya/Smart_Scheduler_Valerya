

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <string>
#include <vector>

// una seccion siempre es dos o mas dias a la misma hora
struct Section {
    
    std::string course;    // ejemplo: COMP3010
    
    std::string section;   // ejemplo: 010
    
    std::string daysText;  // ejemplo: LW
    
    unsigned days = 0;     // L=1, M=2, W=4, J=8, V=16
    
    int start = 0;         // minutos desde la mwedia noche
    
    int end = 0;

    std::string name() const { return course + "-" + section; }
};

// curso con todas sus secciones disponibles 
struct Course {
    
    std::string code;
    
    std::vector<Section> sections;
};

// Ayuda a convertir 
int toMinutes(const std::string& hhmm);       

std::string toText(int minutes);              

unsigned daysToMask(const std::string& d);    

Section makeSection(const std::string& course, const std::string& sec,

                    const std::string& days, const std::string& start,
                    
                    const std::string& end);

// cargando curso, seccion, dia, incio y final 

std::vector<Course> loadCSV(const std::string& path);

// detecta un conflicto
bool hasConflict(const Section& a, const Section& b);

// Regresa el indice de la primera seccion que conflige con el horario
int conflictsWithSchedule(const Section& candidate, const std::vector<const Section*>& schedule);

// Verificación independiente por pares
bool verify(const std::vector<const Section*>& schedule);

// busqueda de Backtracking 
class Scheduler {
    
public:

    explicit Scheduler(const std::vector<Course>& courses, bool trace = false);
    
    const std::vector<std::vector<const Section*>>& search();

    long long attempts = 0;   // secciones consideradas
    
    long long prunes = 0;     // rechaza po un conflicto
    
    long long calls = 0;      // llama a una funcion recursiva 

private:

    void backtrack(std::size_t i);
    
    void log(std::size_t level, const std::string& text) const;

    const std::vector<Course>& courses_;
    
    bool trace_;
    
    std::vector<const Section*> schedule_;                  // horario parcial 
    
    std::vector<std::vector<const Section*>> solutions_;
};

long long totalCombinations(const std::vector<Course>& courses);

#endif
