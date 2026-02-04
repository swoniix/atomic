#include <iostream>
#include <thread>
#include <atomic>
using namespace std;

const int N = 20;

atomic <int> arr[N];
atomic <int> counter{ 0 };
int minVal = -20;
int maxVal = 20;
void init() {
	srand(time(0));
	for (int i = 0; i < N; i++) {
		arr[i] = minVal + rand() % (maxVal - minVal + 1);
	}
}
int even_num() {
	for (int i = 0; i < N; i++) {
		if (arr[i] % 2 == 0) {
			counter++;
		}
	}
	return counter;
}
int negat_num() {
	for (int i = 0; i < N; i++) {
		if (arr[i] < 0) {
			counter++;
		}
	}
	return counter;
}
int main() {
	init();
	cout << "Array: ";
	for (int i = 0; i < N; i++) {
		cout << arr[i] << ' ';
	}
	cout << endl;
	thread t1(even_num);
	t1.join();
	int even = counter.load();
	thread t2(negat_num);
	t2.join();
	int negat = counter.load();
	cout << "Even numbers: " << even << endl;
	cout << "Negative numbers: " << negat << endl;
}