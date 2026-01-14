# Performance_Profiler
A lightweight, header-only performance profiling tool for C++ applications. This profiler helps you identify performance bottlenecks by measuring function execution times with minimal overhead.

##  What is This?

This is a **function-level performance profiler** that measures how long your functions take to execute and how many times they're called. It's designed to help developers:

- Find slow functions in their code
- Identify performance bottlenecks
- Measure optimization improvements
- Understand where CPU time is spent

##  Features

- **Zero Dependencies** - Uses only C++ Standard Library
- **RAII-Based** - Automatic timing with scope-based cleanup
- **Easy Integration** - Single macro to profile any function
- **Minimal Overhead** - Lightweight design with minimal performance impact
- **Clean Reports** - Formatted output showing timing statistics
- **Modern C++** - Uses C++17 features and best practices

##  Quick Start

### Basic Usage

```cpp
#include "profiler.h"

void myFunction() {
    PROFILE_FUNCTION();  // Just add this line!
    
    // Your code here
    for (int i = 0; i < 1000000; ++i) {
        // Do something
    }
}

int main() {
    // Call your functions
    myFunction();
    myFunction();
    myFunction();
    
    // Print the report
    Profiler::getInstance().printReport();
    
    return 0;
}
```

### Advanced Usage

```cpp
void complexFunction() {
    PROFILE_FUNCTION();
    
    // Profile nested scopes
    {
        ScopedTimer timer("database_query");
        // Database operation
    }
    
    {
        ScopedTimer timer("data_processing");
        // Processing logic
    }
}
```

##  Output Example

```
========================================
        PERFORMANCE REPORT
========================================

Function                      Calls       Total Time (ms)   Avg Time (ms)     
------------------------------------------------------------------------------
fastFunction                  100         0.523             0.005             
mediumFunction                50          45.231            0.905             
slowFunction                  10          892.445           89.245            
compositeFunction             20          912.103           45.605            
========================================
```

##  How It Works

1. **PROFILE_FUNCTION()** macro creates a `ScopedTimer` object
2. **ScopedTimer** starts timing when created (constructor)
3. When the function ends, the timer is destroyed (destructor)
4. Destructor calculates elapsed time and sends it to **Profiler**
5. **Profiler** stores all timing data in a map
6. **printReport()** displays formatted statistics

## 📝 API Reference

### Macro

```cpp
PROFILE_FUNCTION()
```
- Place at the start of any function you want to profile
- Automatically uses the function name

### Profiler Class

```cpp
// Get the singleton instance
Profiler& profiler = Profiler::getInstance();

// Print profiling report
profiler.printReport();

// Clear all data
profiler.reset();
```

### ScopedTimer Class

```cpp
// Manual timer with custom name
ScopedTimer timer("custom_operation");
// Timer automatically stops when it goes out of scope
```

## 🎓 Use Cases

### 1. **Finding Bottlenecks**
```cpp
void processData() {
    PROFILE_FUNCTION();
    loadData();      // Which part is slow?
    transformData(); // This function?
    saveData();      // Or this one?
}
```

### 2. **Comparing Algorithms**
```cpp
void bubbleSort() { PROFILE_FUNCTION(); /* ... */ }
void quickSort()  { PROFILE_FUNCTION(); /* ... */ }

// Compare which is faster
```

### 3. **Measuring Optimizations**
```cpp
// Before optimization
void oldImplementation() { PROFILE_FUNCTION(); /* ... */ }

// After optimization
void newImplementation() { PROFILE_FUNCTION(); /* ... */ }

// Compare the results
```

##  Design Patterns Used

1. **RAII (Resource Acquisition Is Initialization)**
   - Automatic timing management
   - No manual start/stop needed

2. **Singleton Pattern**
   - Single global profiler instance
   - Centralized data collection

3. **Template Method Pattern**
   - Consistent timing mechanism
   - Extensible design

##  Compilation

```bash
# Compile with C++17
g++ -std=c++17 -O2 profiler.cpp -o profiler

# Run
./profiler
```

##  Limitations

- **Single-threaded only** - Not thread-safe (can be extended)
- **Function-level only** - Profiles entire functions, not specific lines
- **Memory overhead** - Stores all timing data in memory
- **No file output** - Console output only (easily extensible)

##  When to Use This

✅ **Good for:**

- Quick performance checks during development
- Identifying obvious bottlenecks
- Educational purposes and interviews

❌ **Not suitable for:**
- Production environments (use proper profiling tools)
- Multi-threaded applications without modifications
- Line-by-line profiling (use debugger profilers)
- Very high-frequency functions (overhead becomes significant)

## 🚀 Future Enhancements

Potential improvements you could add:

- Thread safety with mutexes
- Export results to CSV/JSON
- Memory usage tracking
- Call stack visualization
- Percentile statistics (min, max, median)
- Conditional profiling (enable/disable at runtime)



---


