#include <iostream>
#include <chrono>
#include <string>
#include <unordered_map>
#include <iomanip>


struct ProfileData {
    long long totalTime = 0;  // Total execution time in microseconds
    int callCount = 0;         // Number of times the function was called
};

class Profiler {
public:
    // Get the singleton instance
    static Profiler& getInstance() {
        static Profiler instance;
        return instance;
    }

    // Record a function execution
    void recordExecution(const std::string& functionName, long long duration) {
        auto& data = profileMap[functionName];
        data.totalTime += duration;
        data.callCount++;
    }

    // Print a formatted report of all profiled functions
    void printReport() const {
        std::cout << "\n";
        std::cout << "========================================\n";
        std::cout << "        PERFORMANCE REPORT\n";
        std::cout << "========================================\n\n";

        // Column headers
        std::cout << std::left 
                  << std::setw(30) << "Function"
                  << std::setw(12) << "Calls"
                  << std::setw(18) << "Total Time (ms)"
                  << std::setw(18) << "Avg Time (ms)"
                  << "\n";
        std::cout << std::string(78, '-') << "\n";

        // Print each function's profiling data
        for (const auto& [name, data] : profileMap) {
            double totalMs = data.totalTime / 1000.0;
            double avgMs = totalMs / data.callCount;

            std::cout << std::left 
                      << std::setw(30) << name
                      << std::setw(12) << data.callCount
                      << std::setw(18) << std::fixed << std::setprecision(3) << totalMs
                      << std::setw(18) << std::fixed << std::setprecision(3) << avgMs
                      << "\n";
        }

        std::cout << "========================================\n";
    }

    // Clear all profiling data
    void reset() {
        profileMap.clear();
    }

private:
    // Private constructor for singleton pattern
    Profiler() = default;
    
    // Delete copy constructor and assignment operator
    Profiler(const Profiler&) = delete;
    Profiler& operator=(const Profiler&) = delete;

    // Storage for all profiling data
    std::unordered_map<std::string, ProfileData> profileMap;
};

// ============================================================================
// ScopedTimer: RAII timer that automatically measures function execution time
// ============================================================================
class ScopedTimer {
public:
    // Constructor: Start timing when created
    explicit ScopedTimer(const std::string& name) 
        : functionName(name)
        , startTime(std::chrono::high_resolution_clock::now()) {
    }

    // Destructor: Stop timing and record results when destroyed
    ~ScopedTimer() {
        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
            endTime - startTime
        ).count();

        Profiler::getInstance().recordExecution(functionName, duration);
    }

private:
    std::string functionName;
    std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
};

// ============================================================================
// Macro for easy profiling - automatically uses function name
// ============================================================================
#define PROFILE_FUNCTION() ScopedTimer timer(__FUNCTION__)

// ============================================================================
// Example Functions to Demonstrate Profiling
// ============================================================================

// Simulates a fast operation
void fastFunction() {
    PROFILE_FUNCTION();
    
    int sum = 0;
    for (int i = 0; i < 1000; ++i) {
        sum += i;
    }
}

// Simulates a medium-speed operation
void mediumFunction() {
    PROFILE_FUNCTION();
    
    int sum = 0;
    for (int i = 0; i < 100000; ++i) {
        sum += i * i;
    }
}

// Simulates a slower operation
void slowFunction() {
    PROFILE_FUNCTION();
    
    double result = 0.0;
    for (int i = 0; i < 1000000; ++i) {
        result += std::sqrt(i);
    }
}

// Function that calls other functions
void compositeFunction() {
    PROFILE_FUNCTION();
    
    fastFunction();
    mediumFunction();
}

int main() {
    std::cout << "Starting performance profiling demo...\n";
    std::cout << "Running test functions...\n\n";

    // Call functions different numbers of times
    for (int i = 0; i < 100; ++i) {
        fastFunction();
    }

    for (int i = 0; i < 50; ++i) {
        mediumFunction();
    }

    for (int i = 0; i < 10; ++i) {
        slowFunction();
    }

    for (int i = 0; i < 20; ++i) {
        compositeFunction();
    }

    // Print the profiling report
    Profiler::getInstance().printReport();

    return 0;
}
