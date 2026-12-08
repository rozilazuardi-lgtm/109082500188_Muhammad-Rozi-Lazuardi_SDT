#include "rekursif.h"

//Implementasi fungsi rekursif pangkat 2.
int pangkat_2(int x) {
    // Kondisi khusus (Base Case)
    if (x == 0) {
        return 1; // Pangkatan 0 adalah 1
    }
    // Pemanggilan fungsi itu sendiri (Recursive Case) 
    else {
        return 2 * pangkat_2(x - 1); // Panggilan rekursif
    }
}    