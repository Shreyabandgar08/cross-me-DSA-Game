#include <iostream>
#include <string>
using namespace std;

#define MAX 10

struct Person {
    string id;
    string type; // "Normal" (5% damage) or "Heavy" (50% damage)
    int damage;
};

// Array-based Queue (FIFO)
class PersonQueue {
    Person arr[MAX];
    int front, rear;
public:
    PersonQueue() { front = -1; rear = -1; }
    bool isEmpty() { return front == -1 || front > rear; }
    bool isFull() { return rear == MAX - 1; }

    void enqueue(Person p) {
        if (isFull()) { cout << "Queue is Full!\n"; return; }
        if (front == -1) front = 0;
        arr[++rear] = p;
    }

    Person dequeue() {
        if (isEmpty()) return {"", "", 0};
        Person p = arr[front++];
        if (front > rear) front = rear = -1;
        return p;
    }

    void updateWeight(string id, string newType, int newDmg) {
        if (isEmpty()) { cout << "Queue is empty.\n"; return; }
        for (int i = front; i <= rear; i++) {
            if (arr[i].id == id) {
                arr[i].type = newType;
                arr[i].damage = newDmg;
                cout << "Updated " << id << " to " << newType << " (" << newDmg << "% damage).\n";
                return;
            }
        }
        cout << "Person ID not found in queue.\n";
    }

    void display() {
        if (isEmpty()) { cout << "Queue (Waiting Bank): EMPTY\n"; return; }
        cout << "Queue (Front -> Rear): ";
        for (int i = front; i <= rear; i++)
            cout << "[" << arr[i].id << ":" << arr[i].type << "] ";
        cout << endl;
    }
};

// Array-based Stack (LIFO) for temporary heavy person holding
class TempStack {
    Person arr[MAX];
    int top;
public:
    TempStack() { top = -1; }
    bool isEmpty() { return top == -1; }
    bool isFull() { return top == MAX - 1; }

    void push(Person p) {
        if (isFull()) { cout << "Stack is Full!\n"; return; }
        arr[++top] = p;
    }

    Person pop() {
        if (isEmpty()) return {"", "", 0};
        return arr[top--];
    }

    void display() {
        if (isEmpty()) { cout << "Temp Stack (LIFO): EMPTY\n"; return; }
        cout << "Temp Stack (Top -> Bottom): ";
        for (int i = top; i >= 0; i--)
            cout << "[" << arr[i].id << ":" << arr[i].type << "] ";
        cout << endl;
    }
};

int main() {
    PersonQueue q;
    TempStack s;
    int bridgeHealth = 100, score = 0, choice;

    // Initial 5 people (Create)
    q.enqueue({"P1", "Normal", 5});
    q.enqueue({"P2", "Heavy", 50});
    q.enqueue({"P3", "Normal", 5});
    q.enqueue({"P4", "Normal", 5});
    q.enqueue({"P5", "Heavy", 50});

    while (true) {
        cout << "\n=== CROSS ME: BRIDGE CROSSING CHALLENGE ===\n";
        cout << "Bridge Health: " << bridgeHealth << "% | Score: " << score << endl;
        q.display();
        s.display();
        cout << "\n1. Cross Bridge (Dequeue Front)\n";
        cout << "2. Push Front Person to Temp Stack\n";
        cout << "3. Pop from Stack & Enqueue to Rear\n";
        cout << "4. Add New Person to Queue (Create)\n";
        cout << "5. Update Person Type in Queue (Update)\n";
        cout << "6. Exit\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            if (q.isEmpty()) { cout << "All people crossed! YOU WIN! Final Score: " << score << endl; break; }
            Person p = q.dequeue();
            bridgeHealth -= p.damage;
            if (bridgeHealth <= 0) {
                cout << p.id << " (" << p.type << ") crossed. Bridge Health = 0%! GAME OVER!\n";
                break;
            }
            score += 10;
            cout << p.id << " (" << p.type << ") crossed safely! Bridge Health now " << bridgeHealth << "%.\n";
        } else if (choice == 2) {
            if (q.isEmpty()) { cout << "Queue is empty!\n"; continue; }
            Person p = q.dequeue();
            s.push(p);
            score += 5; // Bonus for using stack
            cout << "Moved " << p.id << " (" << p.type << ") from Queue to Temp Stack.\n";
        } else if (choice == 3) {
            if (s.isEmpty()) { cout << "Stack is empty!\n"; continue; }
            Person p = s.pop();
            q.enqueue(p);
            cout << "Popped " << p.id << " from Stack and Enqueued at Rear.\n";
        } else if (choice == 4) {
            string id, type;
            cout << "Enter ID (e.g. P6) and Type (Normal/Heavy): ";
            cin >> id >> type;
            int dmg = (type == "Heavy" || type == "heavy") ? 50 : 5;
            q.enqueue({id, (dmg == 50 ? "Heavy" : "Normal"), dmg});
            cout << "Added " << id << " to Queue.\n";
        } else if (choice == 5) {
            string id, type;
            cout << "Enter ID to update and new Type (Normal/Heavy): ";
            cin >> id >> type;
            int dmg = (type == "Heavy" || type == "heavy") ? 50 : 5;
            q.updateWeight(id, (dmg == 50 ? "Heavy" : "Normal"), dmg);
        } else if (choice == 6) {
            break;
        }
    }
    return 0;
}
