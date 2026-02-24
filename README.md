# CPU utilization program

Simple overview of use/purpose.

## Description

A program to utilize your cpu based on core count, percentage of utilization, and length of utilization.

## Getting Started

### Dependencies

* iostream
* chrono
* thread
* vector


### Installing

* git clone *repo*
* cd *repo*

### Compiling

* Compiling via gcc (without build-essential)
```
 g++ -std=c++20 -lpthread main.cpp -o cpuUtilization
```
* Compiling via gcc (with build-essential)
```
 g++ -std=c++20 main.cpp -o cpuUtilization
```


* Compiling via make
```
cmake CMakeLists.txt
```

## Usage

Usage follows this command style:
```
./CPUutilization <cores> <utilization 0-1> <duration_seconds>
```
Example of running the program on 4 cores, at 50% utilization for 5 seconds
```
./CPUutilization 4 .5 5
```

## References

* https://gist.github.com/DomPizzie/7a5ff55ffa9081f2de27c315f5018afc#file-readme-template-md
* https://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html
* https://en.cppreference.com/w/cpp/chrono.html
* https://www.geeksforgeeks.org/cpp/command-line-arguments-in-cpp/
* https://en.cppreference.com/w/cpp/container/vector/emplace_back
* https://www.geeksforgeeks.org/cpp/multithreading-in-cpp/
