#include <iostream>

using namespace std;

namespace linear_structs {

    struct ChainCell {
        int payload;
        ChainCell* next;
    };

    class LifoDeck {
    private:
        ChainCell* head;

    public:
        LifoDeck() : head(nullptr) {}

        ~LifoDeck() {
            while (head != nullptr) {
                ChainCell* victim = head;
                head = head->next;
                delete victim;
            }
        }

        void putTop(int value) {
            ChainCell* cell = new ChainCell{ value, head };
            head = cell;
            cout << "Put " << value << " on top.\n";
        }

        void takeTop() {
            if (head == nullptr) {
                cout << "Deck is empty.\n";
                return;
            }
            ChainCell* victim = head;
            int removed = victim->payload;
            head = head->next;
            delete victim;
            cout << "Took " << removed << " from top.\n";
        }

        void dumpDeck() const {
            if (head == nullptr) {
                cout << "Deck is empty.\n";
                return;
            }
            cout << "LIFO (top -> base): ";
            ChainCell* walk = head;
            while (walk != nullptr) {
                cout << walk->payload;
                if (walk->next != nullptr) {
                    cout << " -> ";
                }
                walk = walk->next;
            }
            cout << '\n';
        }
    };

    class FifoLine {
    private:
        ChainCell* entry;
        ChainCell* tail;

    public:
        FifoLine() : entry(nullptr), tail(nullptr) {}

        ~FifoLine() {
            while (entry != nullptr) {
                ChainCell* victim = entry;
                entry = entry->next;
                delete victim;
            }
        }

        void joinBack(int value) {
            ChainCell* cell = new ChainCell{ value, nullptr };
            if (tail == nullptr) {
                entry = tail = cell;
            }
            else {
                tail->next = cell;
                tail = cell;
            }
            cout << "Queued " << value << " at back.\n";
        }

        void leaveFront() {
            if (entry == nullptr) {
                cout << "Line is empty.\n";
                return;
            }
            ChainCell* victim = entry;
            int removed = victim->payload;
            entry = entry->next;
            if (entry == nullptr) {
                tail = nullptr;
            }
            delete victim;
            cout << "Dequeued " << removed << " from front.\n";
        }

        void dumpLine() const {
            if (entry == nullptr) {
                cout << "Line is empty.\n";
                return;
            }
            cout << "FIFO (front -> back): ";
            ChainCell* walk = entry;
            while (walk != nullptr) {
                cout << walk->payload;
                if (walk->next != nullptr) {
                    cout << " -> ";
                }
                walk = walk->next;
            }
            cout << '\n';
        }
    };

    void flushLine() {
        cin.clear();
        cin.ignore(100000, '\n');
    }

    void deckMenu(LifoDeck& deck) {
        int op = 0;
        while (true) {
            cout << "\n--- LifoDeck ---\n"
                << "1. Put top\n2. Take top\n3. Dump\n4. Back\n> ";
            if (!(cin >> op)) { flushLine(); continue; }
            if (op == 4) break;

            if (op == 1) {
                int val = 0;
                cout << "Value: ";
                if (cin >> val) deck.putTop(val);
                else flushLine();
            }
            else if (op == 2) {
                deck.takeTop();
            }
            else if (op == 3) {
                deck.dumpDeck();
            }
        }
    }

    void lineMenu(FifoLine& line) {
        int op = 0;
        while (true) {
            cout << "\n--- FifoLine ---\n"
                << "1. Join back\n2. Leave front\n3. Dump\n4. Back\n> ";
            if (!(cin >> op)) { flushLine(); continue; }
            if (op == 4) break;

            if (op == 1) {
                int val = 0;
                cout << "Value: ";
                if (cin >> val) line.joinBack(val);
                else flushLine();
            }
            else if (op == 2) {
                line.leaveFront();
            }
            else if (op == 3) {
                line.dumpLine();
            }
        }
    }

}

int main() {
    using namespace linear_structs;

    LifoDeck deck;
    FifoLine line;
    int choice = 0;

    while (true) {
        cout << "\n[Structures]\n"
            << "1. LIFO Deck (Stack)\n2. FIFO Line (Queue)\n0. Exit\n> ";
        if (!(cin >> choice)) { flushLine(); continue; }
        if (choice == 0) break;

        if (choice == 1) deckMenu(deck);
        else if (choice == 2) lineMenu(line);
    }

    return 0;
}
