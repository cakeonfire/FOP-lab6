#include <iostream>

using namespace std;

int to_float(float* res, const char* str, int str_size);
float conv(float temp);
void save(float temp_c, float temp_k);
void show(void);

const int arr_size = 10;
float temp_1[arr_size];
float temp_2[arr_size];
int temp_ptr = 0;  // point to fist empty cell



int to_float(float* res_ptr, const char* str, int str_size) {
    float res = 0.0;
    int status = 0;
    int sign = 0;  // not set, 1 -> +, -1 -> -
    bool is_dec = false;  // flag for decimal places
    float dec_mul = 0.1;

    for (int i=0; i<str_size; i++) {
        if (str[i] == '\0') break;

        if (str[i] == '.') {
            is_dec = true;
        } else if (sign == 0 && str[i] == '+') {
            sign = 1;
        } else if (sign == 0 && str[i] == '-') {
            sign = -1;
        } else if (isdigit(str[i])) {
            if (is_dec) {
                res = res + dec_mul * (str[i] - '0');
                dec_mul *= 10;
            } else {
                res = res * 10 + (str[i] - '0');
            }
        } else {
            status = -1;
        }
    }

    if (sign != 0) res *= sign;
    *res_ptr = res;
    return status;
}


float conv(float temp) {
    return temp + 273.15;
}


void save(float temp_c, float temp_k) {
    if (temp_ptr >= arr_size) {
        cout << "No more space in temperature array. Aborting the save.\n";
        return;
    }
    temp_1[temp_ptr] = temp_c;
    temp_2[temp_ptr] = temp_k;
    temp_ptr++;
}


void show(void) {
    for (int i=0; i<temp_ptr; i++) {
        cout << i << ". " << temp_1[i] << "C -> " << temp_2[i] << "K\n";
    }
    cout << endl;
}


void print_menu(void) {
    cout << "1 - convert temperature (C->K)\n";
    cout << "2 - show history\n";
    cout << "3 - quit\n";
    cout << endl;
}


int main(void) {
    int option;
    float temp;

    while (true) {
        print_menu();
        cout << "Enter option: ";
        cin >> option;

        if (option < 1 || option > 2) {
            cout << "Exiting...";
            break;
        }

        if (option == 1) {
            cout << "Enter temperature (C): ";
            cin >> temp;
            save(temp, conv(temp));
        } else if (option == 2) {
            show();
        }
    }
    cout << endl;
    

    return 0;
}
