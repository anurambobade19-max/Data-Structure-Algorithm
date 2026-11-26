#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Seat {
    int  number;      
    Seat *prev;       
    Seat *next;      
    Seat(int n) : number(n), prev(this), next(this) {}
};

class Theater {
    int   M, N;       
    Seat **head;      

    bool validPos(int r, int s) const {
        return r >= 1 && r <= M && s >= 1 && s <= N;
    }

    Seat* find(int r, int s) const {
        Seat *h = head[r - 1];
        if (!h) return NULL;
        Seat *cur = h;
        do {
            if (cur->number == s) return cur;
            cur = cur->next;
        } while (cur != h);
        return NULL;
    }

    void insertSorted(int r, int s) {
        Seat *node = new Seat(s);
        Seat *&h = head[r - 1];
        if (!h) { h = node; return; }             
        if (s < h->number) {                       
            Seat *last = h->prev;
            node->next = h;  node->prev = last;
            last->next = node;  h->prev = node;
            h = node;
            return;
        }
        Seat *cur = h;                           
        while (cur->next != h && cur->next->number < s)
            cur = cur->next;
        node->next = cur->next;  node->prev = cur;
        cur->next->prev = node;  cur->next = node;
    }

    void removeNode(int r, int s) {
        Seat *node = find(r, s);
        if (!node) return;
        Seat *&h = head[r - 1];
        if (node->next == node) {                  
            h = NULL;
        } else {
            node->prev->next = node->next;
            node->next->prev = node->prev;
            if (node == h) h = node->next;        
        }
        delete node;
    }

public:
    Theater(int m, int n) : M(m), N(n) {
        head = new Seat*[M];
        for (int i = 0; i < M; i++) {
            head[i] = NULL;
            for (int j = 1; j <= N; j++) insertSorted(i + 1, j);
        }
    }

    ~Theater() {
        for (int i = 0; i < M; i++) {
            Seat *h = head[i];
            if (!h) continue;
            h->prev->next = NULL;                  
            while (h) { Seat *t = h; h = h->next; delete t; }
        }
        delete[] head;
    }

    void randomBooking(int count) {
        int done = 0;
        while (done < count) {
            int r = rand() % M + 1, s = rand() % N + 1;
            if (find(r, s)) { removeNode(r, s); done++; }
        }
    }

    void displayAvailable() const {
        cout << "\n----- AVAILABLE SEATS -----\n";
        for (int i = 0; i < M; i++) {
            cout << "Row " << setw(2) << i + 1 << " : ";
            Seat *h = head[i];
            if (!h) cout << "(Housefull)";
            else {
                Seat *cur = h;
                do { cout << setw(3) << cur->number; cur = cur->next; }
                while (cur != h);
            }
            cout << "\n";
        }
    }

    void displayChart() const {
        cout << "\n----- SEATING CHART ([ ] free, [X] booked) -----\n     ";
        for (int j = 1; j <= N; j++) cout << setw(3) << j << " ";
        cout << "\n";
        for (int i = 1; i <= M; i++) {
            cout << "R" << setw(2) << i << "  ";
            for (int j = 1; j <= N; j++)
                cout << (find(i, j) ? "[ ] " : "[X] ");
            cout << "\n";
        }
    }

    void bookSeat(int r, int s) {
        if (!validPos(r, s)) { cout << "Invalid row/seat number!\n"; return; }
        if (!find(r, s))     { cout << "Seat already booked!\n";    return; }
        removeNode(r, s);
        cout << "Seat " << s << " of row " << r << " booked successfully.\n";
    }

    void cancelSeat(int r, int s) {
        if (!validPos(r, s)) { cout << "Invalid row/seat number!\n"; return; }
        if (find(r, s))      { cout << "Seat is not booked, nothing to cancel!\n"; return; }
        insertSorted(r, s);
        cout << "Booking of seat " << s << " in row " << r << " cancelled.\n";
    }
};

int main() {
    srand((unsigned)time(NULL));
    int M, N;
    cout << "Enter number of rows (M): ";    cin >> M;
    cout << "Enter seats in each row (N): "; cin >> N;

    Theater t(M, N);
    t.randomBooking((M * N) / 3);             

    int ch, r, s;
    do {
        cout << "\n===== THEATER TICKET BOOKING =====\n"
             << "1. Display available seats\n"
             << "2. Book a seat\n"
             << "3. Cancel a booking\n"
             << "4. Show seating chart\n"
             << "5. Exit\n"
             << "Enter choice: ";
        cin >> ch;
        switch (ch) {
            case 1: t.displayAvailable(); break;
            case 2: cout << "Row and seat no.: "; cin >> r >> s; t.bookSeat(r, s);   break;
            case 3: cout << "Row and seat no.: "; cin >> r >> s; t.cancelSeat(r, s); break;
            case 4: t.displayChart(); break;
            case 5: cout << "Thank you!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (ch != 5);
    return 0;
}
