/*
 * Mason Sandau
 * 2/20/2026
 * CS 4312
 * Lab #1
*/

// Chrono references: https://en.cppreference.com/w/cpp/chrono.html

#include <iostream>
//for timing
#include <chrono>
//threads for per core useage...
#include <thread>
//to keep track of threads
#include <vector>

using namespace std;


void thread_function(chrono::steady_clock::time_point start_time, int duration, double usage){
    //window is execution time to determine what should be done within that time to calculate
    //how long something should be done
    const auto window = chrono::milliseconds(100);
    //auto cast (I did ask a LLM for this portion of the code)
    //this allows for calculating usage based on the window, so 100% * 100% (int 1) means the tight loop
    //runs fully for 100% utilization
    //while a .5 utilization would only be running the loop for 50 ms
    const auto busy_time = chrono::duration_cast<chrono::milliseconds>(window * usage);
    //sleep time is the extra time between usage and window time
    const auto sleep_time = window - busy_time;

    while (chrono::steady_clock::now() - start_time < chrono::seconds(duration)) {
        // for each slice (100 ms window)
        // we start a new clock to determine when that window is done executing
        auto slice_start = chrono::steady_clock::now();
        //runs while the busy time is needed (so for 50% utilization it runs for 50ms based on the slice_start)
        while (chrono::steady_clock::now() - slice_start < busy_time)
        {
            // tight loop (no function)
        }
        //sleeps for the rest of the time within the window
        if (sleep_time.count() > 0) {
            std::this_thread::sleep_for(sleep_time);
        }
    }

}

//https://www.geeksforgeeks.org/cpp/command-line-arguments-in-cpp/
int main(int argc, char* argv[]){

    if (argc!=4){
        std::cout << "Usage: " << argv[0] << " <cores> <utilization 0-1> <duration_seconds>"<<std::endl;
        return 1;
    }
    //https://stackoverflow.com/questions/2797813/how-to-convert-a-command-line-argument-to-int
    //int
    int cores = std::stoi(argv[1]);
    //double
    double utilization = std::stod(argv[2]);
    //int
    int duration = std::stoi(argv[3]);

    vector<thread> threads_vector;
    threads_vector.reserve(cores);


    auto start = chrono::steady_clock::now();
    //https://en.cppreference.com/w/cpp/container/vector/emplace_back
    //starts threads and places them within the threads vector
    for (int i = 0; i < cores; ++i) {
        threads_vector.emplace_back(thread_function, start, duration, utilization);
    }
    //https://www.geeksforgeeks.org/cpp/multithreading-in-cpp/
    //joins main thread so that we end the process when all threads finish (on time)
    for (auto& t : threads_vector) {
        t.join();
    }

    return 0;
}
