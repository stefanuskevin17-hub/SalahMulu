#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void gambarHangman(int nyawa) {
    switch (nyawa) {
        case 6: printf(" +---+\n |   |\n     |\n     |\n     |\n     |\n=======\n"); break;
        case 5: printf(" +---+\n |   |\n O   |\n     |\n     |\n     |\n=======\n"); break;
        case 4: printf(" +---+\n |   |\n O   |\n |   |\n     |\n     |\n=======\n"); break;
        case 3: printf(" +---+\n |   |\n O   |\n/|   |\n     |\n     |\n=======\n"); break;
        case 2: printf(" +---+\n |   |\n O   |\n/|\\  |\n     |\n     |\n=======\n"); break;
        case 1: printf(" +---+\n |   |\n O   |\n/|\\  |\n/    |\n     |\n=======\n"); break;
        case 0: printf(" +---+\n |   |\n O   |\n/|\\  |\n/ \\  |\n     |\n=======\n"); break;
    }
}

int main() {
    char player1[30], player2[30];
    int skor1 = 0, skor2 = 0;
    int giliran = 0;

    printf("=== GAME HANGMAN 2 PLAYER ===\n");
    printf("Masukkan nama Player 1: ");
    scanf("%s", player1);
    printf("Masukkan nama Player 2: ");
    scanf("%s", player2);

    char *daftarKata[] = {
        "komputer", "psikologi", "algoritma",
        "program", "jaringan", "database",
        "binus", "mahasiswa", "internet"
    };

    srand(time(NULL));
    char *kata = daftarKata[rand() % 9];

    int panjang = strlen(kata);
    char tebakan[panjang + 1];
    char huruf;
    int nyawa = 6, benar, selesai, i;

    for (i = 0; i < panjang; i++)
        tebakan[i] = '_';
    tebakan[panjang] = '\0';

    while (nyawa > 0) {
        clearScreen();
        printf("=== GAME HANGMAN ===\n\n");
        gambarHangman(nyawa);

        printf("\nKata: ");
        selesai = 1;
        for (i = 0; i < panjang; i++) {
            printf("%c ", tebakan[i]);
            if (tebakan[i] == '_') selesai = 0;
        }

        printf("\n\nSkor:");
        printf("\n%s: %d", player1, skor1);
        printf("\n%s: %d\n", player2, skor2);

        if (selesai) {
            printf("\n\n🎉 PEMENANG GAME: %s 🎉\n",
                   giliran == 0 ? player2 : player1);
            break;
        }

        printf("\nGiliran: %s", giliran == 0 ? player1 : player2);
        printf("\nMasukkan huruf: ");
        scanf(" %c", &huruf);

        huruf = tolower(huruf);
        benar = 0;

        for (i = 0; i < panjang; i++) {
            if (kata[i] == huruf && tebakan[i] == '_') {
                tebakan[i] = huruf;
                benar = 1;
            }
        }

        if (benar) {
            if (giliran == 0) skor1 += 10;
            else skor2 += 10;
        } else {
            nyawa--;
            if (giliran == 0) skor1 -= 5;
            else skor2 -= 5;
        }

        giliran = 1 - giliran;
    }

    clearScreen();
    gambarHangman(nyawa);

    printf("\n=== LEADERBOARD ===\n");
    printf("1. %s : %d\n", player1, skor1);
    printf("2. %s : %d\n", player2, skor2);

    if (skor1 > skor2)
        printf("\nJUARA!!!: %s\n", player1);
    else if (skor2 > skor1)
        printf("\nJUARA!!!: %s\n", player2);
    else
        printf("\nHASIL SERI!\n");

    printf("\nKata yang benar: %s\n", kata);
    return 0;
}