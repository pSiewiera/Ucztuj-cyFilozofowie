Nie wybrano żadnego 

Przejdź do treści
Korzystanie z usługi Politechnika Wrocławska (poczta) z czytnikami ekranu
in:sent pawcios2002@gmail.com 

Wątki

pawcios2002@gmail.com
pawcios2002@gmail.com
in:sent pawcios2002@gmail.com
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <ncurses.h>
#include <chrono>
#include <atomic>

using namespace std;

// Global variables
vector<mutex> forks;
vector<bool> eating;
atomic<bool> stop_simulation(false);
int num_philosophers;

// Philosopher actions
void philosopher(int id) {
    int left = id;
    int right = (id + 1) % num_philosophers;

    while (!stop_simulation) {
        // Thinking
        {
            lock_guard<mutex> lock(forks[left]);
            lock_guard<mutex> lock2(forks[right]);
            eating[id] = false;
        }
        this_thread::sleep_for(chrono::seconds(1));

        // Hungry
        {
            lock_guard<mutex> lock(forks[left]);
            lock_guard<mutex> lock2(forks[right]);
            eating[id] = false;
        }
        this_thread::sleep_for(chrono::seconds(1));

        // Eating
        unique_lock<mutex> left_lock(forks[left], defer_lock);
        unique_lock<mutex> right_lock(forks[right], defer_lock);
        lock(left_lock, right_lock);
        eating[id] = true;
        this_thread::sleep_for(chrono::seconds(2));
        eating[id] = false;
    }
}

// Visualization thread
void visualize() {
    initscr();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);

    while (!stop_simulation) {
        clear();
        mvprintw(0, 0, "Dining Philosophers Simulation");

        for (int i = 0; i < num_philosophers; ++i) {
            string status = eating[i] ? "EATING" : "THINKING/HUNGRY";
            mvprintw(i + 2, 0, "Philosopher %d: %s", i, status.c_str());

            string fork_status = "FREE";
            if (!forks[i].try_lock()) fork_status = "IN USE";
            else forks[i].unlock();

            mvprintw(i + 2, 30, "Fork %d: %s", i, fork_status.c_str());
        }

        mvprintw(num_philosophers + 3, 0, "Press '0' to exit.");
        refresh();

        if (getch() == '0') {
            stop_simulation = true;
        }

        this_thread::sleep_for(chrono::milliseconds(500));
    }

    endwin();
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <number_of_philosophers>" << endl;
        return 1;
    }

    num_philosophers = stoi(argv[1]);
    if (num_philosophers < 5) {
        cerr << "Number of philosophers must be at least 5." << endl;
        return 1;
    }

    // Initialize
    forks.resize(num_philosophers);
    eating.resize(num_philosophers, false);

    vector<thread> philosophers;
    for (int i = 0; i < num_philosophers; ++i) {
        philosophers.emplace_back(philosopher, i);
    }

    thread visualizer(visualize);

    // Wait for threads to complete
    for (auto& philosopher : philosophers) {
        philosopher.join();
    }
    visualizer.join();

    return 0;
}
projektSO.cpp
Wyświetlanie projektSO.cpp.