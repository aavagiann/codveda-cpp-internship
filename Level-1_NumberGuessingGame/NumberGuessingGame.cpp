#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>



using namespace std;

int main() {
	const int lim = 100;
	srand(time(NULL));
	int secret = rand() % 100 + 1;//fake random number
	int guess = 0;
	cout << "Try to guess the secret number in range 1 - 100!" << endl;
	while (true) {
		cout << "Your guess?" << endl;
		while (!(std::cin >> guess)) {
			if (std::cin.eof()) return 1;

			std::cout << "Invalid input! Please enter a number." << endl;
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		if (guess < secret) {
			cout << "Your guess is too low. Keep trying!" << endl;
		}
		else if (guess > secret) {
			cout << "Your guess is too high. Keep trying!" << endl;
		}
		else {
			cout << "Congratulations! That is correct!" << endl;
			return 0;
		}
	}
	return 0;
}