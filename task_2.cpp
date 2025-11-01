#include <iostream>
#include <string>
#include <limits>

using namespace std;

void clear_stdin(void);
void print_arr(int* arr, int arr_size);
int to_int(int* res, const char *str, int str_size);

const int arr_size = 4;
int arr[arr_size];
int arr_ptr = arr_size;


void clear_stdin(void) {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}


void print_arr(int* arr, int size) {
    for (int i=0; i<size; i++) {
        cout << arr[i] << " ";
    }
}


int to_int(int* res_ptr, const char *str, int str_size) {
    int res = 0;
    int sign = 0;  // not set (has to be 1 or -1)
    int status = 0;  // 0 - success, 1 - failure

    for (int i=0; i<str_size; i++) {
        if (str[i] == '\0') break;

        if (isdigit(str[i])) {
            res = 10 * res + str[i] - '0';
        } else if (sign == 0 && str[i] == '+') {
            sign = 1;
        } else if (sign == 0 && str[i] == '-') {
            sign = -1;
        } else {
            status = 1;
        }
   }

    if (sign != 0) res *= sign;
    *res_ptr = res;
    return status;
}


int main(void) {
    int tmp, n;
    const int buf_size = 256;
    char buffer[buf_size];
    bool valid = false;

    // populate the array
    for (int i=0; i<arr_size; i++) {
        cout << "Enter " << i+1 << ". value: ";
        cin >> tmp;
        arr[i] = tmp;
    }
    cout << "\n";
    print_arr(arr, arr_ptr);
    cout << "\n";
    clear_stdin();

    while (!valid) {
        cout << "Enter index of element to remove: ";
        cin.getline(buffer, buf_size);
        tmp = to_int(&n, buffer, buf_size);
        if (tmp == 0 && n >= 0 && n < arr_size) {
            valid = true;
        } else {
            cout << "Invalid input, has to be an int [0," << arr_size-1 << "]\n";
        }
    }
    //clear_stdin();

    for (int i=n; i<arr_size-1; i++) {
        arr[i] = arr[i+1];
    }
    arr_ptr--;
    print_arr(arr, arr_ptr);

    return 0;
}
