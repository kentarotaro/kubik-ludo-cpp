# Implementasi Game Ludo (Proyek Kompetisi Kubik)

> Proyek ini adalah implementasi game Ludo klasik berbasis Command-Line Interface (CLI). Dibuat menggunakan C++ sebagai bagian dari kompetisi pemrograman "Kubik" yang diselenggarakan oleh OmahTI UGM.



---

## 🚀 Fitur Utama

* **Papan Permainan Dinamis:** Papan permainan dirender (render) secara visual di dalam terminal dan diperbarui setiap giliran.
* **Logika Game Ludo Lengkap:**
    * Sistem dadu acak.
    * Validasi gerakan pion (termasuk aturan zona aman dan 'home').
    * Mekanisme "memakan" pion lawan.
    * Kondisi kemenangan otomatis.
* **Multiplayer Lokal (Hot-seat):** Mendukung [Ganti ini: misal, 2-4 pemain] yang bermain bergantian di terminal yang sama.

---

## 💻 Teknologi yang Digunakan

* **Bahasa:** C++
* **Antarmuka:** Command-Line Interface (CLI)

---

## 🎮 Cara Menjalankan (How to Run)

Proyek ini ditulis dalam C++ standar dan memerlukan kompilasi.

### 1. Prasyarat

Pastikan Anda memiliki C++ Compiler yang terinstal (seperti `g++` atau `clang++`).

### 2. Kompilasi & Menjalankan

1.  Clone repositori ini:
    ```bash
    git clone [https://github.com/kentarotaro/kubik-ludo-cpp.git]
    ```
2.  Masuk ke direktori:
    ```bash
    cd ["C:\Users\kenta\Documents\Learn code\Projek Kubik"]
    ```
3.  Kompilasi semua file `.cpp` (contoh menggunakan g++):
    ```bash
    g++ *.cpp -o LudoGame
    ```
4.  Jalankan game:
    ```bash
    ./LudoGame
    ```

---

## 👥 Kontributor

Proyek ini dibuat sebagai bagian dari tim untuk Kompetisi Kubik.

* Aulia Kemal Syah - Divisi Coding
* Ucok Kamal - Divisi Coding
* Naufal Dzakirsyah - Divisi Flowchart
