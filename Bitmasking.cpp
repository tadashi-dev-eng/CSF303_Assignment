#include <iostream>
#include <vector>

using namespace std;

int main() {
	int N;
	cout << "Enter N (number of elements, max 20): ";
	cin >> N;

	if (!cin || N < 0 || N > 20) {
		cout << "Invalid N. Please enter a value between 0 and 20." << endl;
		return 0;
	}

	vector<int> arr(N);
	cout << "Enter " << N << " integers:" << endl;
	for (int i = 0; i < N; i++) {
		cin >> arr[i];
		if (!cin) {
			cout << "Invalid integer input." << endl;
			return 0;
		}
	}

	int K;
	cout << "Enter K: ";
	cin >> K;

	if (!cin || K == 0) {
		cout << "Invalid K. K must be non-zero." << endl;
		return 0;
	}
    
    // Total subsets = 2^N
	long long totalMasks = 1LL << N; 
	long long divisibleCount = 0;

	cout << "\nAll subsets:" << endl;

	// Each mask represents one subset.
	// If bit i is 1, include arr[i] in current subset.
	for (long long mask = 0; mask < totalMasks; mask++) {
		long long sum = 0;
		cout << "{ ";

		for (int i = 0; i < N; i++) {
			if (mask & (1LL << i)) {
				cout << arr[i] << " ";
				sum += arr[i];
			}
		}

		cout << "}";
		cout << "  Sum = " << sum << endl;

		// Normalize modulo for negative sums as well.
		long long rem = sum % K;
		if (rem < 0) {
			rem += (K > 0 ? K : -K);
		}

		if (rem == 0) {
			divisibleCount++;
		}
	}

	cout << "\nNumber of subsets with sum divisible by " << K << " = " << divisibleCount << endl;

	return 0;
}
