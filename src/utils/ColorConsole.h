#pragma once
#include <string>

// ANSI color codes for console output
namespace Color {
    // Reset
    inline const std::string RESET   = "\033[0m";
    
    // Regular colors
    inline const std::string BLACK   = "\033[30m";
    inline const std::string RED     = "\033[31m";
    inline const std::string GREEN   = "\033[32m";
    inline const std::string YELLOW  = "\033[33m";
    inline const std::string BLUE    = "\033[34m";
    inline const std::string MAGENTA = "\033[35m";
    inline const std::string CYAN    = "\033[36m";
    inline const std::string WHITE   = "\033[37m";
    
    // Bold
    inline const std::string BOLD       = "\033[1m";
    inline const std::string BOLD_RED   = "\033[1;31m";
    inline const std::string BOLD_GREEN = "\033[1;32m";
    inline const std::string BOLD_YELLOW= "\033[1;33m";
    inline const std::string BOLD_BLUE  = "\033[1;34m";
    inline const std::string BOLD_MAGENTA = "\033[1;35m";
    inline const std::string BOLD_CYAN  = "\033[1;36m";
    inline const std::string BOLD_WHITE = "\033[1;37m";
    
    // Background
    inline const std::string BG_RED    = "\033[41m";
    inline const std::string BG_GREEN  = "\033[42m";
    inline const std::string BG_YELLOW = "\033[43m";
    inline const std::string BG_BLUE   = "\033[44m";
    inline const std::string BG_MAGENTA= "\033[45m";
    inline const std::string BG_CYAN   = "\033[46m";

    // Dim
    inline const std::string DIM = "\033[2m";
    
    // Underline
    inline const std::string UNDERLINE = "\033[4m";

    // Enable ANSI on Windows
    inline void enableANSI() {
#ifdef _WIN32
        // Enable Virtual Terminal Processing on Windows 10+
        #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
        #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
        #endif
        void* hOut = GetStdHandle((unsigned long)-11); // STD_OUTPUT_HANDLE
        unsigned long dwMode = 0;
        // GetConsoleMode / SetConsoleMode calls
        // Fallback: just hope the terminal supports ANSI
#endif
    }

    // Colorize text
    inline std::string colorize(const std::string& text, const std::string& color) {
        return color + text + RESET;
    }

    // Grade color
    inline std::string gradeColor(const std::string& grade) {
        if (grade == "A++" || grade == "A+" || grade == "A") return BOLD_GREEN;
        if (grade == "B+" || grade == "B") return BOLD_YELLOW;
        if (grade == "C+" || grade == "C") return YELLOW;
        if (grade == "D") return RED;
        if (grade == "F") return BOLD_RED;
        return WHITE;
    }

    // Performance color (green=fast, red=slow)
    inline std::string perfColor(double value, double best, double worst) {
        if (worst <= best) return WHITE;
        double ratio = (value - best) / (worst - best);
        if (ratio < 0.2) return BOLD_GREEN;
        if (ratio < 0.4) return GREEN;
        if (ratio < 0.6) return YELLOW;
        if (ratio < 0.8) return RED;
        return BOLD_RED;
    }
}
