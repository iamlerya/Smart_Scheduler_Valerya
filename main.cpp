

#include "scheduler.h"

#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

static void printSection(const Section& s) {
    
    std::printf("  %-14s %-3s %s-%s\n", s.name().c_str(), s.daysText.c_str(),
    
                toText(s.start).c_str(), toText(s.end).c_str());
}

static void run(const std::string& path, std::size_t show, bool trace) {
    
    std::vector<Course> courses = loadCSV(path);
    
    std::size_t nSections = 0;
    
    for (const Course& c : courses) nSections += c.sections.size();

    std::string rule(50, '=');
    
    std::string dash(50, '-');
    
    std::cout << rule << "\nSMART SCHEDULER\n" << rule << '\n';
    
    std::cout << "File: " << path << '\n';
    
    std::cout << "Data: " << courses.size() << " courses, " << nSections << " sections\n";
    
    for (const Course& c : courses)
    
        std::cout << "  " << c.code << ": " << c.sections.size() << " sections\n";
        
    std::cout << "Possible complete combinations, no pruning: "
    
              << totalCombinations(courses) << '\n' << dash << '\n';

    if (trace) std::cout << "Search trace:\n";
    
    Scheduler sch(courses, trace);
    
    const auto& sols = sch.search();
    
    if (trace) std::cout << dash << '\n';

    if (sols.empty()) {
        
        std::cout << "No valid schedule exists, every combination has a conflict.\n"
        
                     "Valid schedules: 0\n";
                     
    } else {
        std::cout << "Valid schedules: " << sols.size() << '\n';
        
        for (std::size_t k = 0; k < sols.size() && k < show; ++k) {
            
            std::cout << "\nSchedule " << k + 1 << ":  [verified: "
                      << (verify(sols[k]) ? "OK" : "ERROR: has a conflict") << "]\n";
                      
            for (const Section* s : sols[k]) printSection(*s);
        }
        if (sols.size() > show)
        
            std::cout << "\n(... " << sols.size() - show << " more schedules not shown)\n";
    }

    std::cout << dash << '\n';
    
    std::cout << "Options attempted:     " << sch.attempts << '\n';
    
    std::cout << "Conflict prunes:       " << sch.prunes << '\n';
    
    std::cout << "Recursive calls:       " << sch.calls << '\n';
    
    std::cout << rule << '\n';
}

// Encuentra el archivo incluso si el programa esta en otro archivo 


static std::string dataPath(const std::string& name, const std::string& exe) {
    
    std::string exeDir;
    
    std::size_t p = exe.find_last_of("/\\");
    
    if (p != std::string::npos) exeDir = exe.substr(0, p + 1);
    
    const std::string candidates[] = {
        
        "data/" + name, "../data/" + name, "../../data/" + name,
        
        exeDir + "data/" + name, exeDir + "../data/" + name,
    };
    for (const std::string& c : candidates)
    
        if (std::ifstream(c)) return c;
        
    return "data/" + name;   // mostrar error si no se encuentra
}

static void menu(const std::string& exe) {
    
    const std::string base = dataPath("smart_scheduler_ejemplo.csv", exe);
    
    const std::string noSol = dataPath("smart_scheduler_sin_solucion.csv", exe);
    
    while (true) {
        
        std::cout << "\nSMART SCHEDULER - Menu\n"
        
                  << "  1) Base data (smart_scheduler_ejemplo.csv)\n"
                  
                  << "  2) No-solution case (smart_scheduler_sin_solucion.csv)\n"
                  
                  << "  3) Load another CSV file\n"
                  
                  << "  4) Base data with recursive trace\n"
                  
                  << "  5) Base data showing ALL schedules\n"
                  
                  << "  0) Exit\n"
                  
                  << "Option: ";
                  
        std::string op;
        
        if (!std::getline(std::cin, op) || op == "0") break;
        
        try {
            
            if (op == "1") run(base, 5, false);
            
            else if (op == "2") run(noSol, 5, false);
            
            else if (op == "3") {
                
                std::cout << "CSV path: ";
                
                std::string path;
                
                std::getline(std::cin, path);
                
                run(path, 5, false);
            }
            
            else if (op == "4") run(base, 5, true);
            
            else if (op == "5") run(base, static_cast<std::size_t>(-1), false);
            
            else std::cout << "Invalid option.\n";
            
        } catch (const std::exception& e) {
            
            std::cout << "Error loading data: " << e.what() << '\n';
        }
    }
}

int main(int argc, char* argv[]) {
    
    if (argc <= 1) {
        
        menu(argv[0]);
        
        return 0;
    }
    std::size_t show = 5;
    
    bool trace = false;
    
    for (int i = 2; i < argc; ++i) {
        
        if (std::strcmp(argv[i], "-n") == 0 && i + 1 < argc) show = std::stoul(argv[++i]);
        
        else if (std::strcmp(argv[i], "--trace") == 0) trace = true;
    }
    try {
        
        run(argv[1], show, trace);
        
    } catch (const std::exception& e) {
        
        std::cerr << "Error: " << e.what() << '\n';
        
        return 1;
        
    }
    return 0;
}
