#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>

using namespace std;

struct Process {
    int id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int completion_time;
    int turnaround_time;
    int waiting_time;
};

void printQueue(queue<int> q) {
    if (q.empty()) {
        cout << "[Empty]" << endl;
        return;
    }
    cout << "[";
    while (!q.empty()) {
        cout << "P" << q.front() + 1;
        q.pop();
        if (!q.empty()) cout << ", ";
    }
    cout << "]" << endl;
}

int main() {
    int quantum, n;

    cout << "Time Quantum: ";
    cin >> quantum;
    cout << "Number of Processes: ";
    cin >> n;

    vector<Process> proc(n);
    for (int i = 0; i < n; i++) {
        proc[i].id = i;
        cout << "Arrival Time, Needed Time P" << i + 1 << ": ";
        cin >> proc[i].arrival_time >> proc[i].burst_time;
        proc[i].remaining_time = proc[i].burst_time;
    }

    queue<int> ready_queue;
    int current_time = 0;
    int completed = 0;
    int next_process_idx = 0;

    cout << "\nQueue updates:" << endl;

    while (completed < n) {
        if (ready_queue.empty() && next_process_idx < n) {
            current_time = max(current_time, proc[next_process_idx].arrival_time);
        }

        while (next_process_idx < n && proc[next_process_idx].arrival_time <= current_time) {
            ready_queue.push(next_process_idx);
            next_process_idx++;
        }

        if (!ready_queue.empty()) {
            printQueue(ready_queue);

            int idx = ready_queue.front();
            ready_queue.pop();

            int time_to_execute = min(proc[idx].remaining_time, quantum);
            current_time += time_to_execute;
            proc[idx].remaining_time -= time_to_execute;

            while (next_process_idx < n && proc[next_process_idx].arrival_time <= current_time) {
                ready_queue.push(next_process_idx);
                next_process_idx++;
            }

            if (proc[idx].remaining_time > 0) {
                ready_queue.push(idx);
            }
            else {
                completed++;
                proc[idx].completion_time = current_time;
                proc[idx].turnaround_time = proc[idx].completion_time - proc[idx].arrival_time;
                proc[idx].waiting_time = proc[idx].turnaround_time - proc[idx].burst_time;
            }
        }
    }
    cout << "[Empty]" << endl;

    cout << "\nProcess\t| Completion Time | Turnaround Time | Waiting Time" << endl;
    float total_waiting_time = 0;
    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << "\t| " << proc[i].completion_time
            << "\t\t  | " << proc[i].turnaround_time
            << "\t\t    | " << proc[i].waiting_time << endl;
        total_waiting_time += proc[i].waiting_time;
    }

    cout << fixed << setprecision(3) << "\nAverage Waiting Time: " << (float)total_waiting_time / n << endl;

    return 0;
}