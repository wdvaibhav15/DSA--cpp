#include <iostream>
#include <climits>
using namespace std;

int main() {
    int n;

    cout << "Enter the number of array elements: ";
    cin >> n;

    int arr[n];

    cout << "Enter the elements:" << endl;

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int min = INT_MAX;
    int max = INT_MIN;

    for (int i = 0; i < n; i++) {

        if (arr[i] < min) {
            min = arr[i];
        }

        if (arr[i] > max) {
            max = arr[i];
        }
    }

    cout << "Minimum element: " << min << endl;
    cout << "Maximum element: " << max << endl;

    return 0;
}