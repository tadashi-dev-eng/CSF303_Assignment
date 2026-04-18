#include <iostream>
#include <vector>
#include <deque>
#include <array>
#include <algorithm>
#include <numeric>

int main() {
    // a) vector: store N integers and print them in reverse order
    int N;
    std::cout << "Enter number of integers: ";
    std::cin >> N;

    std::vector<int> v(N);
    std::cout << "Enter " << N << " integers:\n";
    for (int i = 0; i < N; ++i) {
        std::cin >> v[i];
    }

    std::cout << "Reverse order: ";
    for (auto it = v.rbegin(); it != v.rend(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n\n";

    // b) deque: process push_front, push_back, pop_front operations
    std::deque<int> d;
    d.push_back(10);
    d.push_front(20);
    d.push_back(30);
    d.push_front(40);
    d.pop_front();

    std::cout << "Deque operations: ";
    for (int value : d) {
        std::cout << value << " ";
    }
    std::cout << "\n\n";

    // c) std::array: fixed-size sequence and compute sum
    constexpr int M = 5;
    std::array<int, M> arr = {1, 2, 3, 4, 5};
    int sum = std::accumulate(arr.begin(), arr.end(), 0);

    std::cout << "Array contents: ";
    for (int value : arr) {
        std::cout << value << " ";
    }
    std::cout << "\n";
    std::cout << "Sum of array elements: " << sum << "\n";

    return 0;
}
