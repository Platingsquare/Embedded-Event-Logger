#include <iostream>
#include <string>
#include <vector>
// #include "Event.h"
using namespace std;
#include "EventQueue.h"
#include "EventLog.h"
static int g_timestamp = 0;

/*Event make_random_event() {
    Event e;
    e.timestamp = g_timestamp++;
    e.sensorId = rand() % 5;      // t.ex. 0�4
    e.type = static_cast<EventType>(rand() % 3);
    e.value = rand() % 100;
    return e;
}*/




int main()
{
    std::cout << "Hello World!\n";


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file

// main.c
    typedef void (*SortStrategy)(EventLog* log);

    void handle_sort(EventLog* log, const char* algo_name) {
        SortStrategy strategy = NULL;

        if (strcmp(algo_name, "insertion") == 0) {
            strategy = sort_insertion;
        } 
        // Add "selection" here for VG (too late for that now dumbass Alex)
        
        if (strategy) {
            strategy(log);
            printf("Log sorted using %s.\n", algo_name);
        } else {
            printf("Unknown algorithm.\n");
        }
    }

    // The "Tick" function (Producer/Consumer)
    void tick(EventQueue* q, EventLog* log, int n) {
        static int global_time = 0;
        for (int i = 0; i < n; i++) {
            // Producer
            Event new_ev = { ++global_time, rand() % 5, TEMP, rand() % 100 };
            if (queue_enqueue(q, new_ev)) {
                printf("Queued event (ID: %d)\n", new_ev.sensorId);
            }

            // Consumer
            Event processed_ev;
            if (queue_dequeue(q, &processed_ev)) {
                log_append(log, processed_ev);
                printf("Logged event (Time: %d)\n", processed_ev.timestamp);
            }
        }
    }
}