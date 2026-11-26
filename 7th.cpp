#include <ctime>
#include <deque>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

struct PrintJob {
    int jobId;
    string documentName;
    int pages;
    time_t submittedAt;
    time_t printedAt;   
};

// Helper: format a time_t as HH:MM:SS
string formatTime(time_t t) {
    if (t == 0) {
        return "--:--:--";
    }
    const tm* local = localtime(&t);   
    ostringstream out;
    out << setfill('0')
        << setw(2) << local->tm_hour << ':'
        << setw(2) << local->tm_min << ':'
        << setw(2) << local->tm_sec;
    return out.str();
}

class PrintSpooler {
private:
    deque<PrintJob> pending;     // FIFO queue of jobs waiting to print
    vector<PrintJob> processed;  // history of printed jobs, in print order
    int nextId = 1;              // next job ID to assign

public:
    // a) Add a print job to the rear of the queue
    PrintJob addPrintJob(const string& documentName, int pages) {
        if (pages <= 0) {
            throw invalid_argument("A document must have at least one page.");
        }
        PrintJob job{nextId++, documentName, pages, time(nullptr), 0};
        pending.push_back(job);
        cout << "Added: [Job " << job.jobId << "] " << job.documentName
             << " (" << job.pages << " pages)\n";
        return job;
    }

    // b) Send the front job to the printer and remove it from the queue
    bool processNextJob() {
        if (pending.empty()) {
            cout << "No jobs to process.\n";
            return false;
        }
        PrintJob job = pending.front();
        pending.pop_front();
        job.printedAt = time(nullptr);
        processed.push_back(job);
        cout << "Printing: [Job " << job.jobId << "] " << job.documentName
             << " (" << job.pages << " pages)\n";
        return true;
    }

    // c) Cancel a pending job by its ID
    bool cancelPrintJob(int jobId) {
        for (auto it = pending.begin(); it != pending.end(); ++it) {
            if (it->jobId == jobId) {
                cout << "Cancelled: [Job " << it->jobId << "] "
                     << it->documentName << " (" << it->pages << " pages)\n";
                pending.erase(it);
                return true;
            }
        }
        cout << "Job " << jobId
             << " is not pending (already printed or doesn't exist).\n";
        return false;
    }

    // d) Display all jobs waiting to be printed, front to rear
    void displayPrintQueue() const {
        cout << "\n--- Print Queue (pending) ---\n";
        if (pending.empty()) {
            cout << "  (empty)\n";
        }
        int position = 1;
        for (const PrintJob& job : pending) {
            cout << "  " << position++ << ". [Job " << job.jobId << "] "
                 << job.documentName << " (" << job.pages << " pages)\n";
        }
        cout << '\n';
    }

    // e) Display jobs that have already been printed, in print order
    void displayProcessedJobs() const {
        cout << "\n--- Processed Jobs ---\n";
        if (processed.empty()) {
            cout << "  (none)\n";
        }
        for (const PrintJob& job : processed) {
            cout << "  [Job " << job.jobId << "] " << job.documentName
                 << " (" << job.pages << " pages)  printed at "
                 << formatTime(job.printedAt) << "\n";
        }
        cout << '\n';
    }
};

int main() {
    PrintSpooler spooler;

    spooler.addPrintJob("Quarterly_Report.pdf", 12);   
    spooler.addPrintJob("Invoice_0042.docx", 2);       
    spooler.addPrintJob("Resume.pdf", 1);              
    spooler.addPrintJob("Meeting_Notes.txt", 4);       

    spooler.displayPrintQueue();

    spooler.processNextJob();                          

    spooler.cancelPrintJob(3);                         
    spooler.cancelPrintJob(1);                         

    spooler.displayPrintQueue();

    spooler.processNextJob();                          
    spooler.processNextJob();                          
    spooler.processNextJob();                         

    spooler.displayProcessedJobs();

    return 0;
}
