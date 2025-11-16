#include <bits/stdc++.h>
#include <windows.h> // untuk Sleep() dan system("cls")
#include <cstdlib>// untuk rand()
#include <ctime>// untuk time()berfungsi mengambil detik untuk random number
#include <utility>// untuk pair
#include <conio.h> // untuk _kbhit() dan _getch()
#include <mmsystem.h>// library untuk playsound
#pragma comment(lib, "winmm.lib")// untuk kompilasi sound

using namespace std; // deklarasi std agar tidak perlu menulis ulang

// Posisi power up dan weakness
vector<pair<int,int>> all_positions = {
    {6,1}, {6,2}, {6,3}, {5,4}, {4,4}, {3,4}, {2,4}, {1,4}, {0,4},
    {0,5}, {0,6}, {0,7}, {0,8}, {1,8}, {2,8}, {3,8}, {4,8}, {5,8},
    {6,9}, {6,10}, {6,11}, {6,12}, {7,12}, {8,12}, {9,12}, {10,12},
    {10,11}, {10,10}, {10,9}, {11,8}, {12,8}, {13,8}, {14,8}, {15,8},
    {16,8}, {16,7}, {16,6}, {16,5}, {16,4}, {15,4}, {14,4}, {13,4},
    {12,4}, {11,4}, {10,3}, {10,2}, {10,1}, {10,0}, {9,0}, {8,0},
    {7,0}, {6,0}
};

// Jalur pion user
    vector<pair<int, int>> path_A = {
        {6,1}, {6,2}, {6,3}, {5,4}, {4,4}, {3,4}, {2,4}, {1,4}, {0,4},
        {0,5}, {0,6}, {0,7}, {0,8}, {1,8}, {2,8}, {3,8}, {4,8}, {5,8},
        {6,9}, {6,10}, {6,11}, {6,12}, {7,12}, {8,12}, {9,12}, {10,12},
        {10,11}, {10,10}, {10,9}, {11,8}, {12,8}, {13,8}, {14,8}, {15,8},
        {16,8}, {16,7}, {16,6}, {16,5}, {16,4}, {15,4}, {14,4}, {13,4},
        {12,4}, {11,4}, {10,3}, {10,2}, {10,1}, {9,0}, {8,0}, {8,1}, {8,2},
        {8,3}, {8,4}
    };

    vector<pair<int, int>> path_B = {
        {1,8}, {2,8}, {3,8}, {4,8}, {5,8},
        {6,9}, {6,10}, {6,11}, {6,12},
        {7,12}, {8,12}, {9,12}, {10,12},
        {10,11}, {10,10}, {10,9}, {11,8},
        {12,8}, {13,8}, {14,8}, {15,8}, {16,8},
        {16,7}, {16,6}, {16,5}, {16,4},
        {15,4}, {14,4}, {13,4}, {12,4}, {11,4},
        {10,3}, {10,2}, {10,1}, {10,0},
        {9,0}, {8,0}, {7,0}, {6,0},
        {6,1}, {6,2}, {6,3}, {5,4},
        {4,4}, {3,4}, {2,4}, {1,4}, {0,4},
        {0,5}, {0,6}, {1,6}, {2,6},
        {3,6}, {4,6}, {5,6}
    };

    vector<pair<int, int>> path_C = {
        {15,4}, {14,4}, {13,4}, {12,4}, {11,4}, {10,3}, {10,2}, {10,1}, {10,0},
        {9,0}, {8,0}, {7,0}, {6,0}, {6,1}, {6,2}, {6,3}, {5,4}, {4,4}, {3,4},
        {2,4}, {1,4}, {0,4}, {0,5}, {0,6}, {0,7}, {0,8}, {1,8}, {2,8}, {3,8},
        {4,8}, {5,8}, {6,9}, {6,10}, {6,11}, {6,12}, {7,12}, {8,12}, {9,12},
        {10,12}, {10,11}, {10,10}, {10,9}, {11,8}, {12,8}, {13,8}, {14,8},
        {15,8}, {16,8}, {16,7}, {16,6}, {15,6}, {14,6}, {13,6}, {12,6},
        {11,6}, {9,6}
    };

    vector<pair<int, int>> path_D = {
        {10,11}, {10,10}, {10,9}, {11,8}, {12,8}, {13,8}, {14,8}, {15,8}, {16,8},
        {16,7}, {16,6}, {16,5}, {16,4}, {15,4}, {14,4}, {13,4}, {12,4}, {11,4},
        {10,3}, {10,2}, {10,1}, {10,0}, {9,0}, {8,0}, {7,0}, {6,0}, {6,1}, {6,2},
        {6,3}, {5,4}, {4,4}, {3,4}, {2,4}, {1,4}, {0,4}, {0,5}, {0,6}, {0,7},
        {0,8}, {0,8}, {1,8}, {2,8}, {3,8}, {4,8}, {5,8}, {6,9}, {6,10}, {6,11},
        {6,12}, {7,12}, {8,12}, {8,11}, {8,10}, {8,9}
    };


// power up dan weakness
enum class PowerType { KALI, TELEPORT, SKIP, NONE };
enum class WeaknessType { TOPAN, PUNCHED, NONE };

struct PowerUp {
    PowerType type = PowerType::NONE;
    string deskripsi;
};

struct Weakness {
    WeaknessType type = WeaknessType::NONE;
    string deskripsi;
};


