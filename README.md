# Blackjack Terminal dengan C

Game Blackjack sederhana yang dimainkan lewat terminal dan ditulis dalam bahasa C.

## Cara main

- Bermain melawan dealer.
- Satu dek berisi 52 kartu dan diacak setiap ronde.
- Pilih Hit untuk mengambil kartu atau Stand untuk berhenti.
- Ace bernilai 1 atau 11, tergantung nilai yang paling aman untuk tanganmu.
- Dealer mengambil kartu sampai nilainya 17 atau lebih.
- Nilai di atas 21 berarti bust atau kalah. Nilai yang sama berarti seri.
- Ketik Q saat giliranmu untuk keluar.
- Tidak ada unsur taruhan atau uang sungguhan.

## Cara compile dan menjalankan di Windows

Buka folder ini di VS Code. Pilih Terminal > New Terminal, lalu jalankan:

~~~powershell
gcc -std=c11 -Wall -Wextra -pedantic blackjack.c -o blackjack.exe
.\blackjack.exe
~~~

Program ini memakai GCC dan pustaka standar C. Kode gamenya ada di file blackjack.c.

## Konsep C di dalam program

- Variabel dan tipe data: program memakai angka, karakter, array, struct Card, dan enum untuk menyimpan kartu serta hasil ronde.
- Array: dek, kartu pemain, kartu dealer, dan nama kartu disimpan dalam array.
- Perulangan: for dipakai untuk membuat dan mengacak dek serta menghitung nilai tangan. while dipakai untuk giliran pemain, giliran dealer, dan validasi input.
- Fungsi: tiap fungsi menangani tugas seperti membuat dek, mengacak kartu, menghitung nilai, menampilkan kartu, atau menjalankan ronde.
- If, else if, dan else: kondisi dipakai untuk memeriksa pilihan, menyesuaikan nilai Ace, dan menentukan pemenang.
- Operasi: program menjumlahkan nilai kartu dan membandingkan nilai tangan pemain dengan dealer.

## File

- blackjack.c: seluruh kode game.
- README.md: aturan, cara menjalankan, dan penjelasan konsep C.

