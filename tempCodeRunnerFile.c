/****************************************************************
 * SYSTEME DE GESTION SCOLAIRE - ENSAH PRO
 * Version Design Pro avec Tables Correctes
 ****************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <stdbool.h>

#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
    #define CLEAR "cls"
    #define SLEEP(ms) Sleep(ms)
    #define MKDIR(dir) _mkdir(dir)
#else
    #include <unistd.h>
    #include <termios.h>
    #include <sys/stat.h>
    #define CLEAR "clear"
    #define SLEEP(ms) usleep(ms * 1000)
    #define MKDIR(dir) mkdir(dir, 0755)
    
    int _getch() {
        struct termios oldt, newt;
        int ch;
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        ch = getchar();
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return ch;
    }
#endif

// ==================== STRUCTURES ====================
typedef struct {
    char username[50];
    char password[50];
    char email[100];
    char phone[15];
    bool isAdmin;
    int studentID;
    char registrationDate[11];
    bool isActive;
} User;

typedef struct {
    int id;
    char firstName[50];
    char lastName[50];
    char cne[20];
    char email[50];
    char phone[15];
    char filiere[50];
    char niveau[20];
    char dateInscription[11];
    char birthDate[11];
    char address[100];
    char cin[20];
    float moyenne;