void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void setCursorPosition(int x, int y) {
    COORD coord = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void showCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = true;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void drawBorder() {

    cout << "     ╔════════════════════════════════════════════════════════════╗\n";
    cout << "     ║                        DICE ROLL                           ║\n";
    cout << "     ╚════════════════════════════════════════════════════════════╝\n";
}

void drawShadowDice(const string& dice, int x, int y) {
    istringstream ss(dice);
    string line;
    int currentY = y;

    while (getline(ss, line)) {
        setCursorPosition(x, currentY);
        cout << line;
        currentY++;
    }
}

void diceroll(int n) {
    hideCursor();

    const string dice_faces[6] = {
        "┌─────────┐\n"
        "│         │\n"
        "│    ●    │\n"
        "│         │\n"
        "└─────────┘\n",

        "┌─────────┐\n"
        "│  ●      │\n"
        "│         │\n"
        "│      ●  │\n"
        "└─────────┘\n",

        "┌─────────┐\n"
        "│  ●      │\n"
        "│    ●    │\n"
        "│      ●  │\n"
        "└─────────┘\n",

        "┌─────────┐\n"
        "│  ●   ●  │\n"
        "│         │\n"
        "│  ●   ●  │\n"
        "└─────────┘\n",

        "┌─────────┐\n"
        "│  ●   ●  │\n"
        "│    ●    │\n"
        "│  ●   ●  │\n"
        "└─────────┘\n",

        "┌─────────┐\n"
        "│  ●   ●  │\n"
        "│  ●   ●  │\n"
        "│  ●   ●  │\n"
        "└─────────┘\n"
    };


    srand(time(0));

    system("cls");
    drawBorder();

    // Loading animation
    setCursorPosition(20, 5);
    cout << "  🎯 Rolling the dice";
    for (int i = 0; i < 6; i++) {
        cout << ".";
        Sleep(200);
    }

    mciSendString("play sfx_dadu from 0", NULL, 0, NULL);
    mciSendString("setaudio sfx_dadu volume to 800", NULL, 0, NULL);

    // Enhanced rolling animation
    for (int i = 0; i < 25; i++) {
        int roll = rand() % 6;
        system("cls");
        drawBorder();

        // Bouncing effect
        int bounce_y = 8;
        if (i % 4 == 0) bounce_y = 7;
        else if (i % 4 == 2) bounce_y = 9;


        // Center the dice
        setCursorPosition(30, bounce_y);


        drawShadowDice(dice_faces[roll], 30, bounce_y);

        // Variasi delay - semakin lambat di akhir
        int delay = (i < 10) ? 80 : (i < 20) ? 150 + (i-10)*10 : 300 + (i-20)*50;
        Sleep(delay);
    }

    // Final result with celebration
    system("cls");
    drawBorder();


    // Celebration header
    setCursorPosition(17, 5);
    cout << "🎊 ✨ HASIL AKHIR ROLL DADU ✨ 🎊";

    // Final dice with special effects
    mciSendString("play sfx_dadu_pop_up 0", NULL, 0, NULL);
    mciSendString("setaudio sfx_dadu_pop_up volume to 800", NULL, 0, NULL);
    drawShadowDice(dice_faces[n-1], 30, 8);

    // Result message with styling
    setCursorPosition(17, 15);
    cout << "╭─────────────────────────────────────╮";
    setCursorPosition(17, 16);
    cout << "│  🎯 Kamu mendapatkan angka: ";
    setColor(15);
    cout << n;
    cout << "       │";
    setCursorPosition(17, 17);
    cout << "│         🎉 SELAMAT! 🎉              │";
    setCursorPosition(17, 18);
    cout << "╰─────────────────────────────────────╯";


    // Final message
    Sleep(400);
    showCursor();

    cout << "\n\n\n";
}

// Deklarasi Struct untuk pion
struct pion {
    string nama_pion; // Nama pion, berlaku untuk setiap pion
    pair<int, int> posisi; // Posisi pion di papan
    bool dalam_papan; // Status pion (false = masih di home, true = sudah keluar ke papan)
    bool sudah_finish; // Status pion sudah finish
};

// Fungsi untuk cek apakah posisi termasuk safe zone
bool isSafeZone(pair<int,int> pos, const vector<pair<int,int>> &safe_zones) {
    for (auto &sz : safe_zones) {
    if (sz == pos) return true;
    }
    return false;
}

// Fungsi untuk mengembalikan pion ke home (reset posisi dan status)
void resetPionToHome(pion &p, const vector<pair<int,int>> &home_positions) {
    // Cari posisi home yang kosong (belum ditempati pion lain)
    for (auto &home_pos : home_positions) {
    // Asumsi posisi home kosong jika tidak ada pion lain di posisi itu
    // Untuk implementasi sederhana, langsung assign posisi home pertama
    p.posisi = home_pos;
    p.dalam_papan = false;
    p.sudah_finish = false;
    break;
}
}

// fungsi untuk mengeluarkan pion dari home
void keluarkanPion(pion player[], pair<int,int> start, string namaPlayer, string papan[17][13]) {
    for (int i = 0; i < 4; i++) {
    if (!player[i].dalam_papan) {
    // kosongkan home lama
    papan[player[i].posisi.first][player[i].posisi.second] = " ";

            // update posisi pion keluar
            player[i].dalam_papan = true;
            player[i].posisi = start;
            cout << "Pion " << player[i].nama_pion
                << " milik Player " << namaPlayer << " keluar dari home!" << endl;
                mciSendString("play sfx_keluar_home from 0", NULL, 0, NULL);
                mciSendString("setaudio sfx_keluar_home volume to 800", NULL, 0, NULL);
            return;
        }
    }
    cout << "Semua pion Player " << namaPlayer << " sudah keluar!" << endl;
}



// fungsi untuk menghasilkan papan baru
void renderBoard(string papan[17][13],
                    vector<pion> &playerA,
                    vector<pion> &playerB,
                    vector<pion> &playerC,
                    vector<pion> &playerD,
                    int skorA,
                    int skorB,
                    int skorC,
                    int skorD,
                    const map<pair<int,int>, PowerType> &powerup_positions,  // TAMBAHAN
                    const map<pair<int,int>, WeaknessType> &weakness_positions // TAMBAHAN
                    )
{
    // Salin papan dasar
    string temp[17][13];
    for (int i = 0; i < 17; i++)
    for (int j = 0; j < 13; j++)
    temp[i][j] = papan[i][j];

    // Tambahkan emoji di petak powerup dan weakness
    for (auto &pu : powerup_positions) {
        int x = pu.first.first;
        int y = pu.first.second;
        switch(pu.second) {
            case PowerType::KALI:
                temp[x][y] = "*"; // simbol kali
                break;
            case PowerType::TELEPORT:
                temp[x][y] = "?"; // simbol teleport panah
                break;
            case PowerType::SKIP:
                temp[x][y] = ">"; // simbol skip
                break;
            default:
                break;
        }
    }
    for (auto &wk : weakness_positions) {
        int x = wk.first.first;
        int y = wk.first.second;
        switch(wk.second) {
            case WeaknessType::TOPAN:
                temp[x][y] = "!"; // emoji topan
                break;
            case WeaknessType::PUNCHED:
                temp[x][y] = "<"; // emoji pukulan
                break;
            default:
                break;
        }
    }

    // Lambda untuk menggambar ulang pion yang ada di home
    auto gambarpionhome = [&](vector<pion> &pl) {
        for (auto &p : pl) {
            if (!p.dalam_papan && !p.sudah_finish) { // Jika pion ada di home
                temp[p.posisi.first][p.posisi.second] = p.nama_pion;
            }
        }
    };
    // Panggil untuk setiap pemain
    gambarpionhome(playerA);
    gambarpionhome(playerB);
    gambarpionhome(playerC);
    gambarpionhome(playerD);

    // Tempel pion yang aktif
    auto tempatpion = [&](vector<pion> &pl) {
        for (auto &p : pl) {
            if (p.dalam_papan && !p.sudah_finish) {
                temp[p.posisi.first][p.posisi.second] = p.nama_pion;
            }
        }
    };

    tempatpion(playerA);
    tempatpion(playerB);
    tempatpion(playerC);
    tempatpion(playerD);

    // Cetak poin
    cout << endl;
    cout << "  ╔══════════════════════════════════════════════════════════════╗\n";
    cout << "  ║                        LUDO GAME                             ║\n";
    cout << "  ╠══════════════════════════════════════════════════════════════╣\n";

    // Progress bar untuk setiap pemain
    auto printProgress = [](string player, int score, int pionDiJalur, int pionSelesai) {
        cout << "  ║ Player " << player << ": ";
        cout << "Score:" << setw(3) << score << " │ ";
        cout << "Di Jalur:" << pionDiJalur << " │ ";
        cout << "Selesai:" << pionSelesai << " │ ";

        // Progress bar visual
        cout << "[";
        for(int i = 0; i < 10; i++) {
            if(i < (score/4)) cout << "█";
            else cout << "░";
        }
        cout << "]  ║\n";
    };

    // Hitung statistik untuk setiap pemain
    int pionDiJalurA = 0, pionSelesaiA = 0;
    for(auto &p : playerA) {
        if(p.dalam_papan && !p.sudah_finish) pionDiJalurA++;
        if(p.sudah_finish) pionSelesaiA++;
    }

    int pionDiJalurB = 0, pionSelesaiB = 0;
    for(auto &p : playerB) {
        if(p.dalam_papan && !p.sudah_finish) pionDiJalurB++;
        if(p.sudah_finish) pionSelesaiB++;
    }

    int pionDiJalurC = 0, pionSelesaiC = 0;
    for(auto &p : playerC) {
        if(p.dalam_papan && !p.sudah_finish) pionDiJalurC++;
        if(p.sudah_finish) pionSelesaiC++;
    }

    int pionDiJalurD = 0, pionSelesaiD = 0;
    for(auto &p : playerD) {
        if(p.dalam_papan && !p.sudah_finish) pionDiJalurD++;
        if(p.sudah_finish) pionSelesaiD++;
    }



    printProgress("A", skorA, pionDiJalurA, pionSelesaiA);
    printProgress("B", skorB, pionDiJalurB, pionSelesaiB);
    printProgress("C", skorC, pionDiJalurC, pionSelesaiC);
    printProgress("D", skorD, pionDiJalurD, pionSelesaiD);


    cout << "  ╚══════════════════════════════════════════════════════════════╝\n\n\n";

        // cetak papan
        for (int i = 0; i < 17; i++) {
                cout <<"\t"; // jarak dengan dinding terminal kiri
        for (int j = 0; j < 13; j++) {
            pair<int,int> pos = {i,j};
            // Tentukan warna berdasarkan posisi dan powerup/weakness
            if (powerup_positions.find(pos) != powerup_positions.end()) {
                setColor(11); // Cyan untuk powerup
            } else if (weakness_positions.find(pos) != weakness_positions.end()) {
                setColor(13); // Magenta untuk weakness
            } else if (temp[i][j] == "A1" || temp[i][j] == "A2" || temp[i][j] == "A3" || temp[i][j] == "A4") {
                setColor(12); // Merah untuk player A
            } else if (temp[i][j] == "B1" || temp[i][j] == "B2" || temp[i][j] == "B3" || temp[i][j] == "B4") {
                setColor(9);  // Biru untuk player B
            } else if (temp[i][j] == "C1" || temp[i][j] == "C2" || temp[i][j] == "C3" || temp[i][j] == "C4") {
                setColor(10);  // HIjau untuk player C
            } else if (temp[i][j] == "D1" || temp[i][j] == "D2" || temp[i][j] == "D3" || temp[i][j] == "D4") {
                setColor(6);  // Oren untuk player D
            }else if (temp[i][j] == "+") {
                setColor(14); // Kuning untuk safe zone
            } else {
                setColor(7);  // Putih default
            }

            cout << setw(4) << temp[i][j];
        }
        setColor(7); // Reset ke putih
        cout << endl;
    }
    // jarak papan dengan informasi di bawah
    cout << endl;
}

// Fungsi untuk menggerakkan pion dengan logika safe zone dan tabrakan
void gerakPion(pion &pion_bergerak,
                int langkah,
                const vector<pair<int,int>> &path,
                vector<pion> &playerA,
                vector<pion> &playerB,
                vector<pion> &playerC,
                vector<pion> &playerD,
                const vector<pair<int,int>> &safe_zones,
                const vector<pair<int,int>> &home_A,
                const vector<pair<int,int>> &home_B,
                const vector<pair<int,int>> &home_C,
                const vector<pair<int,int>> &home_D,
                const map<pair<int,int>, PowerType> &powerup_positions,  // TAMBAHAN
                const map<pair<int,int>, WeaknessType> &weakness_positions, // TAMBAHAN
                bool skip_turn[] // TAMBAHAN
                )
{
// Cari posisi pion saat ini di path
        int posisi_sekarang = -1;
        for (int i = 0; i < (int)path.size(); i++) {
        if (path[i] == pion_bergerak.posisi) {
        posisi_sekarang = i;
        break;
        }
    }

    if (posisi_sekarang == -1) {
        mciSendString("play sfx_dadu_tidak_6 0", NULL, 0, NULL);
        mciSendString("setaudio sfx_dadu_tidak_6 volume to 800", NULL, 0, NULL);
        cout << "Error: posisi pion tidak ditemukan di jalur." << endl;
        return;
    }

    mciSendString("play sfx_gerak from 0", NULL, 0, NULL);
    mciSendString("setaudio sfx_gerak volume to 800", NULL, 0, NULL);
    cout << "\nPion " << pion_bergerak.nama_pion << " bergerak ";
    for(int i = 0; i < langkah; i++) {
        cout << ".";
        cout.flush();
        Sleep(300);
    }
    cout << endl;

    int posisi_baru_index = posisi_sekarang + langkah;
    if (posisi_baru_index >= (int)path.size()) {
        // Pion sudah mencapai finish
        pion_bergerak.sudah_finish = true;
        cout << "Pion " << pion_bergerak.nama_pion << " sudah mencapai finish!!!" << endl;
        return;
    }

    pair<int,int> posisi_baru = path[posisi_baru_index];

    // Pindahkan pion ke posisi baru
    pion_bergerak.posisi = posisi_baru;

    // Cek powerup di posisi baru
    auto it_power = powerup_positions.find(posisi_baru);
    if (it_power != powerup_positions.end()) {
        PowerType ptype = it_power->second;
        switch(ptype) {
            case PowerType::KALI:
                cout << "\nPower UP KALI! Pion bergerak 2 kali lipat!\n";
                // sound power up 2x
                mciSendString("play sfx_powerup_2x from 0", NULL, 0, NULL);
                mciSendString("setaudio sfx_powerup_2x volume to 800", NULL, 0, NULL);
                Sleep(2000); // Jeda 2 detik
                // Gerakkan pion sekali lagi dengan langkah yang sama
                gerakPion(pion_bergerak, langkah, path,
                          playerA, playerB, playerC, playerD,
                          safe_zones, home_A, home_B, home_C, home_D,
                          powerup_positions, weakness_positions, skip_turn);
                break;

            case PowerType::TELEPORT:
                cout << "\nPower UP TELEPORT! Pion akan teleport ke pion musuh terdekat dan menendang pion musuh ke base.\n";
                // sound teleport
                mciSendString("play sfx_teleport from 0", NULL, 0, NULL);
                mciSendString("setaudio sfx_teleport volume to 800", NULL, 0, NULL);
                Sleep(2000); // Jeda 2 detik
                {
                    // Cari pion musuh terdekat
                    vector<pion*> musuh_terdekat;
                    int jarak_terdekat = INT_MAX;

                    // Fungsi bantu untuk cek jarak path index
                    auto getIndex = [&](const vector<pair<int,int>> &p) -> int {
                        for (int i = 0; i < (int)p.size(); i++) {
                            if (p[i] == pion_bergerak.posisi) return i;
                        }
                        return -1;
                    };

                    // Dapatkan path dan pemain pion_bergerak
                    vector<pair<int,int>> *path_pion = nullptr;
                    vector<pion> *musuh_players[3];
                    if (pion_bergerak.nama_pion[0] == 'A') {
                        path_pion = const_cast<vector<pair<int,int>>*>(&path_A);
                        musuh_players[0] = &playerB;
                        musuh_players[1] = &playerC;
                        musuh_players[2] = &playerD;
                    } else if (pion_bergerak.nama_pion[0] == 'B') {
                        path_pion = const_cast<vector<pair<int,int>>*>(&path_B);
                        musuh_players[0] = &playerA;
                        musuh_players[1] = &playerC;
                        musuh_players[2] = &playerD;
                    } else if (pion_bergerak.nama_pion[0] == 'C') {
                        path_pion = const_cast<vector<pair<int,int>>*>(&path_C);
                        musuh_players[0] = &playerA;
                        musuh_players[1] = &playerB;
                        musuh_players[2] = &playerD;
                    } else if (pion_bergerak.nama_pion[0] == 'D') {
                        path_pion = const_cast<vector<pair<int,int>>*>(&path_D);
                        musuh_players[0] = &playerA;
                        musuh_players[1] = &playerB;
                        musuh_players[2] = &playerC;
                    }

                    int idx_pion = getIndex(*path_pion);
                    if (idx_pion == -1) break; // error

                    // Cari pion musuh terdekat di jalur setelah posisi pion_bergerak
                    for (auto musuh : musuh_players) {
                        for (auto &p : *musuh) {
                            if (p.dalam_papan && !p.sudah_finish) {
                                int idx_musuh = getIndex(*path_pion);
                                for (int i = 0; i < (int)path_pion->size(); i++) {
                                    if ((*path_pion)[i] == p.posisi) {
                                        idx_musuh = i;
                                        break;
                                    }
                                }
                                if (idx_musuh >= idx_pion && idx_musuh < jarak_terdekat) {
                                    jarak_terdekat = idx_musuh;
                                                                        musuh_terdekat.clear();
                                    musuh_terdekat.push_back(&p);
                                } else if (idx_musuh == jarak_terdekat) {
                                    musuh_terdekat.push_back(&p);
                                }
                            }
                        }
                    }

                    if (!musuh_terdekat.empty()) {
                        // Teleport pion ke posisi musuh terdekat
                        pion_bergerak.posisi = musuh_terdekat[0]->posisi;
                        // sound teleport
                        mciSendString("play sfx_teleport from 0", NULL, 0, NULL);
                        mciSendString("setaudio sfx_teleport volume to 800", NULL, 0, NULL);
                        cout << "\nPion " << pion_bergerak.nama_pion << " teleport ke posisi pion musuh " << musuh_terdekat[0]->nama_pion << "!\n";
                        // Kembalikan pion musuh ke home
                        char musuh_id = musuh_terdekat[0]->nama_pion[0];
                        if (musuh_id == 'A') resetPionToHome(*musuh_terdekat[0], home_A);
                        else if (musuh_id == 'B') resetPionToHome(*musuh_terdekat[0], home_B);
                        else if (musuh_id == 'C') resetPionToHome(*musuh_terdekat[0], home_C);
                        else if (musuh_id == 'D') resetPionToHome(*musuh_terdekat[0], home_D);

                        // sound home
                        mciSendString("play sfx_dadu_tidak_6 0", NULL, 0, NULL);
                        mciSendString("setaudio sfx_dadu_tidak_6 volume to 800", NULL, 0, NULL);
                        cout << "\nPion musuh " << musuh_terdekat[0]->nama_pion << " dikembalikan ke home!\n";
                    } else {
                        cout << "\nTidak ada pion musuh terdekat untuk teleport.\n";
                    }
                }
                break;

            case PowerType::SKIP:
                cout << "\nPower UP SKIP! Giliran pemain selanjutnya akan di-skip hahaha.\n";
                mciSendString("play sfx_skip from 0", NULL, 0, NULL);
                mciSendString("setaudio sfx_skip volume to 800", NULL, 0, NULL);
                Sleep(2000); // Jeda 2 detik
                {
                    int current_player_idx = -1;
                    char player_char = pion_bergerak.nama_pion[0];
                    if (player_char == 'A') current_player_idx = 0;
                    else if (player_char == 'B') current_player_idx = 1;
                    else if (player_char == 'C') current_player_idx = 2;
                    else if (player_char == 'D') current_player_idx = 3;

                    int next_player_idx = (current_player_idx + 1) % 4;
                    skip_turn[next_player_idx] = true;
                }
                break;

            default:
                break;
        }
    }

    // Cek weakness di posisi baru
    auto it_weak = weakness_positions.find(posisi_baru);
    if (it_weak != weakness_positions.end()) {
        WeaknessType wtype = it_weak->second;
        switch(wtype) {
            case WeaknessType::TOPAN:
                cout << "\nKamu kena topan! Sayang banget pion kamu balik ke base!\n";
                // sound hurricane
                mciSendString("play sfx_event from 0", NULL, 0, NULL);
                mciSendString("setaudio sfx_event volume to 800", NULL, 0, NULL);
                {
                    char player_id = pion_bergerak.nama_pion[0];
                    if (player_id == 'A') resetPionToHome(pion_bergerak, home_A);
                    else if (player_id == 'B') resetPionToHome(pion_bergerak, home_B);
                    else if (player_id == 'C') resetPionToHome(pion_bergerak, home_C);
                    else if (player_id == 'D') resetPionToHome(pion_bergerak, home_D);
                }
                break;

            case WeaknessType::PUNCHED:
                cout << "\nKamu kena punched!!! Pionmu terdorong mundur 3 langkah!\n";
                // sound punch
                mciSendString("play sfx_punch from 0", NULL, 0, NULL);
                mciSendString("setaudio sfx_punch volume to 800", NULL, 0, NULL);
                Sleep(2000); // Jeda 2 detik
                {
                    vector<pair<int,int>> *path_pion = nullptr;
                    if (pion_bergerak.nama_pion[0] == 'A') path_pion = const_cast<vector<pair<int,int>>*>(&path_A);
                    else if (pion_bergerak.nama_pion[0] == 'B') path_pion = const_cast<vector<pair<int,int>>*>(&path_B);
                    else if (pion_bergerak.nama_pion[0] == 'C') path_pion = const_cast<vector<pair<int,int>>*>(&path_C);
                    else if (pion_bergerak.nama_pion[0] == 'D') path_pion = const_cast<vector<pair<int,int>>*>(&path_D);

                    int posisi_sekarang = -1;
                    for (int i = 0; i < (int)path_pion->size(); i++) {
                        if ((*path_pion)[i] == pion_bergerak.posisi) {
                            posisi_sekarang = i;
                            break;
                        }
                    }
                    if (posisi_sekarang == -1) break;

                    int posisi_baru_index = posisi_sekarang - 3;
                    if (posisi_baru_index < 0) posisi_baru_index = 0;

                    pion_bergerak.posisi = (*path_pion)[posisi_baru_index];
                }
                break;

            default:
                break;
        }
    }

    // --- TAMBAHAN POWERUP/WEAKNESS SELESAI ---

    // Kumpulkan semua pion yang ada di posisi baru
    vector<pion*> pion_di_posisi;
    for (auto &p : playerA) if (p.dalam_papan && !p.sudah_finish && p.posisi == posisi_baru) pion_di_posisi.push_back(&p);
    for (auto &p : playerB) if (p.dalam_papan && !p.sudah_finish && p.posisi == posisi_baru) pion_di_posisi.push_back(&p);
    for (auto &p : playerC) if (p.dalam_papan && !p.sudah_finish && p.posisi == posisi_baru) pion_di_posisi.push_back(&p);
    for (auto &p : playerD) if (p.dalam_papan && !p.sudah_finish && p.posisi == posisi_baru) pion_di_posisi.push_back(&p);

    if (pion_di_posisi.size() > 1) {
        if (isSafeZone(posisi_baru, safe_zones)) {
            cout << "Kotak ini adalah safe zone, pion bisa berdampingan." << endl;
            mciSendString("play sfx_safe_zone from 0", NULL, 0, NULL);
            mciSendString("setaudio sfx_safe_zone volume to 800", NULL, 0, NULL);
        } else {
            // Bukan safe zone: kembalikan pion sebelumnya ke home, pion baru tetap di posisi
            for (pion* pion_diam : pion_di_posisi) {
                if (pion_diam->nama_pion != pion_bergerak.nama_pion && pion_diam->nama_pion[0] != pion_bergerak.nama_pion[0]) {
                    // sound home
                    mciSendString("play sfx_dadu_tidak_6 0", NULL, 0, NULL);
                    mciSendString("setaudio sfx_dadu_tidak_6 volume to 800", NULL, 0, NULL);
                    cout << "Pion " << pion_diam->nama_pion << " dikembalikan ke home karena tertabrak!" << endl;

                    char player_id = pion_diam->nama_pion[0];
                    if (player_id == 'A') resetPionToHome(*pion_diam, home_A);
                    else if (player_id == 'B') resetPionToHome(*pion_diam, home_B);
                    else if (player_id == 'C') resetPionToHome(*pion_diam, home_C);
                    else if (player_id == 'D') resetPionToHome(*pion_diam, home_D);
                }
            }
        }
    }
}

// fungsi UI
void showWelcomeScreen() {
    // Warna: 12=Merah(A), 10=Hijau(C), 9=Biru(B), 14=Kuning(D), 15=Putih Terang, 7=Putih Biasa
    Sleep(1000);
    // 1. Gambar Kotak Luar
    setColor(15); // Putih Terang
    cout << "\n╔══════════════════════════════════════════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║                                                                                                      ║"  << endl;
    cout << "║                                                                                                      ║"  << endl;

    // 2. Tampilkan Judul LUDO dengan Animasi & Warna
vector<string> judul= {
    " ██╗      ██╗   ██╗ ██████╗   ██████╗       ██████╗ ██╗   ██╗██████╗ ███████╗██████╗ ",
    " ██║      ██║   ██║ ██╔══██╗ ██╔═══██╗     ██╔════╝ ██║   ██║██╔══██╗██╔════╝██╔══██╗",
    " ██║      ██║   ██║ ██║  ██║ ██║   ██║     ╚█████╗  ██║   ██║██████╔╝█████╗  ██████╔╝",
    " ██║      ██║   ██║ ██║  ██║ ██║   ██║      ╚═══██╗ ██║   ██║██╔═══╝ ██╔══╝  ██╔══██╗",
    " ███████╗ ╚██████╔╝ ██████╔╝ ╚██████╔╝     ██████╔╝ ╚██████╔╝██║     ███████╗██║  ██║",
    " ╚══════╝  ╚═════╝  ╚═════╝   ╚═════╝      ╚═════╝   ╚═════╝ ╚═╝     ╚══════╝╚═╝  ╚═╝",
    "    ░░░       ░░░      ░░░       ░░░          ░░░       ░░░    ░░        ░░░   ░░  ░░",
    "",
    "",
    "                                   🎮 READY TO PLAY? 🎮                              ",
    "                               ═════════════════════════════                         "
};

    for (int i = 0; i < judul.size(); ++i) {

        cout << "║      "; // Dinding kiri kotak

        for (char c : judul[i]) {
            cout << c;
        }
        setColor(15); // Kembalikan ke warna putih terang
        if (judul[i] == ""){
            cout << "                                                                                                ║" << endl;
        }else {
        cout << "           ║" << endl; // Dinding kanan kotak
        }
        Sleep(200); // Jeda antar baris
    }

    cout << "║                                                                                                      ║"  << endl;
    cout << "╠══════════════════════════════════════════════════════════════════════════════════════════════════════╣" << endl;
    setColor(7); // Putih biasa
    cout << "║                                Dibuat dengan sepenuh ❤  oleh Tim Tokyo                               ║" << endl;
    setColor(15);
    cout << "╚══════════════════════════════════════════════════════════════════════════════════════════════════════╝\n\n" << endl;

bool showText = true;
cout << "                          ";
while (true) {
    if (_kbhit()) {
        char key = _getch();
        if (key == 13) {
            mciSendString("play sfx_enter from 0", NULL, 0, NULL);

            // Tunggu sampai tidak ada key yang ditekan
            Sleep(200); // Delay kecil
            while (_kbhit()) {
                _getch(); // Buang semua input yang tersisa
            }
            break;
        }
    }
    cout << "\r                          ";
    if (showText) {
        cout << "APAKAH KAMU SUDAH SIAP UNTUK BERMAIN??? (tekan enter)";
    } else {
        cout << "                                                             ";
    }
    showText = !showText;
    Sleep(800);
}
}


// FUNGSI TAMPILAN RULES YANG BERSIH DAN MINIMALIS
void tampilkanAturan() {



    // Menggunakan hanya warna putih (15) dan abu-abu terang (7)
    // Tanpa efek berkedip atau animasi yang mengganggu

    setColor(15); // Putih terang untuk header
    string aturan[50] = { "\n\n\n",
    "  ╔══════════════════════════════════════════════════════════════════════════════╗\n",
    "  ║                                                                              ║\n",
    "  ║                         LUDO SUPER - PANDUAN BERMAIN                         ║\n",
    "  ║                                                                              ║\n",
    "  ╠══════════════════════════════════════════════════════════════════════════════╣\n",
    "  ║                               ATURAN DASAR                                   ║\n",
    "  ╠══════════════════════════════════════════════════════════════════════════════╣\n",
    "  ║                                                                              ║\n",
    "  ║   1. Tekan ENTER hanya sekali saja ketika diminta input                      ║\n",
    "  ║   2. Pastikan semua input yang dimasukkan valid dan benar                    ║\n",
    "  ║   3. Urutan bermain ditentukan berdasarkan urutan abjad nama pemain          ║\n",
    "  ║   4. Bermainlah dengan sportif, terima hasil dengan lapang dada              ║\n",
    "  ║                                                                              ║\n",
    "  ╠══════════════════════════════════════════════════════════════════════════════╣\n",
    "  ║                            SIMBOL POWER-UP                                   ║\n",
    "  ╠══════════════════════════════════════════════════════════════════════════════╣\n",
    "  ║                                                                              ║\n",
    "  ║   *  →  DOUBLE MULTIPLIER                                                    ║\n",
    "  ║         Hasil lemparan dadu akan dikali dua                                  ║\n",
    "  ║                                                                              ║\n",
    "  ║   >  →  SKIP JUMP                                                            ║\n",
    "  ║         Loncat langsung ke posisi pion musuh terdekat                        ║\n",
    "  ║                                                                              ║\n",
    "  ║   ?  →  TELEPORT                                                             ║\n",
    "  ║         Pindah ke posisi strategis di papan permainan                        ║\n",
    "  ║                                                                              ║\n",
    "  ╠══════════════════════════════════════════════════════════════════════════════╣\n",
    "  ║                            SIMBOL BAHAYA                                     ║\n",
    "  ╠══════════════════════════════════════════════════════════════════════════════╣\n",
    "  ║                                                                              ║\n",
    "  ║   !  →  TORNADO WARNING                                                      ║\n",
    "  ║         Pion akan terkena topan dan kembali ke base                          ║\n",
    "  ║                                                                              ║\n",
    "  ║   <  →  ATTACK ZONE                                                          ║\n",
    "  ║         Zona berbahaya yang dapat menyerang pion mundur 3 langkah            ║\n",
    "  ║                                                                              ║\n",
    "  ╠══════════════════════════════════════════════════════════════════════════════╣\n",
    "  ║                                                                              ║\n",
    };



    string barisEnterTampil = "  ║                        Tekan ENTER untuk melanjutkan                         ║\n";
    string barisEnterHilang = "  ║                                                                              ║\n";
    string barisPenutup = "  ║                                                                              ║\n"
                          "  ╚══════════════════════════════════════════════════════════════════════════════╝\n";


    setColor(7);

    // Tampilkan bagian static
    for (const string& line : aturan) {
        cout << line;
        Sleep(200);
    }

    bool showEnter = true;

    while (true) {
        // Cek input
        if (_kbhit()) {
            if (_getch() == 13) {
                mciSendString("play sfx_enter from 0", NULL, 0, NULL);
                while (_kbhit()) _getch(); // Clear buffer
                break;
            }
        }

        // Tampilkan baris berkedip
        if (showEnter) {
            cout << barisEnterTampil;
        } else {
            cout << barisEnterHilang;
        }
        cout << barisPenutup;

        // Toggle status
        showEnter = !showEnter;

        Sleep(600); // Kecepatan berkedip

        // Kembali ke posisi awal baris berkedip untuk overwrite
        // Naik 3 baris (2 baris terakhir + 1 baris penutup)
        cout << "\033[3A"; // ANSI escape code untuk naik 3 baris
        cout << "\r";       // Kembali ke awal baris
    }

        system("cls");


}

// fungsi tampilan roll dadu
void tampilandadu(string playerName) {

    cout << "\n\n\n";
    cout << "    ═══════════════════════════════════════════════════════════════\n";
    cout << "                            Player " << playerName << " Turn\n";
    cout << "    ═══════════════════════════════════════════════════════════════\n\n";

    // Simple dice visual
    cout << "                              +-------+\n";
    cout << "                              |       |\n";
    cout << "                              |   ?   |\n";
    cout << "                              |       |\n";
    cout << "                              +-------+\n\n";

    // Clean prompt dengan sedikit animasi
    bool showText = true;
    cout << "              ";

    while (true) {
        if (_kbhit()) {
            if (_getch() == 13) {
                mciSendString("play sfx_enter from 0", NULL, 0, NULL);
                while (_kbhit()) _getch();
                break;
            }
        }

        cout << "\r                       ";
        if (showText) {
            cout << "Press ENTER to roll dice";
        } else {
            cout << "                        ";
        }
        showText = !showText;
        Sleep(800);
    }
}


int main(){
    bool isfinished = 0;

    // setting musik
    mciSendString("open \"enter.wav\" alias sfx_enter", NULL, 0, NULL);
    mciSendString("open \"punch.wav\" alias sfx_punch", NULL, 0, NULL);
    mciSendString("open \"skip_turn.wav\" alias sfx_skip", NULL, 0, NULL);
    mciSendString("open \"teleport.wav\" alias sfx_teleport", NULL, 0, NULL);
    mciSendString("open \"power_up_2x.wav\" alias sfx_powerup_2x", NULL, 0, NULL);
    mciSendString("open \"weakness_hurricane.wav\" alias sfx_event", NULL, 0, NULL);
    mciSendString("open \"gerak_pion.wav\" alias sfx_gerak", NULL, 0, NULL);
    mciSendString("open \"dadu.wav\" alias sfx_dadu", NULL, 0, NULL);
    mciSendString("open \"keluar_home.wav\" alias sfx_keluar_home", NULL, 0, NULL);
    mciSendString("open \"safe_zone.wav\" alias sfx_safe_zone", NULL, 0, NULL);
    mciSendString("open \"dadu_6.wav\" alias sfx_dadu_6", NULL, 0, NULL);
    mciSendString("open \"dadu_tidak_6.wav\" alias sfx_dadu_tidak_6", NULL, 0, NULL);
    mciSendString("open \"dadu_pop_up.wav\" alias sfx_dadu_pop_up", NULL, 0, NULL);
    Sleep(1000);

    // mainkan bgm
    PlaySound(TEXT("backsound.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);


    // deklarasi variabel input
    string inputplayer;

    //setting unicode
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // rolling dadu random
    random_device dice;
    mt19937 gen(dice());
    uniform_int_distribution<int> dist(1, 6); // range angka 1-6

    // papan ludo (sementara biar mirip dengan aslinya)
    string papan[17][13] = {
    {"__"	,"__" 	,"__" 	,"__" 	," " 	," " 	," " 	," " 	," " 	,"__"  	,"__" 	,"__"	,"__"   },
    {"|"	," "  	," "  	,"|" 	," " 	,"|" 	," " 	,"|" 	,"+" 	,"|"  	," "  	," "  	,"|"    },
    {"|" 	,"A1"  	,"A2"  	,"|" 	,"+" 	,"|" 	," " 	,"|" 	," " 	,"|"  	,"B1"  ,"B2"  	,"|"    },
    {"|"	,"A3"  	,"A4"  	,"|" 	," " 	,"|" 	," " 	,"|" 	," " 	,"|"  	,"B3"  ,"B4"  	,"|"    },
    {"|" 	," "  	," "  	,"|" 	," " 	,"|" 	," " 	,"|" 	," " 	,"|"  	," "  	," "  	,"|"    },
    {"__" 	,"__" 	,"__" 	,"__" 	," " 	,"|" 	," " 	,"|" 	," " 	,"__"  	,"__" 	,"__" 	,"__"  	},
    {" " 	,"+"  	," " 	," " 	,"__" 	,"__" 	,"__" 	,"__" 	,"__" 	," "  	,"+"  	," "  	," "   	},
    {" " 	,"__" 	,"__" 	,"__" 	,"|" 	," " 	," " 	," " 	,"|" 	,"__"  	,"__" 	,"__" 	," "    },
    {" " 	," "  	," "  	,""  	,"|" 	," " 	," " 	," " 	,"|" 	," "  	," "  	," "  	," "   	},
    {" " 	,"__" 	,"__" 	,"__" 	,"|" 	," " 	," " 	," " 	,"|" 	,"__"  	,"__" 	,"__" 	," "    },
    {" " 	," "  	,"+"  	," " 	,"__" 	,"__" 	,"__" 	,"__" 	,"__" 	," "  	," "  	,"+"  	," "    },
    {"__" 	,"__" 	,"__" 	,"__" 	," " 	,"|" 	," " 	,"|" 	," " 	,"__"  	,"__" 	,"__" 	,"__"   },
    {"|" 	," "  	," "  	,"|" 	," " 	,"|" 	," " 	,"|" 	," " 	,"|"  	," "  	," "  	,"|"   	},
    {"|" 	,"C1"  	,"C2"  	,"|" 	," " 	,"|" 	," " 	,"|" 	," " 	,"|"  	,"D1"  	,"D2"  	,"|"   	},
    {"|" 	,"C3"  	,"C4"  	,"|" 	," " 	,"|" 	," " 	,"|" 	,"+" 	,"|"  	,"D3"  	,"D4"  	,"|"   	},
    {"|" 	," "  	," "  	,"|" 	,"+" 	,"|" 	," " 	,"|" 	," " 	,"|"  	," "  	," "  	,"|"   	},
    {"__" 	,"__" 	,"__" 	,"__" 	," " 	," " 	," " 	," " 	," " 	,"__"  	,"__" 	,"__" 	,"__"   },
    };

    // Koordinat home unik
    vector<pair<int, int>> home_A = {{2,1}, {2,2}, {3,1}, {3,2}};
    vector<pair<int, int>> home_B = {{2,10}, {2,11}, {3,10}, {3,11}};
    vector<pair<int, int>> home_C = {{13,1}, {13,2}, {14,1}, {14,2}};
    vector<pair<int, int>> home_D = {{13,10}, {13,11}, {14,10}, {14,11}};

    // koordinat untuk start awal
    pair<int,int> startA = {6,1};
    pair<int,int> startB = {1,8};
    pair<int,int> startC = {15,4};
    pair<int,int> startD = {10,11};

    // Koordinat safezone
    vector<pair<int, int>> safe_zones = {
        {15,4}, {10,2}, {2,4}, {6,1},
        {1,8}, {6,10}, {10,11}, {14,8}
    };


    // Skor apakah finish
    int skorA = 0, skorB = 0, skorC = 0, skorD = 0;

    // Semua pion Player A
    vector<pion> playerA;
    for (int i = 0; i < 4; i++) {
        pion p;
        p.nama_pion = "A" + to_string(i+1);
        p.posisi = home_A[i];
        p.dalam_papan = false;
        p.sudah_finish = false;
        playerA.push_back(p);
    }

    // Semua pion Player B
    vector<pion> playerB;
    for (int i = 0; i < 4; i++) {
        pion p;
        p.nama_pion = "B" + to_string(i+1);
        p.posisi = home_B[i];
        p.dalam_papan = false;
        p.sudah_finish = false;
        playerB.push_back(p);
    }

    // Semua pion Player C
    vector<pion> playerC;
    for (int i = 0; i < 4; i++) {
        pion p;
        p.nama_pion = "C" + to_string(i+1);
        p.posisi = home_C[i];
        p.dalam_papan = false;
        p.sudah_finish = false;
        playerC.push_back(p);
    }

    // Semua pion Player D
    vector<pion> playerD;
    for (int i = 0; i < 4; i++) {
        pion p;
        p.nama_pion = "D" + to_string(i+1);
        p.posisi = home_D[i];
        p.dalam_papan = false;
        p.sudah_finish = false;
        playerD.push_back(p);
    }

    // TAMBAHAN POWERUP/WEAKNESS
    bool skip_turn[4] = {false, false, false, false};

        random_device rd;
        mt19937 g(rd());
        shuffle(all_positions.begin(), all_positions.end(), g);
        // Tentukan jumlah powerup dan weakness yang diinginkan
        int jumlah_powerup = 6;  // misal 3 powerup
        int jumlah_weakness = 5; // misal 2 weakness


            // TAMBAHAN POWERUP/WEAKNESS
        // PowerUp: 2 petak masing-masing
        map<pair<int,int>, PowerType> powerup_positions;
        map<pair<int,int>, WeaknessType> weakness_positions;
        // Ambil posisi untuk powerup
    for (int i = 0; i < jumlah_powerup; i++) {
        // Pilih jenis powerup secara acak dari enum PowerType (kecuali NONE)
        int jenis = g() % 3; // 0=KALI,1=TELEPORT,2=SKIP
        PowerType pt = PowerType::NONE;
        if (jenis == 0) pt = PowerType::KALI;
        else if (jenis == 1) pt = PowerType::TELEPORT;
        else if (jenis == 2) pt = PowerType::SKIP;
        powerup_positions[all_positions[i]] = pt;
    }
    // Ambil posisi untuk weakness (posisi setelah powerup)
    for (int i = jumlah_powerup; i < jumlah_powerup + jumlah_weakness; i++) {
        // Pilih jenis weakness secara acak dari enum WeaknessType (kecuali NONE)
        int jenis = g() % 2; // 0=TOPAN,1=PUNCHED
        WeaknessType wt = WeaknessType::NONE;
        if (jenis == 0) wt = WeaknessType::TOPAN;
        else if (jenis == 1) wt = WeaknessType::PUNCHED;
        weakness_positions[all_positions[i]] = wt;
    }


    // Tampilan awal permainan Ludo
    showWelcomeScreen();

    system("cls");

    // Print out Papan Ludo awal
    cout << "\nIni adalah Papan Ludo:\n\n";

    renderBoard(papan, playerA, playerB, playerC, playerD, skorA, skorB, skorC, skorD, powerup_positions, weakness_positions);

    // keterangan
    tampilkanAturan();

    cout << endl;


    system("cls");

    PlaySound(TEXT("backsound2.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
    string miku = R"(
                ⠀⢀⠤⠒⠒⠒⠒⠒⠠⢀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
        ⠀⠀⠀⠀⠀⢀⡞⡽⠂⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢯⢳⡀⠀⠀⠀⠀⠀⠀⠀
        ⠀⠀⠀⠀⢀⣔⣻⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢾⣿⠢⡀⠀⠀⠀⠀
        ⠀⠀⢀⣾⣿⣶⡆⠀⠀⢐⡄⠀⠀⠀⠀⠐⠳⡀⠀⢸⣇⣧⡐⠀⠀⠀⠀⠀⠀
        ⠀⢠⠏⠀⢹⣿⡇⠀⠀⠇⢀⢂⠀⠀⠀⡃⢀⠀⠘⣦⢸⡿⡟⠋⠁⡀⠀⠀⠀
        ⠀⡋⠀⠀⠀⢹⣷⡀⡸⠀⠻⠀⠈⠒⠤⠃⠿⠀⢀⠻⣼⡇⠀⠀⠀⠀⢂⠀⠀       SEMANGATTT YAAAA!!!
        ⢀⠀⠀⠀⠀⠈⣿⠱⣿⣅⠀⠀⠸⣉⡹⠀⠀⢀⠞⡼⠀⣿⡀⠀⠀⠀⠀⠐⠀
        ⠀⠀⠀⠀⠀⠀⣿⠀⢣⠀⠍⢶⣦⠤⢤⣖⠾⠠⣀⠇⠀⢹⡇⠀⠀⠀⠀⠀⠡
        ⡁⠀⠀⠀⢀⡴⣏⣴⡑⣀⣴⠂⢸⠤⠼⡀⠱⡤⡨⢳⣦⣸⣷⠀⠀⠀⠀⠀⢡
        ⠅⠀⠀⣴⡟⢷⣾⣿⡷⠳⠃⢠⠃⠀⠀⢣⣀⠡⡙⣿⣿⣿⠛⣦⡀⠀⠀⠀⢰
        ⠂⠀⣼⡯⠃⠢⠽⠋⡴⠧⣀⡣⡀⠀⠀⢈⢄⣭⣇⠘⠿⠕⠥⠜⠻⠦⣀⠀⡇
        ⠀⠉⠁⠀⠀⠀⡊⠉⢙⣿⡾⡶⠾⠶⣾⢕⢿⠟⠀⢠⠀⠀⠀⠀⠀⠀⠀⠀⠉
        ⠀⠀⠀⠀⠀⠀⠐⢀⠼⠃⠀⠉⠉⠀⠂⠀⠈⠣⠄⠂⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀)";
    cout << miku << endl;
    cout << endl;
    // Deklarasi giliran pemain
    string giliran[4] = {"A", "B", "C", "D"};
    int giliran_pemain = 0;

    while (true) {
        // PERUBAHAN POWERUP/WEAKNESS
        // Cek apakah giliran pemain ini di-skip
        if (skip_turn[giliran_pemain]) {
        cout << "\nGiliran Player " << giliran[giliran_pemain] << " di-skip karena efek powerup skip!\n";
        skip_turn[giliran_pemain] = false; // reset skip
        giliran_pemain = (giliran_pemain + 1) % 4;
        continue;
}

        // UI tampilan dadu
        tampilandadu(giliran[giliran_pemain]);

        // memanggil angka random untuk random dadu
        int dicenow = dist(gen);
        diceroll(dicenow);

        Sleep(500);



    // Fungsi bantu untuk cek dan update finish pion jika dadu pas dengan jarak ke finish
    auto cekFinishLangsung = [&](vector<pion> &playerPions, vector<pair<int,int>> &path, int &skor, const string &playerName) -> bool {
    bool adaFinish = false;
    for (auto &p : playerPions) {
        if (p.dalam_papan && !p.sudah_finish) {
            // Cari posisi pion di path
            int posisi_sekarang = -1;
            for (int i = 0; i < (int)path.size(); i++) {
                if (path[i] == p.posisi) {
                    posisi_sekarang = i;
                    break;
                }
            }
            if (posisi_sekarang == -1) continue;

        int jarak_ke_finish = (int)path.size() - posisi_sekarang - 1;
        if (jarak_ke_finish <= dicenow) {
            p.sudah_finish = true;
            skor += 10; // misal 10 poin per pion finish
            cout << "Pion " << p.nama_pion << " milik Player " << playerName << " finish!!!\n";
            adaFinish = true;
            }

        }
    }
    return adaFinish;
};


    bool finishLangsung = false;
        if (giliran[giliran_pemain] == "A") {
            finishLangsung = cekFinishLangsung(playerA, path_A, skorA, "A");
        } else if (giliran[giliran_pemain] == "B") {
            finishLangsung = cekFinishLangsung(playerB, path_B, skorB, "B");
        } else if (giliran[giliran_pemain] == "C") {
            finishLangsung = cekFinishLangsung(playerC, path_C, skorC, "C");
        } else if (giliran[giliran_pemain] == "D") {
            finishLangsung = cekFinishLangsung(playerD, path_D, skorD, "D");
    }

    if (finishLangsung) {
    // Render papan setelah update finish
    system("cls");
    renderBoard(papan, playerA, playerB, playerC, playerD, skorA, skorB, skorC, skorD, powerup_positions, weakness_positions);

    // Cek apakah pemain sudah menang (skor 40)
    int skorPemain = 0;
    if (giliran[giliran_pemain] == "A") skorPemain = skorA;
    else if (giliran[giliran_pemain] == "B") skorPemain = skorB;
    else if (giliran[giliran_pemain] == "C") skorPemain = skorC;
    else if (giliran[giliran_pemain] == "D") skorPemain = skorD;

    if (skorPemain >= 40) {
        system("cls");
        cout << "\nSelamat! Player " << giliran[giliran_pemain] << " memenangkan permainan Ludo\n";
        break; // keluar dari loop permainan
    }

    cout << "Karena pion finish, Player " << giliran[giliran_pemain] << " dapat giliran lagi!\n";
    continue; // pemain dapat giliran lagi tanpa ganti giliran
}


    // jika mendapatkan dadu 6
    if (dicenow == 6) {
    mciSendString("play sfx_dadu_6 from 0", NULL, 0, NULL); // memutar suara apabila dadu mendapatkan no 6
    // Tentukan pion dan jalur sesuai player
    vector<pion> *currentPlayerPions = nullptr;
    vector<pair<int,int>> *currentPath = nullptr;
    vector<pair<int,int>> *currentHome = nullptr;
    pair<int,int> currentStart;

        // pelu di import manual lagi
    if (giliran[giliran_pemain] == "A") {
        currentPlayerPions = &playerA;
        currentPath = &path_A;
        currentHome = &home_A;
        currentStart = startA;
    } else if (giliran[giliran_pemain] == "B") {
        currentPlayerPions = &playerB;
        currentPath = &path_B;
        currentHome = &home_B;
        currentStart = startB;
    } else if (giliran[giliran_pemain] == "C") {
        currentPlayerPions = &playerC;
        currentPath = &path_C;
        currentHome = &home_C;
        currentStart = startC;
    } else if (giliran[giliran_pemain] == "D") {
        currentPlayerPions = &playerD;
        currentPath = &path_D;
        currentHome = &home_D;
        currentStart = startD;
    }

    // Cek apakah ada pion di papan
    bool adaPionDiPapan = false;
    for (auto &p : *currentPlayerPions) {
        if (p.dalam_papan && !p.sudah_finish) {
            adaPionDiPapan = true;
            break;
        }
    }

    // Cek apakah ada pion di home
    bool adaPionDiHome = false;
    for (auto &p : *currentPlayerPions) {
        if (!p.dalam_papan && !p.sudah_finish) {
            adaPionDiHome = true;
            break;
        }
    }

    if (!adaPionDiPapan) {
        // Tidak ada pion di papan
        if (adaPionDiHome) {
            // Ada pion di home, opsi 1 keluarin pion baru
            cout << "Player " << giliran[giliran_pemain]
                 << " Yeyyy kamu mendapatkan 6!, karena belum ada pion di papan, kamu bisa keluarin 1 pion!😍😍😍 \n\n";

            renderBoard(papan, playerA, playerB, playerC, playerD, skorA, skorB, skorC, skorD, powerup_positions, weakness_positions);

            cout << "\n\nPilih aksi yaa:\n";
            cout << "1. Keluarkan pion baru\n";
            int pilihan = 0;

            while (true){
                if (_kbhit()){
                    char input = _getch();
                    if (input == '1') {
                        mciSendString("play sfx_enter from 0", NULL, 0, NULL);
                        pilihan = 1;
                        break;
                    }
                }
                Sleep(20);
            }

            if (pilihan == 1) {
                system("cls");
                cout << "Player " << giliran[giliran_pemain]
                     << " mengeluarkan pion baru! \n\n";

                keluarkanPion(currentPlayerPions->data(), currentStart, giliran[giliran_pemain], papan);

                system("cls");

                renderBoard(papan, playerA, playerB, playerC, playerD, skorA, skorB, skorC, skorD, powerup_positions, weakness_positions);
            }

            cout << "\nkarena mendapatkan dadu 6 maka giliran Player "  << giliran[giliran_pemain] << " lagi yaa!!!" << endl;
            continue;
        } else {
            // Ga ada ada pion di papan dan tidak ada pion di home
            // sound home
            mciSendString("play sfx_dadu_tidak_6 0", NULL, 0, NULL);
            mciSendString("setaudio sfx_dadu_tidak_6 volume to 800", NULL, 0, NULL);
            cout << "Player " << giliran[giliran_pemain]
                 << " mendapatkan 6, tapi tidak ada pion di home atau di papan untuk digerakkan!\n";
            cout << "Giliranmu hangusss aowkwkkwk.\n";
            giliran_pemain = (giliran_pemain + 1) % 4;
            continue;
        }
    } else {
        // Kalo ada pion di papan
        if (adaPionDiHome) {
            // Ada pion di home dan di papan, maka opsi 1 dan 2 muncul
            mciSendString("play sfx_dadu_6 0", NULL, 0, NULL);
            mciSendString("setaudio sfx_dadu_6 volume to 800", NULL, 0, NULL);
            cout << "Player " << giliran[giliran_pemain]
                 << " Yeyyy kamu mendapatkan 6! Bisa keluar pion atau jalan pion di jalur 😍😍😍 \n\n";

            renderBoard(papan, playerA, playerB, playerC, playerD, skorA, skorB, skorC, skorD, powerup_positions, weakness_positions);

            cout << "\n\nPilih aksi yaa:\n";
            cout << "1. Keluarkan pion baru\n";
            cout << "2. Gerakkan pion yang ada di jalur\n";
            int pilihan = 0;

            while (true){
                if (_kbhit()){
                    char input = _getch();
                    if (input == '1') {
                        mciSendString("play sfx_enter from 0", NULL, 0, NULL);
                        pilihan = 1;
                        break;
                    }
                    else if (input == '2') {
                        mciSendString("play sfx_enter from 0", NULL, 0, NULL);
                        pilihan = 2;
                        break;
                    }
                }
                Sleep(20);
            }

            if (pilihan == 1) {
                system("cls");
                cout << "Player " << giliran[giliran_pemain]
                     << " mengeluarkan pion baru! \n\n";

                keluarkanPion(currentPlayerPions->data(), currentStart, giliran[giliran_pemain], papan);

                system("cls");
                renderBoard(papan, playerA, playerB, playerC, playerD, skorA, skorB, skorC, skorD, powerup_positions, weakness_positions);
            } else if (pilihan == 2) {
                // Gerakkan pion di jalur
                bool adaPionDiJalur = false;
                for (auto &p : *currentPlayerPions) {
                    if (p.dalam_papan && !p.sudah_finish) {
                        adaPionDiJalur = true;
                        break;
                    }
                }

                if (!adaPionDiJalur) {
                    cout << "\n\nYahhh Player " << giliran[giliran_pemain]
                         << " tidak punya pion di jalur untuk digerakkan!" << endl;
                    cout << "Giliran hangus kasiannn wkwkwk 😂😂😂\n";
                    giliran_pemain = (giliran_pemain + 1) % 4;
                    continue;
                }

                cout << "Player " << giliran[giliran_pemain]
                     << " menggerakkan pion di jalur sejauh " << dicenow << " langkah." << endl;

                cout << "Pilih pion yang ingin digerakkan:\n";
                for (int i = 0; i < (int)currentPlayerPions->size(); i++) {
                    pion &p = (*currentPlayerPions)[i];
                    if (p.dalam_papan && !p.sudah_finish) {
                        cout << i+1 << ". " << p.nama_pion << " di posisi (" << p.posisi.first << "," << p.posisi.second << ")\n";
                    }
                }
                int pion_pilih = -1;
                while (true){
                    if (_kbhit()){
                        char input = _getch();
                        if (input >= '1' && input <= '4') {
                            mciSendString("play sfx_enter from 0", NULL, 0, NULL);
                            pion_pilih = input - '1';
                            break;
                        }
                    }
                    Sleep(20);
                }

                if (pion_pilih < 0 || pion_pilih >= (int)currentPlayerPions->size()) {
                    cout << "Pilihan pion tidak valid, giliran hangus!😢😢😢" << endl;
                } else {
                    pion &pion_bergerak = (*currentPlayerPions)[pion_pilih];
                    if (!pion_bergerak.dalam_papan || pion_bergerak.sudah_finish) {
                        cout << "Pion tidak bisa digerakkan!😢😢😢" << endl;
                    } else {
                        gerakPion(pion_bergerak, dicenow, *currentPath,
                        playerA, playerB, playerC, playerD,
                        safe_zones, home_A, home_B, home_C, home_D,
                        powerup_positions, weakness_positions, skip_turn);

                        system("cls");
                        renderBoard(papan, playerA, playerB, playerC, playerD, skorA, skorB, skorC, skorD, powerup_positions, weakness_positions);
                    }
                }
            } else {
                cout << "Pilihan tidak valid, giliran hangus! uppps sayang bangettt😢😢v" << endl;
            }

            cout << "\nKarena dapat 6, Player " << giliran[giliran_pemain]
                 << " kamu boleh lempar lagiii😀😀😀!" << endl;

        } else {
            // Ada pion di papan tapi ga ada pion di home
            // Jadi hanya opsi gerakkan pion di jalur yang muncul langsung

            cout << "Player " << giliran[giliran_pemain]
                 << " mendapatkan 6, tapi tidak ada pion di home untuk dikeluarkan!\n";
            cout << "Kamu harus menggerakkan pion yang ada di jalur yaa\n\n";

           renderBoard(papan, playerA, playerB, playerC, playerD, skorA, skorB, skorC, skorD, powerup_positions, weakness_positions);

            // Cek apakah ada pion di jalur
            bool adaPionDiJalur = false;
            for (auto &p : *currentPlayerPions) {
                if (p.dalam_papan && !p.sudah_finish) {
                    adaPionDiJalur = true;
                    break;
                }
            }

            if (!adaPionDiJalur) {
                cout << "Sayang banget, ga ada ada pion di jalur untuk digerakkan!\n";
                cout << "Giliranmu hangus yaa! aowkwkwk\n\n";
                giliran_pemain = (giliran_pemain + 1) % 4;
                continue;
            }

            cout << "\nPlayer " << giliran[giliran_pemain]
                 << " boleh menggerakkan pion di jalur, sejauh " << dicenow << " langkah." << endl;

            cout << "Pilih pion yang ingin digerakkan:\n";
            for (int i = 0; i < (int)currentPlayerPions->size(); i++) {
                pion &p = (*currentPlayerPions)[i];
                if (p.dalam_papan && !p.sudah_finish) {
                    cout << i+1 << ". " << p.nama_pion << " di posisi (" << p.posisi.first << "," << p.posisi.second << ")\n";
                }
            }
            int pion_pilih = -1;
            while (true){
                if (_kbhit()){
                    char input = _getch();
                    if (input >= '1' && input <= '4') {
                        mciSendString("play sfx_enter from 0", NULL, 0, NULL);
                        pion_pilih = input - '1';
                        break;
                    }
                }
                Sleep(20);
            }

            if (pion_pilih < 0 || pion_pilih >= (int)currentPlayerPions->size()) {
                cout << "Pilihan pion tidak valid, giliran hangus!😢😢😢" << endl;
            } else {
                pion &pion_bergerak = (*currentPlayerPions)[pion_pilih];
                if (!pion_bergerak.dalam_papan || pion_bergerak.sudah_finish) {
                    cout << "Pion tidak bisa digerakkan!😢😢😢" << endl;
                } else {
                    gerakPion(pion_bergerak, dicenow, *currentPath,
                    playerA, playerB, playerC, playerD,
                    safe_zones, home_A, home_B, home_C, home_D,
                    powerup_positions, weakness_positions, skip_turn);

                    system("cls");
                    renderBoard(papan, playerA, playerB, playerC, playerD, skorA, skorB, skorC, skorD, powerup_positions, weakness_positions);
                }
            }

            cout << "Karena dapat 6, Player " << giliran[giliran_pemain]
                 << " kamu boleh lempar lagiii😀😀😀!" << endl;
        }
    }
}

 else {
        // Cek apakah pemain punya pion di luar home yang bisa digerakkan
        vector<pion> *currentPlayerPions = nullptr;
        vector<pair<int,int>> *currentPath = nullptr;

        if (giliran[giliran_pemain] == "A") {
            currentPlayerPions = &playerA;
            currentPath = &path_A;
        } else if (giliran[giliran_pemain] == "B") {
            currentPlayerPions = &playerB;
            currentPath = &path_B;
        } else if (giliran[giliran_pemain] == "C") {
            currentPlayerPions = &playerC;
            currentPath = &path_C;
        } else if (giliran[giliran_pemain] == "D") {
            currentPlayerPions = &playerD;
            currentPath = &path_D;
        }

        // Filter pion yang bisa digerakkan (sudah keluar dan belum finish)
        vector<int> pion_bergerak_indices;
        for (int i = 0; i < (int)currentPlayerPions->size(); i++) {
            pion &p = (*currentPlayerPions)[i];
            if (p.dalam_papan && !p.sudah_finish) {
                pion_bergerak_indices.push_back(i);
            }
        }

        if (pion_bergerak_indices.empty()) {
            cout << "\n";

            renderBoard(papan, playerA, playerB, playerC, playerD, skorA, skorB, skorC, skorD, powerup_positions, weakness_positions);

            mciSendString("play sfx_dadu_tidak_6 from 0", NULL, 0, NULL);
            cout << "\n\nYahh sayang bangettt, Player " << giliran[giliran_pemain]
                << " tidak punya pion di jalur untuk digerakkan. Giliran player selanjutnyaa yaa!!!" << endl;
            giliran_pemain = (giliran_pemain + 1) % 4;

        } else {
            cout <<"\n";

            renderBoard(papan, playerA, playerB, playerC, playerD, skorA, skorB, skorC, skorD, powerup_positions, weakness_positions);

            cout << "\n\nPlayer " << giliran[giliran_pemain]
                << " mendapatkan angka " << dicenow << " dan harus menggerakkan pion.\n";

            cout << "Pilih pion yang ingin digerakkan:\n";
            for (int idx : pion_bergerak_indices) {
                pion &p = (*currentPlayerPions)[idx];
                cout << (idx+1) << ". " << p.nama_pion << " di posisi (" << p.posisi.first << "," << p.posisi.second << ")\n";
            }

            int pion_pilih = -1;
            while (true){
                    if (_kbhit()){
                        char input = _getch();
                        if (input == '1'){
                            mciSendString("play sfx_enter from 0", NULL, 0, NULL);
                            pion_pilih = 0;
                            break;
                        }
                        else if (input == '2'){
                            mciSendString("play sfx_enter from 0", NULL, 0, NULL);
                            pion_pilih = 1;
                            break;
                        }
                        else if (input == '3'){
                            mciSendString("play sfx_enter from 0", NULL, 0, NULL);
                            pion_pilih = 2;
                            break;
                        }
                         else if (input == '4'){
                            mciSendString("play sfx_enter from 0", NULL, 0, NULL);
                            pion_pilih = 3;
                            break;
                        }
                    }
                }

            if (pion_pilih < 0 || pion_pilih >= (int)currentPlayerPions->size()) {
                mciSendString("play sfx_dadu_tidak_6 from 0", NULL, 0, NULL);
                cout << "\nPilihan pion tidak valid, giliran hangus! makanyaa kalau milih jangan asal yaaa 😊😊😊" << endl;
                giliran_pemain = (giliran_pemain + 1) % 4;
            } else {
                pion &pion_bergerak = (*currentPlayerPions)[pion_pilih];
                if (!pion_bergerak.dalam_papan || pion_bergerak.sudah_finish) {
                    mciSendString("play sfx_dadu_tidak_6 from 0", NULL, 0, NULL);
                    cout << "\nPion tidak bisa digerakkan! Giliran hangus! udah tau ga bisa digerakinnn 👊👊👊👊👊 " << endl;
                    giliran_pemain = (giliran_pemain + 1) % 4;
                } else {
                    gerakPion(pion_bergerak, dicenow, *currentPath,
                    playerA, playerB, playerC, playerD,
                    safe_zones, home_A, home_B, home_C, home_D,
                    powerup_positions, weakness_positions, skip_turn);

                    renderBoard(papan, playerA, playerB, playerC, playerD, skorA, skorB, skorC, skorD, powerup_positions, weakness_positions);
                    giliran_pemain = (giliran_pemain + 1) % 4;
                    }
                }
            }
        }
    }

    // close sound
    mciSendString("close sfx_enter", NULL, 0, NULL);
    mciSendString("close sfx_punch", NULL, 0, NULL);
    mciSendString("close sfx_skip", NULL, 0, NULL);
    mciSendString("close sfx_teleport", NULL, 0, NULL);
    mciSendString("close sfx_powerup_2x", NULL, 0, NULL);
    mciSendString("close sfx_event", NULL, 0, NULL);
    mciSendString("close sfx_gerak", NULL, 0, NULL);
    mciSendString("close sfx_dadu", NULL, 0, NULL);
    mciSendString("close sfx_keluar_home", NULL, 0, NULL);
    mciSendString("close sfx_safe_zone", NULL, 0, NULL);
    mciSendString("close sfx_dadu_6", NULL, 0, NULL);
    mciSendString("close sfx_dadu_tidak_6", NULL, 0, NULL);
    mciSendString("close sfx_dadu_pop_up", NULL, 0, NULL);

}
