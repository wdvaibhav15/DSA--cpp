#include <iostream>
using namespace std;
int binary_search(int arr[], int start, int end, int target)
{
    if (start > end)
        return -1;
    int mid = (end + start) / 2;
    if (arr[mid] == target)
    {
        return mid;
    }
    else if (arr[mid] > target)
    {
        return binary_search(arr, start, mid - 1, target);
    }
    else
    {
        return binary_search(arr, mid + 1, end, target);
    }
}
int main()
{
    int n;
    cout << "Enter the number of elements :";
    cin >> n;
    int arr[n];
    cout << "Enter the elements in array :";
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
    int target;
    cout << "Enter the target element :";
    cin >> target;

    int result = binary_search(arr, 0, n - 1, target);

    if (result != -1)
    {
        cout << "Element found at index: " << result;
    }
    else
    {
        cout << "-1 (Element not found)";
    }
}