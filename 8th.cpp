#include <iostream>
#include <iomanip>
#include <queue>
#include <stdexcept>
#include <string>

using namespace std;

// A single waiting call
struct Call {
    string customerID;
    double callTime;   
};

class CallCenterQueue {
private:
    queue<Call> calls;  

public:
    // a) Add a call to the rear of the queue
    void addCall(const string& customerID, double callTime) {
        if (callTime < 0) {
            throw invalid_argument("Call time cannot be negative.");
        }
        calls.push(Call{customerID, callTime});
        cout << "Call added: Customer " << customerID
             << " (call time: " << fixed << setprecision(2)
             << callTime << " min)\n";
    }

    // b) Answer and remove the call at the front of the queue.
    bool answerCall(Call& answered) {
        if (isQueueEmpty()) {
            cout << "No calls waiting.\n";
            return false;
        }
        answered = calls.front();
        calls.pop();
        cout << "Answering: Customer " << answered.customerID
             << " (call time: " << fixed << setprecision(2)
             << answered.callTime << " min)\n";
        return true;
    }

    // c) Display all waiting calls, front to rear, without removing them.
    void viewQueue() const {
        cout << "\n--- Calls in Queue ---\n";
        if (isQueueEmpty()) {
            cout << "  (empty)\n";
        }

        queue<Call> copy = calls;   
        int position = 1;
        while (!copy.empty()) {
            const Call& c = copy.front();
            cout << "  " << position++ << ". Customer " << c.customerID
                 << " (call time: " << fixed << setprecision(2)
                 << c.callTime << " min)\n";
            copy.pop();
        }
        cout << '\n';
    }

    // d) Check whether any calls are waiting
    bool isQueueEmpty() const {
        return calls.empty();
    }

    size_t size() const {
        return calls.size();
    }
};

int main() {
    CallCenterQueue center;

    center.addCall("C101", 0.0);
    center.addCall("C102", 1.5);
    center.addCall("C103", 2.0);
    center.addCall("C104", 4.25);

    center.viewQueue();

    Call answered;
    center.answerCall(answered);

    center.viewQueue();

    cout << "Queue empty? " << (center.isQueueEmpty() ? "true" : "false") << "\n";

   center.answerCall(answered);   
    center.answerCall(answered);   
    center.answerCall(answered);   
    center.answerCall(answered);  

    cout << "Queue empty? " << (center.isQueueEmpty() ? "true" : "false") << "\n";

    return 0;
}
