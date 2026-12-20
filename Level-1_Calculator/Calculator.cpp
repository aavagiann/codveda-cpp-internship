
#include <iostream>
#include <limits>

int main() {
    long double a, b, res;
    char op;

    std::cout << "First number --> ";

    while (!(std::cin >> a)) {
        if (std::cin.eof()) return 1;

        std::cout << "Numbers only! Try again --> ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 

    std::cout << "Operation ( + , - , * , / ) --> ";

    while (true) {
        if (!(std::cin >> op)) return 1;

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (op == '+' || op == '-' || op == '*' || op == '/') {
            break;
        }

        std::cout << "Invalid operation! Try again --> ";
    }

    std::cout << "Second number --> ";

    while (!(std::cin >> b)) {
        if (std::cin.eof()) return 1;

        std::cout << "Numbers only! Try again --> ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
        
    switch (op) {
    case '+':
        res = a + b;
        break;

    case '-':
        res = a - b;
        break;

    case '*':
        res = a * b;
        break;

    case '/':
        if (b == 0) {
            std::cout << "Undefined";
            return 1;
        }

        res = a / b;
        break;
    }

    std::cout << "Result: " << res;

    return 0;
}
