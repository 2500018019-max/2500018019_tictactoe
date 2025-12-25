#include <iostream>
using namespace std;

// Perbaiki fungsi rekursif penjumlahan ini!
int jumlah(int n) {
    if (n == 1) {  
        return 1;
    }
    // ❌ KESALAHAN 1: karena penjumlahan maka n + 0
    // SEBELUM: return n * jumlah(n - 1);
    // PERBAIKAN:
    return n + jumlah(n - 1);   // ✅ DIPERBAIKI - menggunakan penjumlahan '+'
}

int main() {
    int angka;
    cout << "Masukkan angka: ";
    cin >> angka;
    
    // ❌ KESALAHAN 2: karena adanya pengurangan 1 pada pemanggilan fungsi
    // SEBELUM: 
    // cout << "Jumlah dari 1 hingga " << angka << " adalah: " << jumlah(angka - 1) << endl;
    
    // PERBAIKAN:  
    cout << "Jumlah dari 1 hingga " << angka << " adalah: " << jumlah(angka) << endl; // ✅ DIPERBAIKI - menghilangkan pengurangan 1
    
    return 0;
}



/*
Quiz 3: Penjumlahan

Test Case 1
**Input:**
```
5
```
**Expected Output:**
```
Masukkan angka: 5
Jumlah dari 1 hingga 5 adalah: 15
```

**Penjelasan:** 1 + 2 + 3 + 4 + 5 = 15

---

Test Case 2
**Input:**
```
10
```

**Expected Output:**
```
Masukkan angka: 10
Jumlah dari 1 hingga 10 adalah: 55
```

**Penjelasan:** 1 + 2 + 3 + 4 + 5 + 6 + 7 + 8 + 9 + 10 = 55

---

Test Case 3
**Input:**
```
1
```

**Expected Output:**
```
Masukkan angka: 1
Jumlah dari 1 hingga 1 adalah: 1
```

**Penjelasan:** Hanya 1 angka

---
*/