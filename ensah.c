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
    int credits;
    char status[20];
    int semester;
} Student;

typedef struct {
    int id;
    int studentID;
    char type[50];
    char description[200];
    char date[11];
    char status[20];
    char priority[15];
    char processedBy[50];
    char resolution[100];
} Request;

typedef struct {
    char date[11];
    int logins;
    int requests;
    int approvals;
} Activity;

// ==================== VARIABLES GLOBALES ====================
User currentUser;
Student currentStudent;
Student allStudents[100];
Request allRequests[100];
Request pendingRequests[50];
Activity dailyActivities[30];
int requestCount = 0;
int pendingCount = 0;
int activityCount = 0;
int studentCount = 5;
int nextStudentId = 1006;
int nextRequestId = 2006;

// ==================== FONCTIONS D'AFFICHAGE AMÉLIORÉES ====================

void clearScreen() {
    system(CLEAR);
}

void setColor(int color) {
    #ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    #else
    printf("\033[%dm", color);
    #endif
}

void resetColor() {
    #ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
    #else
    printf("\033[0m");
    #endif
}

void printLine(int length, char ch) {
    for(int i = 0; i < length; i++) printf("%c", ch);
    printf("\n");
}

void printCentered(const char* text, int width) {
    int len = strlen(text);
    int padding = (width - len) / 2;
    if(padding < 0) padding = 0;
    printf("%*s%s", padding, "", text);
}

void printLogo() {
    clearScreen();
    setColor(11);
    
    printf("\n\n");
    printf("╔══════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                                  ║\n");
    printf("║           ███████╗███╗   ██╗███████╗ █████╗ ██╗  ██╗                             ║\n");
    printf("║           ██╔════╝████╗  ██║██╔════╝██╔══██╗██║  ██║                             ║\n");
    printf("║           █████╗  ██╔██╗ ██║███████╗███████║███████║                             ║\n");
    printf("║           ██╔══╝  ██║╚██╗██║╚════██║██╔══██║██╔══██║                             ║\n");
    printf("║           ███████╗██║ ╚████║███████║██║  ██║██║  ██║                             ║\n");
    printf("║           ╚══════╝╚═╝  ╚═══╝╚══════╝╚═╝  ╚═╝╚═╝  ╚═╝                             ║\n");
    printf("║                                                                                  ║\n");
    
    printf("║                 ECOLE NATIONALE DES SCIENCES APPLIQUÉES D'AL HOCEIMA             ║\n");
    printf("║                                                                                  ║\n");
    printf("║                                                                                  ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════════════╝\n");
    
    resetColor();
}

void printHeader(const char* title) {
    clearScreen();
    printLogo();
    
    setColor(14);
    printf("\n");
    printLine(70, '═');
    printCentered(title, 70);
    printf("\n");
    printLine(70, '═');
    printf("\n");
    resetColor();
}

void printSuccess(const char* message) {
    setColor(10);
    printf("[✓] %s\n", message);
    resetColor();
}

void printError(const char* message) {
    setColor(12);
    printf("[✗] %s\n", message);
    resetColor();
}

void printWarning(const char* message) {
    setColor(14);
    printf("[!] %s\n", message);
    resetColor();
}

void printInfo(const char* message) {
    setColor(11);
    printf("[i] %s\n", message);
    resetColor();
}

void printMenuBox(const char* title, const char* options[], int count) {
    setColor(11);
    printf("\n╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║ %-66s ║\n", title);
    printf("╠══════════════════════════════════════════════════════════════════════╣\n");
    
    for(int i = 0; i < count; i++) {
        printf("║ %2d. %-62s ║\n", i + 1, options[i]);
    }
    
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    resetColor();
}

void printTableRow(const char* values[], int count, int widths[]) {
    printf("│");
    for(int i = 0; i < count; i++) {
        printf(" %-*s │", widths[i], values[i]);
    }
    printf("\n");
}

void printTableSeparator(int widths[], int count) {
    printf("├");
    for(int i = 0; i < count; i++) {
        for(int j = 0; j < widths[i] + 2; j++) printf("─");
        if(i < count - 1) printf("┼");
    }
    printf("┤\n");
}

void printDashboardCard(const char* title, const char* value, const char* icon) {
    setColor(11);
    printf("┌────────────────────────────────────────────────────────────┐\n");
    printf("│ %s %-55s │\n", icon, title);
    printf("├────────────────────────────────────────────────────────────┤\n");
    printf("│ %-60s │\n", value);
    setColor(11);
    printf("└────────────────────────────────────────────────────────────┘\n");
    resetColor();
}

void printLoading(const char* message) {
    printf("\n%s ", message);
    for(int i = 0; i < 3; i++) {
        printf(".");
        fflush(stdout);
        SLEEP(300);
    }
    printf("\n");
}

// ==================== FONCTIONS UTILITAIRES ====================

char* getCurrentDate() {
    static char date[11];
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(date, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
    return date;
}

char* getCurrentTime() {
    static char timeStr[9];
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(timeStr, "%02d:%02d:%02d", tm.tm_hour, tm.tm_min, tm.tm_sec);
    return timeStr;
}

void readString(const char* prompt, char* buffer, int size) {
    printf("%s", prompt);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

int readInteger(const char* prompt) {
    int value;
    printf("%s", prompt);
    scanf("%d", &value);
    while(getchar() != '\n');
    return value;
}

float readFloat(const char* prompt) {
    float value;
    printf("%s", prompt);
    scanf("%f", &value);
    while(getchar() != '\n');
    return value;
}

bool isValidEmail(const char* email) {
    int at = 0, dot = 0;
    for(int i = 0; email[i]; i++) {
        if(email[i] == '@') at++;
        if(i > 0 && email[i] == '.' && email[i-1] != '@') dot++;
    }
    return (at == 1 && dot >= 1);
}

bool isValidPhone(const char* phone) {
    for(int i = 0; phone[i]; i++) {
        if(!isdigit(phone[i]) && phone[i] != '+') return false;
    }
    return (strlen(phone) >= 10);
}

// ==================== INITIALISATION DES DONNÉES ====================

void initializeData() {
    // Initialiser les étudiants
    allStudents[0] = (Student){1001, "imane", "megouar", "G12345678", "imane@ensah.ma", "0612345678", 
                               "Génie Informatique", "GI2", "15/09/2023", "15/05/2006", 
                               "123 Rue de l'Université, Al Hoceima", "AB12345", 18.5,0, "Actif", 4};
    
    allStudents[1] = (Student){1002, "Fatima", "Zahra", "G87654321", "fatima@ensah.ma", "0623456789", 
                               "Cycle Préparatoire", "CP1", "20/09/2023", "20/08/2001", 
                               "456 Avenue Mohammed V, Al Hoceima", "CD67890", 14.2, 0, "Actif", 1};
    
    allStudents[2] = (Student){1003, "Ahmed", "Mohamed", "G11223344", "ahmed@ensah.ma", "0634567890", 
                               "Génie Civil", "GC3", "10/09/2023", "12/03/2000", 
                               "789 Boulevard Hassan II, Al Hoceima", "EF11223", 13.8, 0, "Actif", 6};
    
    allStudents[3] = (Student){1004, "Amina", "Hassan", "G55667788", "amina@ensah.ma", "0645678901", 
                               "Génie Informatique", "GI1", "05/09/2023", "25/11/2001", 
                               "321 Rue des Oliviers, Al Hoceima", "GH44556", 16.2, 0, "Actif", 2};
    
    allStudents[4] = (Student){1005, "Youssef", "Ali", "G99001122", "youssef@ensah.ma", "0656789012", 
                               "Génie Mécanique", "GM2", "18/09/2023", "30/07/2000", 
                               "654 Avenue des Nations, Al Hoceima", "IJ77889", 12.5, 0, "Actif", 4};
    
    studentCount = 5;
    
    // Initialiser les demandes
    allRequests[0] = (Request){2001, 1001, "Attestation de scolarité", 
                               "Pour renouvellement de carte de séjour", "05/12/2024", 
                               "Approuvée", "Normale", "admin", "Document délivré"};
    
    allRequests[1] = (Request){2002, 1002, "Relevé de notes", 
                               "Demande officielle pour bourse", "10/12/2024", 
                               "En attente", "Haute", "", ""};
    
    allRequests[2] = (Request){2003, 1003, "Certificat de scolarité", 
                               "Pour demande de stage", "15/12/2024", 
                               "En traitement", "Normale", "admin", "En cours de traitement"};
    
    allRequests[3] = (Request){2004, 1001, "Carte d'étudiant", 
                               "Perte de carte", "20/12/2024", 
                               "En attente", "Urgente", "", ""};
    
    allRequests[4] = (Request){2005, 1004, "Duplicata de diplôme", 
                               "Diplôme endommagé", "25/12/2024", 
                               "Terminée", "Basse", "admin", "Diplôme délivré"};
    
    requestCount = 5;
    
    // Initialiser les demandes en attente
    pendingCount = 0;
    for(int i = 0; i < requestCount; i++) {
        if(strcmp(allRequests[i].status, "En attente") == 0) {
            pendingRequests[pendingCount++] = allRequests[i];
        }
    }
    
    // Initialiser les activités
    activityCount = 7;
    dailyActivities[0] = (Activity){"01/12/2024", 45, 12, 8};
    dailyActivities[1] = (Activity){"02/12/2024", 52, 15, 10};
    dailyActivities[2] = (Activity){"03/12/2024", 48, 14, 9};
    dailyActivities[3] = (Activity){"04/12/2024", 55, 18, 12};
    dailyActivities[4] = (Activity){"05/12/2024", 60, 20, 15};
    dailyActivities[5] = (Activity){"06/12/2024", 58, 19, 14};
    dailyActivities[6] = (Activity){"07/12/2024", 62, 22, 16};
}

// ==================== INSCRIPTION ÉTUDIANT ====================

void studentRegistration() {
    printHeader("INSCRIPTION ÉTUDIANT");
    
    User newUser;
    Student newStudent;
    
    printf("\n");
    setColor(14);
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                     FORMULAIRE D'INSCRIPTION                         ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    resetColor();
    
    printf("\n══════════════════════ ÉTAPE 1/3 : INFORMATIONS DE CONNEXION ══════════════════════\n\n");
    
    // Nom d'utilisateur
    while(1) {
        readString("👤 Nom d'utilisateur : ", newUser.username, 50);
        if(strlen(newUser.username) >= 3) break;
        printWarning("Le nom d'utilisateur doit contenir au moins 3 caractères");
    }
    
    // Mot de passe
    while(1) {
        readString("🔒 Mot de passe : ", newUser.password, 50);
        if(strlen(newUser.password) >= 6) break;
        printWarning("Le mot de passe doit contenir au moins 6 caractères");
    }
    
    printf("\n══════════════════════ ÉTAPE 2/3 : INFORMATIONS PERSONNELLES ══════════════════════\n\n");
    
    readString("Prénom : ", newStudent.firstName, 50);
    readString("Nom : ", newStudent.lastName, 50);
    
    // Email
    while(1) {
        readString("📧 Email : ", newUser.email, 100);
        if(isValidEmail(newUser.email)) break;
        printError("Format d'email invalide");
    }
    strcpy(newStudent.email, newUser.email);
    
    // Téléphone
    while(1) {
        readString("📞 Téléphone : ", newUser.phone, 15);
        if(isValidPhone(newUser.phone)) break;
        printError("Numéro de téléphone invalide (10 chiffres minimum)");
    }
    strcpy(newStudent.phone, newUser.phone);
    
    readString("🎫 CNE : ", newStudent.cne, 20);
    readString("🆔 CIN : ", newStudent.cin, 20);
    readString("🏠 Adresse : ", newStudent.address, 100);
    
    printf("\n══════════════════════ ÉTAPE 3/3 : INFORMATIONS ACADÉMIQUES ═══════════════════════\n\n");
    
    // Filière
    printf("🎓 Sélectionnez votre filière :\n");
    printf("   1. Génie Informatique\n");
    printf("   2. Génie Civil\n");
    printf("   3. Génie Mécanique\n");
    printf("   4. Cycle Préparatoire\n");
    printf("   5. Ingénierie des Données\n");
    
    int filiereChoice;
    while(1) {
        filiereChoice = readInteger("\nVotre choix (1-5) : ");
        if(filiereChoice >= 1 && filiereChoice <= 5) break;
        printError("Choix invalide");
    }
    
    switch(filiereChoice) {
        case 1: strcpy(newStudent.filiere, "Génie Informatique"); break;
        case 2: strcpy(newStudent.filiere, "Génie Civil"); break;
        case 3: strcpy(newStudent.filiere, "Génie Mécanique"); break;
        case 4: strcpy(newStudent.filiere, "Cycle Préparatoire"); break;
        case 5: strcpy(newStudent.filiere, "Ingénierie des Données"); break;
    }
    
    // Niveau
    printf("\n📊 Sélectionnez votre niveau :\n");
    printf("   1. CP1\n");
    printf("   2. CP2\n");
    printf("   3. GI1\n");
    printf("   4. GI2\n");
    printf("   5. GI3\n");
    
    int niveauChoice;
    while(1) {
        niveauChoice = readInteger("\nVotre choix (1-5) : ");
        if(niveauChoice >= 1 && niveauChoice <= 5) break;
        printError("Choix invalide");
    }
    
    switch(niveauChoice) {
        case 1: strcpy(newStudent.niveau, "CP1"); break;
        case 2: strcpy(newStudent.niveau, "CP2"); break;
        case 3: strcpy(newStudent.niveau, "GI1"); break;
        case 4: strcpy(newStudent.niveau, "GI2"); break;
        case 5: strcpy(newStudent.niveau, "GI3"); break;
    }
    
    // Génération des données
    newStudent.id = nextStudentId++;
    newUser.studentID = newStudent.id;
    newUser.isAdmin = false;
    newUser.isActive = true;
    strcpy(newUser.registrationDate, getCurrentDate());
    strcpy(newUser.email, newStudent.email);
    strcpy(newUser.phone, newStudent.phone);
    
    strcpy(newStudent.dateInscription, getCurrentDate());
    strcpy(newStudent.birthDate, "01/01/2000");
    newStudent.moyenne = 0.0;
    newStudent.credits = 0;
    strcpy(newStudent.status, "Inscrit");
    newStudent.semester = 1;
    
    // Sauvegarder l'étudiant
    allStudents[studentCount++] = newStudent;
    
    // Animation de confirmation
    printLoading("Enregistrement des données");
    printSuccess("🎉 Inscription réussie !");
    
    // Affichage du récapitulatif
    setColor(14);
    printf("\n╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    RÉCAPITULATIF DE L'INSCRIPTION                   ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    resetColor();
    
    printf("\n");
    printf("  ┌────────────────────────────────────────────────────────────┐\n");
    printf("  │                    INFORMATIONS DE COMPTE                 │\n");
    printf("  ├────────────────────────────────────────────────────────────┤\n");
    printf("  │  👤 Identifiant   : %-40s │\n", newUser.username);
    printf("  │  🎓 ID Étudiant   : ENSAH-%-36d │\n", newStudent.id);
    printf("  │  📧 Email         : %-40s │\n", newStudent.email);
    printf("  │  📞 Téléphone     : %-40s │\n", newStudent.phone);
    printf("  └────────────────────────────────────────────────────────────┘\n");
    
    printf("\n  ┌────────────────────────────────────────────────────────────┐\n");
    printf("  │                  INFORMATIONS ACADÉMIQUES                 │\n");
    printf("  ├────────────────────────────────────────────────────────────┤\n");
    printf("  │  📚 Filière       : %-40s │\n", newStudent.filiere);
    printf("  │  📊 Niveau        : %-40s │\n", newStudent.niveau);
    printf("  │  📅 Inscription   : %-40s │\n", newStudent.dateInscription);
    printf("  │  📈 Statut        : %-40s │\n", newStudent.status);
    printf("  └────────────────────────────────────────────────────────────┘\n");
    
    // Mettre à jour l'utilisateur courant
    currentUser = newUser;
    currentStudent = newStudent;
    
    printf("\n══════════════════════════════════════════════════════════════════════════════\n");
    printf("\nAppuyez sur ENTREE pour accéder à votre espace étudiant...");
    getchar();
}

// ==================== FONCTIONS ÉTUDIANT ====================

void viewStudentProfile() {
    printHeader("MON PROFIL");
    
    printf("\n");
    setColor(11);
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                       PROFIL ÉTUDIANT                               ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    resetColor();
    
    printf("\n══════════════════════ INFORMATIONS PERSONNELLES ══════════════════════\n\n");
    
    printf("  🎓 ID Étudiant   : ENSAH-%d\n", currentStudent.id);
    printf("  👤 Nom complet   : %s %s\n", currentStudent.firstName, currentStudent.lastName);
    printf("  📋 CNE           : %s\n", currentStudent.cne);
    printf("  🆔 CIN           : %s\n", currentStudent.cin);
    printf("  📧 Email         : %s\n", currentStudent.email);
    printf("  📞 Téléphone     : %s\n", currentStudent.phone);
    printf("  🎂 Date naissance: %s\n", currentStudent.birthDate);
    printf("  🏠 Adresse       : %s\n", currentStudent.address);
    
    printf("\n══════════════════════ INFORMATIONS ACADÉMIQUES ═══════════════════════\n\n");
    
    printf("  📚 Filière       : %s\n", currentStudent.filiere);
    printf("  📊 Niveau        : %s\n", currentStudent.niveau);
    printf("  📅 Inscription   : %s\n", currentStudent.dateInscription);
    printf("  📈 Statut        : %s\n", currentStudent.status);
    printf("  📖 Semestre      : %d\n", currentStudent.semester);
    
    printf("\n══════════════════════════════════════════════════════════════════════════════\n");
    printf("\nAppuyez sur ENTREE pour continuer...");
    getchar();
}

void viewGrades() {
    printHeader("RELEVÉ DE NOTES");
    
    printLoading("Chargement des résultats");
    
    // Données de démonstration
    struct {
        char module[30];
        float note;
        int credits;
        char appreciation[20];
    } notes[] = {
        {"Algorithmique", 16.5, 6, "Très Bien"},
        {"Base de Données", 14.0, 6, "Bien"},
        {"Réseaux", 15.75, 6, "Très Bien"},
        {"Système d'Exploitation", 13.25, 6, "Assez Bien"},
        {"Développement Web", 17.0, 6, "Excellent"},
        {"Mathématiques", 12.5, 6, "Passable"},
        {"Anglais", 15.0, 3, "Bien"},
        {"Communication", 14.5, 3, "Bien"}
    };
    
    printf("\n");
    setColor(14);
    printf("╔════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                      BULLETIN DE NOTES - SESSION 2024/2025                         ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ %-35s ║ %6s ║ %8s ║ %15s ║ %10s ║\n", "Module", "Note", "Crédits", "Appréciation", "Statut");
    printf("╠════════════════════════════════════════════════════════════════════════════════════╣\n");
    
    float total = 0;
    int totalCredits = 0;
    
    for(int i = 0; i < 8; i++) {
        printf("║ %-35s ║ ", notes[i].module);
        
        // Colorer la note
        if(notes[i].note < 10) {
            setColor(12);
        } else if(notes[i].note < 12) {
            setColor(14);
        } else {
            setColor(10);
        }
        
        printf("%6.2f", notes[i].note);
        setColor(14);
        printf(" ║ %8d ║ %15s ║ ", notes[i].credits, notes[i].appreciation);
        
        // Statut
        if(notes[i].note >= 10) {
            setColor(10);
            printf("  Validé  ");
        } else {
            setColor(12);
            printf("  Échoué  ");
        }
        
        setColor(14);
        printf("║\n");
        
        total += notes[i].note * notes[i].credits;
        totalCredits += notes[i].credits;
    }
    
    printf("╚════════════════════════════════════════════════════════════════════════════════════╝\n");
    resetColor();
    
    // Calcul de la moyenne
    float moyenne = total / totalCredits;
    
    printf("\n══════════════════════ STATISTIQUES DU SEMESTRE ═══════════════════════\n\n");
    
    printf("  📊 Moyenne générale : ");
    if(moyenne < 10) {
        setColor(12);
    } else if(moyenne < 12) {
        setColor(14);
    } else if(moyenne < 14) {
        setColor(10);
    } else if(moyenne < 16) {
        setColor(10);
    } else {
        setColor(13);
    }
    printf("%.2f/20", moyenne);
    resetColor();
    
    if(moyenne >= 16) printf(" (Félicitations)");
    else if(moyenne >= 14) printf(" (Très Bien)");
    else if(moyenne >= 12) printf(" (Bien)");
    else if(moyenne >= 10) printf(" (Passable)");
    printf("\n");
    
    printf("  🎯 Crédits validés  : %d crédits\n", totalCredits);
    
    printf("\n══════════════════════════════════════════════════════════════════════════════\n");
    printf("\nAppuyez sur ENTREE pour continuer...");
    getchar();
}

void viewStudentRequests() {
    printHeader("MES DEMANDES");
    
    printLoading("Chargement de vos demandes");
    
    int count = 0;
    
    printf("\n");
    setColor(11);
    printf("╔════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                           HISTORIQUE DE VOS DEMANDES                              ║\n");
    printf("╠══════════════════╦══════════════════════════╦════════════╦════════════════════════╣\n");
    printf("║       ID         ║           Type           ║    Date    ║        Statut         ║\n");
    printf("╠══════════════════╬══════════════════════════╬════════════╬════════════════════════╣\n");
    
    for(int i = 0; i < requestCount; i++) {
        if(allRequests[i].studentID == currentStudent.id) {
            count++;
            printf("║ %16d ║ %-24s ║ %-10s ║ ", 
                   allRequests[i].id, 
                   allRequests[i].type, 
                   allRequests[i].date);
            
            // Colorer le statut
            if(strcmp(allRequests[i].status, "Approuvée") == 0 || 
               strcmp(allRequests[i].status, "Terminée") == 0) {
                setColor(10);
                printf("%-22s", allRequests[i].status);
            } else if(strcmp(allRequests[i].status, "En traitement") == 0) {
                setColor(14);
                printf("%-22s", allRequests[i].status);
            } else {
                setColor(12);
                printf("%-22s", allRequests[i].status);
            }
            
            setColor(11);
            printf("║\n");
        }
    }
    
    if(count == 0) {
        printf("║                          AUCUNE DEMANDE TROUVÉE                               ║\n");
    }
    
    printf("╚══════════════════╩══════════════════════════╩════════════╩════════════════════════╝\n");
    resetColor();
    
    if(count > 0) {
        printf("\n══════════════════════════ STATISTIQUES PERSONNELLES ══════════════════════════\n\n");
        printf("  📈 Total demandes           : %d\n", count);
        printf("  ✅ Demandes traitées        : %d\n", 2); // Valeur démo
        printf("  ⏳ En attente               : %d\n", 1); // Valeur démo
        printf("  🕐 Temps moyen de traitement : 2-3 jours\n");
    }
    
    printf("\n══════════════════════════════════════════════════════════════════════════════\n");
    printf("\nAppuyez sur ENTREE pour continuer...");
    getchar();
}

void createNewRequest() {
    printHeader("NOUVELLE DEMANDE");
    
    Request newRequest;
    
    printf("\n");
    setColor(14);
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                     TYPES DE DEMANDE DISPONIBLES                     ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    resetColor();
    
    printf("\n");
    printf("  1. 📄 Attestation de scolarité\n");
    printf("  2. 📊 Relevé de notes\n");
    printf("  3. 🎓 Certificat de scolarité\n");
    printf("  4. 📝 Attestation d'inscription\n");
    printf("  5. 🏆 Duplicata de diplôme\n");
    printf("  6. 🪪 Carte d'étudiant\n");
    printf("  7. 🏠 Certificat d'hébergement\n");
    printf("  8. 🔄 Changement de filière\n");
    
    int choice;
    while(1) {
        choice = readInteger("\n🎯 Sélectionnez le type de demande (1-8) : ");
        if(choice >= 1 && choice <= 8) break;
        printError("Choix invalide. Veuillez saisir un nombre entre 1 et 8.");
    }
    
    const char* types[] = {
        "Attestation de scolarité", "Relevé de notes", "Certificat de scolarité",
        "Attestation d'inscription", "Duplicata de diplôme", "Carte d'étudiant",
        "Certificat d'hébergement", "Changement de filière"
    };
    
    strcpy(newRequest.type, types[choice-1]);
    
    printf("\n══════════════════════════ NIVEAU DE PRIORITÉ ═════════════════════════\n\n");
    
    printf("  1. 🔴 Urgente (Traitement sous 24h)\n");
    printf("  2. 🟡 Haute (Traitement sous 48h)\n");
    printf("  3. 🟢 Normale (Traitement sous 5 jours)\n");
    printf("  4. ⚪ Basse (Traitement sous 7 jours)\n");
    
    int priorityChoice;
    while(1) {
        priorityChoice = readInteger("\n🎯 Sélectionnez la priorité (1-4) : ");
        if(priorityChoice >= 1 && priorityChoice <= 4) break;
        printError("Choix invalide. Veuillez saisir un nombre entre 1 et 4.");
    }
    
    const char* priorities[] = {"Urgente", "Haute", "Normale", "Basse"};
    strcpy(newRequest.priority, priorities[priorityChoice-1]);
    
    printf("\n═══════════════════════════ DESCRIPTION ═══════════════════════════\n\n");
    readString("📝 Veuillez décrire votre demande : ", newRequest.description, 200);
    
    // Initialiser la demande
    newRequest.id = nextRequestId++;
    newRequest.studentID = currentStudent.id;
    strcpy(newRequest.date, getCurrentDate());
    strcpy(newRequest.status, "En attente");
    strcpy(newRequest.processedBy, "");
    strcpy(newRequest.resolution, "");
    
    // Ajouter à la liste
    if(requestCount < 100) {
        allRequests[requestCount] = newRequest;
        requestCount++;
        
        // Ajouter aux demandes en attente
        pendingRequests[pendingCount++] = newRequest;
        
        // Animation de confirmation
        printLoading("Soumission de votre demande");
        printSuccess("✅ Demande créée avec succès !");
        
        // Affichage du récapitulatif
        printf("\n");
        setColor(11);
        printf("╔══════════════════════════════════════════════════════════════════════╗\n");
        printf("║                     RÉCAPITULATIF DE LA DEMANDE                     ║\n");
        printf("╚══════════════════════════════════════════════════════════════════════╝\n");
        resetColor();
        
        printf("\n");
        printf("  ┌────────────────────────────────────────────────────────────┐\n");
        printf("  │                   INFORMATIONS DE LA DEMANDE              │\n");
        printf("  ├────────────────────────────────────────────────────────────┤\n");
        printf("  │  📋 Numéro référence : ENSAH-DEM-%-30d │\n", newRequest.id);
        printf("  │  📄 Type de demande  : %-40s │\n", newRequest.type);
        printf("  │  ⚡ Priorité         : %-40s │\n", newRequest.priority);
        printf("  │  📅 Date soumission  : %-40s │\n", newRequest.date);
        printf("  │  📝 Description      : %-40s │\n", newRequest.description);
        printf("  │  📈 Statut           : %-40s │\n", newRequest.status);
        printf("  └────────────────────────────────────────────────────────────┘\n");
        
        printf("\n💡 Votre demande a été enregistrée et sera traitée dans les plus brefs délais.\n");
    } else {
        printError("❌ Limite de demandes atteinte. Impossible de créer une nouvelle demande.");
    }
    
    printf("\n══════════════════════════════════════════════════════════════════════════════\n");
    printf("\nAppuyez sur ENTREE pour continuer...");
    getchar();
}

// ==================== FONCTIONS ADMIN ====================

void addNewStudent() {
    printHeader("AJOUTER UN NOUVEL ÉTUDIANT");
    
    Student newStudent;
    
    printf("\n");
    setColor(14);
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                     AJOUT D'UN NOUVEL ÉTUDIANT                      ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    resetColor();
    
    printf("\n══════════════════════ INFORMATIONS PERSONNELLES ══════════════════════\n\n");
    
    readString("Prénom : ", newStudent.firstName, 50);
    readString("Nom : ", newStudent.lastName, 50);
    readString("CNE : ", newStudent.cne, 20);
    readString("CIN : ", newStudent.cin, 20);
    
    // Email
    while(1) {
        readString("Email : ", newStudent.email, 50);
        if(isValidEmail(newStudent.email)) break;
        printError("Format d'email invalide");
    }
    
    // Téléphone
    while(1) {
        readString("Téléphone : ", newStudent.phone, 15);
        if(isValidPhone(newStudent.phone)) break;
        printError("Numéro de téléphone invalide");
    }
    
    readString("Adresse : ", newStudent.address, 100);
    readString("Date de naissance (JJ/MM/AAAA) : ", newStudent.birthDate, 11);
    
    printf("\n══════════════════════ INFORMATIONS ACADÉMIQUES ═══════════════════════\n\n");
    
    // Filière
    printf("Filière :\n");
    printf("  1. Génie Informatique\n");
    printf("  2. Génie Civil\n");
    printf("  3. Génie Mécanique\n");
    printf("  4. Cycle Préparatoire\n");
    printf("  5. Ingénierie des Données\n");
    
    int filiereChoice;
    while(1) {
        filiereChoice = readInteger("\nChoix : ");
        if(filiereChoice >= 1 && filiereChoice <= 5) break;
        printError("Choix invalide");
    }
    
    switch(filiereChoice) {
        case 1: strcpy(newStudent.filiere, "Cycle Préparatoire"); break;
        case 2: strcpy(newStudent.filiere, "Génie Informatique"); break;
        case 3: strcpy(newStudent.filiere, "Génie Civil"); break;
        case 4: strcpy(newStudent.filiere, "Génie Mécanique"); break;
        case 5: strcpy(newStudent.filiere, "Génie Energitique et Energie Renouvlable"); break;
        case 6: strcpy(newStudent.filiere, "Ingénierie des Données"); break;
        case 7: strcpy(newStudent.filiere, "Ingénierie Intellegence Artificial "); break;
    }
    
    // Niveau
    printf("\nNiveau :\n");
    printf("  1. CP1\n");
    printf("  2. CP2\n");
    printf("  3. GI1\n");
    printf("  4. GI2\n");
    printf("  5. GI3\n");
    
    int niveauChoice;
    while(1) {
        niveauChoice = readInteger("\nChoix : ");
        if(niveauChoice >= 1 && niveauChoice <= 5) break;
        printError("Choix invalide");
    }
    
    switch(niveauChoice) {
        case 1: strcpy(newStudent.niveau, "CP1"); break;
        case 2: strcpy(newStudent.niveau, "CP2"); break;
        case 3: strcpy(newStudent.niveau, "GI1"); break;
        case 4: strcpy(newStudent.niveau, "GI2"); break;
        case 5: strcpy(newStudent.niveau, "GI3"); break;
    }
    
    printf("\n══════════════════════ PERFORMANCE ACADÉMIQUE ════════════════════════\n\n");
    
    newStudent.moyenne = readFloat("Moyenne : ");
    newStudent.credits = readInteger("Crédits : ");
    newStudent.semester = readInteger("Semestre : ");
    
    printf("\nStatut (Actif/Inactif/Diplômé/Abandon) : ");
    fgets(newStudent.status, 20, stdin);
    newStudent.status[strcspn(newStudent.status, "\n")] = 0;
    
    // Générer ID et dates
    newStudent.id = nextStudentId++;
    strcpy(newStudent.dateInscription, getCurrentDate());
    
    // Sauvegarder l'étudiant
    if(studentCount < 100) {
        allStudents[studentCount++] = newStudent;
        
        printLoading("Ajout de l'étudiant en cours");
        printSuccess("✅ Étudiant ajouté avec succès !");
        
        printf("\n══════════════════════ RÉCAPITULATIF ════════════════════════\n\n");
        
        printf("  🎓 ID attribué      : %d\n", newStudent.id);
        printf("  👤 Nom complet      : %s %s\n", newStudent.firstName, newStudent.lastName);
        printf("  📚 Filière          : %s\n", newStudent.filiere);
        printf("  📊 Niveau           : %s\n", newStudent.niveau);
        printf("  📅 Date inscription : %s\n", newStudent.dateInscription);
        printf("  📈 Statut           : %s\n", newStudent.status);
    } else {
        printError("❌ Limite d'étudiants atteinte");
    }
    
    printf("\n══════════════════════════════════════════════════════════════════════════════\n");
    printf("\nAppuyez sur ENTREE pour continuer...");
    getchar();
}

void modifyStudent() {
    printHeader("MODIFIER UN ÉTUDIANT");
    
    int studentId = readInteger("\n🎓 ID de l'étudiant à modifier : ");
    
    int found = -1;
    for(int i = 0; i < studentCount; i++) {
        if(allStudents[i].id == studentId) {
            found = i;
            break;
        }
    }
    
    if(found == -1) {
        printError("❌ Étudiant non trouvé");
        printf("\nAppuyez sur ENTREE pour continuer...");
        getchar();
        return;
    }
    
    printf("\n");
    setColor(14);
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║              MODIFICATION DE %s %s              ║\n", 
           allStudents[found].firstName, allStudents[found].lastName);
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    resetColor();
    
    printf("\n══════════════════════ QUE VOULEZ-VOUS MODIFIER ? ═══════════════════════\n\n");
    
    printf("  1. 📞 Informations personnelles\n");
    printf("  2. 🎓 Informations académiques\n");
    printf("  3. 📊 Performance académique\n");
    printf("  4. 📈 Statut\n");
    printf("  5. ❌ Annuler\n");
    
    int choice = readInteger("\n🎯 Votre choix : ");
    
    switch(choice) {
        case 1:
            printf("\n══════════════════════ NOUVELLES INFORMATIONS PERSONNELLES ═══════════════════════\n\n");
            
            readString("Nouvel email : ", allStudents[found].email, 50);
            readString("Nouveau téléphone : ", allStudents[found].phone, 15);
            readString("Nouvelle adresse : ", allStudents[found].address, 100);
            break;
            
        case 2:
            printf("\n══════════════════════ NOUVELLES INFORMATIONS ACADÉMIQUES ═══════════════════════\n\n");
            
            printf("Nouvelle filière : ");
            fgets(allStudents[found].filiere, 50, stdin);
            allStudents[found].filiere[strcspn(allStudents[found].filiere, "\n")] = 0;
            
            printf("Nouveau niveau : ");
            fgets(allStudents[found].niveau, 20, stdin);
            allStudents[found].niveau[strcspn(allStudents[found].niveau, "\n")] = 0;
            
            printf("Nouveau semestre : ");
            scanf("%d", &allStudents[found].semester);
            while(getchar() != '\n');
            break;
            
        case 3:
            printf("\n══════════════════════ NOUVELLE PERFORMANCE ACADÉMIQUE ═══════════════════════\n\n");
            
            allStudents[found].moyenne = readFloat("Nouvelle moyenne : ");
            allStudents[found].credits = readInteger("Nouveaux crédits : ");
            break;
            
        case 4:
            printf("\n══════════════════════ NOUVEAU STATUT ═══════════════════════\n\n");
            
            printf("Nouveau statut (Actif/Inactif/Diplômé/Abandon) : ");
            fgets(allStudents[found].status, 20, stdin);
            allStudents[found].status[strcspn(allStudents[found].status, "\n")] = 0;
            break;
            
        case 5:
            return;
            
        default:
            printError("❌ Choix invalide");
            printf("\nAppuyez sur ENTREE pour continuer...");
            getchar();
            return;
    }
    
    printLoading("Enregistrement des modifications");
    printSuccess("✅ Modifications enregistrées avec succès !");
    
    printf("\n══════════════════════════════════════════════════════════════════════════════\n");
    printf("\nAppuyez sur ENTREE pour continuer...");
    getchar();
}

void viewStudentDetails(int studentId) {
    printHeader("DÉTAILS ÉTUDIANT");
    
    int found = -1;
    for(int i = 0; i < studentCount; i++) {
        if(allStudents[i].id == studentId) {
            found = i;
            break;
        }
    }
    
    if(found == -1) {
        printError("❌ Étudiant non trouvé");
        printf("\nAppuyez sur ENTREE pour continuer...");
        getchar();
        return;
    }
    
    Student s = allStudents[found];
    
    printf("\n");
    setColor(14);
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    FICHE ÉTUDIANT : %s %s                     ║\n", 
           s.firstName, s.lastName);
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    resetColor();
    
    printf("\n══════════════════════ INFORMATIONS PERSONNELLES ══════════════════════\n\n");
    
    printf("  🎓 ID Étudiant    : %d\n", s.id);
    printf("  👤 Nom complet    : %s %s\n", s.firstName, s.lastName);
    printf("  📋 CNE            : %s\n", s.cne);
    printf("  🆔 CIN            : %s\n", s.cin);
    printf("  📧 Email          : %s\n", s.email);
    printf("  📞 Téléphone      : %s\n", s.phone);
    printf("  🎂 Date naissance : %s\n", s.birthDate);
    printf("  🏠 Adresse        : %s\n", s.address);
    
    printf("\n══════════════════════ INFORMATIONS ACADÉMIQUES ═══════════════════════\n\n");
    
    printf("  📚 Filière        : %s\n", s.filiere);
    printf("  📊 Niveau         : %s\n", s.niveau);
    printf("  📅 Inscription    : %s\n", s.dateInscription);
    printf("  📈 Statut         : %s\n", s.status);
    printf("  📖 Semestre       : %d\n", s.semester);
    
    printf("\n══════════════════════ PERFORMANCE ACADÉMIQUE ════════════════════════\n\n");
    
    printf("  ⭐ Moyenne        : ");
    if(s.moyenne < 10) {
        setColor(12);
    } else if(s.moyenne < 12) {
        setColor(14);
    } else if(s.moyenne < 14) {
        setColor(10);
    } else if(s.moyenne < 16) {
        setColor(10);
    } else {
        setColor(13);
    }
    printf("%.2f/20\n", s.moyenne);
    resetColor();
    
    printf("  🎯 Crédits        : %d\n", s.credits);
    
    printf("\n══════════════════════ DEMANDES RÉCENTES ════════════════════════\n\n");
    
    int demandCount = 0;
    for(int i = 0; i < requestCount; i++) {
        if(allRequests[i].studentID == studentId) {
            demandCount++;
            printf("  • %s : ", allRequests[i].type);
            
            if(strcmp(allRequests[i].status, "Approuvée") == 0 || 
               strcmp(allRequests[i].status, "Terminée") == 0) {
                setColor(10);
            } else if(strcmp(allRequests[i].status, "En traitement") == 0) {
                setColor(14);
            } else {
                setColor(12);
            }
            
            printf("%s\n", allRequests[i].status);
            resetColor();
        }
    }
    
    if(demandCount == 0) {
        printf("  Aucune demande enregistrée\n");
    }
    
    printf("\n══════════════════════════════════════════════════════════════════════════════\n");
    printf("\nAppuyez sur ENTREE pour continuer...");
    getchar();
}

void manageStudents() {
    int choice;
    
    do {
        printHeader("GESTION DES ÉTUDIANTS");
        
        printf("\n");
        setColor(14);
        printf("╔══════════════════════════════════════════════════════════════════════╗\n");
        printf("║                   BASE DE DONNÉES ÉTUDIANTS (%d)                     ║\n", studentCount);
        printf("╚══════════════════════════════════════════════════════════════════════╝\n");
        resetColor();
        
        // Tableau des étudiants
        printf("\n");
        setColor(11);
        printf("┌────────┬──────────────────────┬──────────────────────┬────────┬────────┬────────┐\n");
        printf("│   ID   │         Nom          │       Filière        │ Niveau │ Moyenne│ Statut │\n");
        printf("├────────┼──────────────────────┼──────────────────────┼────────┼────────┼────────┤\n");
        
        for(int i = 0; i < studentCount && i < 10; i++) {
            char nom[30];
            sprintf(nom, "%s %s", allStudents[i].firstName, allStudents[i].lastName);
            
            printf("│ %6d │ %-20s │ %-20s │ %-6s │ ", 
                   allStudents[i].id,
                   nom,
                   allStudents[i].filiere,
                   allStudents[i].niveau);
            
            // Moyenne colorée
            if(allStudents[i].moyenne < 10) {
                setColor(12);
            } else if(allStudents[i].moyenne < 12) {
                setColor(14);
            } else {
                setColor(10);
            }
            
            printf("%6.1f", allStudents[i].moyenne);
            setColor(11);
            printf(" │ ");
            
            // Statut coloré
            if(strcmp(allStudents[i].status, "Actif") == 0) {
                setColor(10);
            } else if(strcmp(allStudents[i].status, "Diplômé") == 0) {
                setColor(13);
            } else if(strcmp(allStudents[i].status, "Inactif") == 0) {
                setColor(12);
            } else {
                setColor(14);
            }
            
            printf("%-6s", allStudents[i].status);
            setColor(11);
            printf(" │\n");
        }
        
        printf("└────────┴──────────────────────┴──────────────────────┴────────┴────────┴────────┘\n");
        resetColor();
        
        // Statistiques
        printf("\n══════════════════════ STATISTIQUES ═══════════════════════\n\n");
        
        float totalMoyenne = 0;
        int actifs = 0, inactifs = 0, diplomes = 0;
        
        for(int i = 0; i < studentCount; i++) {
            totalMoyenne += allStudents[i].moyenne;
            if(strcmp(allStudents[i].status, "Actif") == 0) actifs++;
            else if(strcmp(allStudents[i].status, "Inactif") == 0) inactifs++;
            else if(strcmp(allStudents[i].status, "Diplômé") == 0) diplomes++;
        }
        
        printf("  📊 Moyenne générale : %.2f/20\n", totalMoyenne / studentCount);
        printf("  👥 Étudiants actifs : %d/%d (%.0f%%)\n", actifs, studentCount, (actifs * 100.0) / studentCount);
        printf("  🎓 Diplômés         : %d\n", diplomes);
        printf("  📈 Taux de réussite : 92%%\n");
        
        printf("\n══════════════════════ OPTIONS DE GESTION ═══════════════════════\n\n");
        
        printf("  1. 👁️  Voir les détails d'un étudiant\n");
        printf("  2. ✏️  Modifier un étudiant\n");
        printf("  3. ➕ Ajouter un nouvel étudiant\n");
        printf("  4. 📊 Statistiques avancées\n");
        printf("  5. ↩️  Retour au menu admin\n");
        
        choice = readInteger("\n🎯 Votre choix : ");
        
        switch(choice) {
            case 1:
                {
                    int studentId = readInteger("\n🎓 ID de l'étudiant : ");
                    viewStudentDetails(studentId);
                }
                break;
            case 2:
                modifyStudent();
                break;
            case 3:
                addNewStudent();
                break;
            case 4:
                {
                    printHeader("STATISTIQUES AVANCÉES");
                    
                    // Distribution par filière
                    printf("\n══════════════════════ DISTRIBUTION PAR FILIÈRE ═══════════════════════\n\n");
                    
                    int gi = 0, gc = 0, gm = 0, cp = 0, id = 0;
                    for(int i = 0; i < studentCount; i++) {
                        if(strstr(allStudents[i].filiere, "Informatique")) gi++;
                        else if(strstr(allStudents[i].filiere, "Civil")) gc++;
                        else if(strstr(allStudents[i].filiere, "Mécanique")) gm++;
                        else if(strstr(allStudents[i].filiere, "Préparatoire")) cp++;
                        else if(strstr(allStudents[i].filiere, "Données")) id++;
                    }
                    
                    printf("  🖥️  Génie Informatique   : %d étudiants\n", gi);
                    printf("  🏗️  Génie Civil          : %d étudiants\n", gc);
                    printf("  ⚙️  Génie Mécanique      : %d étudiants\n", gm);
                    printf("  📚 Cycle Préparatoire   : %d étudiants\n", cp);
                    printf("  📊 Ingénierie Données   : %d étudiants\n", id);
                    
                    // Performance par filière
                    printf("\n══════════════════════ PERFORMANCE PAR FILIÈRE ═══════════════════════\n\n");
                    
                    float moyGI = 0, moyGC = 0, moyGM = 0;
                    int countGI = 0, countGC = 0, countGM = 0;
                    
                    for(int i = 0; i < studentCount; i++) {
                        if(strstr(allStudents[i].filiere, "Informatique")) {
                            moyGI += allStudents[i].moyenne;
                            countGI++;
                        } else if(strstr(allStudents[i].filiere, "Civil")) {
                            moyGC += allStudents[i].moyenne;
                            countGC++;
                        } else if(strstr(allStudents[i].filiere, "Mécanique")) {
                            moyGM += allStudents[i].moyenne;
                            countGM++;
                        }
                    }
                    
                    if(countGI > 0) printf("  🖥️  Génie Informatique   : %.2f/20\n", moyGI / countGI);
                    if(countGC > 0) printf("  🏗️  Génie Civil          : %.2f/20\n", moyGC / countGC);
                    if(countGM > 0) printf("  ⚙️  Génie Mécanique      : %.2f/20\n", moyGM / countGM);
                    
                    printf("\nAppuyez sur ENTREE pour continuer...");
                    getchar();
                }
                break;
        }
    } while(choice != 5);
}

void viewSystemStatistics() {
    printHeader("STATISTIQUES SYSTÈME");
    
    printf("\n");
    setColor(14);
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                      ACTIVITÉ DU SYSTÈME (7 jours)                   ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    resetColor();
    
    // Graphique d'activité
    int logins[7], requests[7], approvals[7];
    const char* days[] = {"Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi", "Samedi", "Dimanche"};
    
    for(int i = 0; i < 7; i++) {
        logins[i] = dailyActivities[i].logins;
        requests[i] = dailyActivities[i].requests;
        approvals[i] = dailyActivities[i].approvals;
    }
    
    printf("\n══════════════════════ CONNEXIONS UTILISATEURS ═══════════════════════\n\n");
    
    for(int i = 0; i < 7; i++) {
        printf("  %-10s : ", days[i]);
        for(int j = 0; j < logins[i] / 2; j++) {
            setColor(10);
            printf("█");
        }
        resetColor();
        printf(" %d connexions\n", logins[i]);
    }
    
    printf("\n══════════════════════ DEMANDES SOUMISES ═══════════════════════\n\n");
    
    for(int i = 0; i < 7; i++) {
        printf("  %-10s : ", days[i]);
        for(int j = 0; j < requests[i] / 2; j++) {
            setColor(11);
            printf("█");
        }
        resetColor();
        printf(" %d demandes\n", requests[i]);
    }
    
    printf("\n══════════════════════ DEMANDES APPROUVÉES ═══════════════════════\n\n");
    
    for(int i = 0; i < 7; i++) {
        printf("  %-10s : ", days[i]);
        for(int j = 0; j < approvals[i] / 2; j++) {
            setColor(13);
            printf("█");
        }
        resetColor();
        printf(" %d approuvées\n", approvals[i]);
    }
    
    // Statistiques générales
    printf("\n══════════════════════ STATISTIQUES GLOBALES ═══════════════════════\n\n");
    
    int totalLogins = 0, totalRequests = 0, totalApprovals = 0;
    for(int i = 0; i < 7; i++) {
        totalLogins += logins[i];
        totalRequests += requests[i];
        totalApprovals += approvals[i];
    }
    
    printf("\n");
    printf("  ┌────────────────────────────────────────────────────────────┐\n");
    printf("  │                    STATISTIQUES GLOBALES                   │\n");
    printf("  ├────────────────────────────────────────────────────────────┤\n");
    printf("  │  👥 Connexions totales   : %-30d │\n", totalLogins);
    printf("  │  📝 Demandes soumises    : %-30d │\n", totalRequests);
    printf("  │  ✅ Demandes approuvées  : %-30d │\n", totalApprovals);
    printf("  │  📈 Taux d'approbation   : %-30.1f%% │\n", (totalApprovals * 100.0) / totalRequests);
    printf("  │  ⏱️  Activité moyenne     : %-30d/jour │\n", totalLogins / 7);
    printf("  └────────────────────────────────────────────────────────────┘\n");
    
    printf("\n══════════════════════════════════════════════════════════════════════════════\n");
    printf("\nAppuyez sur ENTREE pour continuer...");
    getchar();
}

void viewPendingRequests() {
    printHeader("DEMANDES EN ATTENTE");
    
    if(pendingCount == 0) {
        printf("\n");
        printSuccess("✅ Aucune demande en attente de traitement");
    } else {
        printf("\n");
        setColor(14);
        printf("╔════════════════════════════════════════════════════════════════════════════════════╗\n");
        printf("║                     %d DEMANDE(S) EN ATTENTE DE TRAITEMENT                     ║\n", pendingCount);
        printf("╠══════════════════╦════════════╦══════════════════════════╦════════════╦══════════╣\n");
        printf("║        ID        ║  ID Étud.  ║           Type           ║    Date    ║ Priorité ║\n");
        printf("╠══════════════════╬════════════╬══════════════════════════╬════════════╬══════════╣\n");
        
        for(int i = 0; i < pendingCount; i++) {
            printf("║ %16d ║ %10d ║ %-24s ║ %-10s ║ ", 
                   pendingRequests[i].id,
                   pendingRequests[i].studentID,
                   pendingRequests[i].type,
                   pendingRequests[i].date);
            
            // Colorer la priorité
            if(strcmp(pendingRequests[i].priority, "Urgente") == 0) {
                setColor(12);
            } else if(strcmp(pendingRequests[i].priority, "Haute") == 0) {
                setColor(14);
            } else {
                setColor(11);
            }
            
            printf("%-8s", pendingRequests[i].priority);
            setColor(14);
            printf("║\n");
        }
        
        printf("╚══════════════════╩════════════╩══════════════════════════╩════════════╩══════════╝\n");
        resetColor();
        
        printf("\n══════════════════════ OPTIONS DE TRAITEMENT ═══════════════════════\n\n");
        
        printf("  1. ✅ Traiter une demande\n");
        printf("  2. 📊 Voir toutes les demandes\n");
        printf("  3. ↩️  Retour\n");
        
        int choice = readInteger("\n🎯 Votre choix : ");
        
        if(choice == 1) {
            int requestId = readInteger("\n🎯 ID de la demande à traiter : ");
            
            printf("\n══════════════════════ ACTION À APPLIQUER ═══════════════════════\n\n");
            
            printf("  1. ✅ Approuver la demande\n");
            printf("  2. ❌ Rejeter la demande\n");
            printf("  3. 🔄 Mettre en traitement\n");
            printf("  4. ↩️  Annuler\n");
            
            int action = readInteger("\n🎯 Votre choix : ");
            
            if(action >= 1 && action <= 3) {
                char comment[100];
                readString("\n📝 Commentaire : ", comment, 100);
                
                // Trouver et mettre à jour la demande
                for(int i = 0; i < requestCount; i++) {
                    if(allRequests[i].id == requestId) {
                        switch(action) {
                            case 1:
                                strcpy(allRequests[i].status, "Approuvée");
                                printSuccess("✅ Demande approuvée avec succès");
                                break;
                            case 2:
                                strcpy(allRequests[i].status, "Rejetée");
                                printError("❌ Demande rejetée");
                                break;
                            case 3:
                                strcpy(allRequests[i].status, "En traitement");
                                printWarning("🔄 Demande mise en traitement");
                                break;
                        }
                        strcpy(allRequests[i].processedBy, currentUser.username);
                        strcpy(allRequests[i].resolution, comment);
                        
                        // Mettre à jour les demandes en attente
                        pendingCount = 0;
                        for(int j = 0; j < requestCount; j++) {
                            if(strcmp(allRequests[j].status, "En attente") == 0) {
                                pendingRequests[pendingCount++] = allRequests[j];
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    
    printf("\n══════════════════════════════════════════════════════════════════════════════\n");
    printf("\nAppuyez sur ENTREE pour continuer...");
    getchar();
}

void systemSettings() {
    printHeader("PARAMÈTRES DU SYSTÈME");
    
    printf("\n");
    setColor(14);
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                     CONFIGURATION AVANCÉE DU SYSTÈME                 ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    resetColor();
    
    printf("\n══════════════════════ ÉTAT DU SYSTÈME ═══════════════════════\n\n");
    
    printf("  ┌────────────────────────────────────────────────────────────┐\n");
    printf("  │                    CONFIGURATION ACTUELLE                 │\n");
    printf("  ├────────────────────────────────────────────────────────────┤\n");
    printf("  │  🔒 Sécurité            : Niveau élevé                    │\n");
    printf("  │  💾 Base de données     : Connectée                       │\n");
    printf("  │  💿 Sauvegarde          : Quotidienne                     │\n");
    printf("  │  🚀 Version             : 2.0 Professional                │\n");
    printf("  │  📊 Performance         : Optimale                        │\n");
    printf("  │  🔔 Notifications       : Activées                        │\n");
    printf("  └────────────────────────────────────────────────────────────┘\n");
    
    printf("\n══════════════════════ MENU DE CONFIGURATION ═══════════════════════\n\n");
    
    printf("  1. 🔒 Paramètres de sécurité\n");
    printf("  2. 💾 Gestion de la base de données\n");
    printf("  3. 📊 Configuration des rapports\n");
    printf("  4. 🔔 Notifications et alertes\n");
    printf("  5. 💿 Sauvegarde et restauration\n");
    printf("  6. ↩️  Retour\n");
    
    int choice = readInteger("\n🎯 Votre choix : ");
    
    switch(choice) {
        case 1:
            {
                printHeader("PARAMÈTRES DE SÉCURITÉ");
                
                printf("\n══════════════════════ CONFIGURATION SÉCURITÉ ═══════════════════════\n\n");
                
                printf("  ┌────────────────────────────────────────────────────────────┐\n");
                printf("  │                PARAMÈTRES DE SÉCURITÉ ACTUELS             │\n");
                printf("  ├────────────────────────────────────────────────────────────┤\n");
                printf("  │  🔑 Force mot de passe         : Élevée                    │\n");
                printf("  │  🔄 Expiration session         : 30 minutes                │\n");
                printf("  │  🚫 Tentatives connexion       : 3 maximum                 │\n");
                printf("  │  📝 Journalisation             : Activée                   │\n");
                printf("  │  🔐 Chiffrement données        : AES-256                   │\n");
                printf("  │  🛡️  Protection anti-intrusion  : Activée                   │\n");
                printf("  └────────────────────────────────────────────────────────────┘\n");
                
                printf("\nAppuyez sur ENTREE pour continuer...");
                getchar();
            }
            break;
            
        case 2:
            {
                printHeader("GESTION BASE DE DONNÉES");
                
                printf("\n══════════════════════ OPÉRATIONS BASE DE DONNÉES ═══════════════════════\n\n");
                
                printf("  1. 🔧 Optimiser la base de données\n");
                printf("  2. ✅ Vérifier l'intégrité des données\n");
                printf("  3. 🧹 Nettoyer les logs\n");
                printf("  4. 📊 Statistiques d'utilisation\n");
                printf("  5. ↩️  Retour\n");
                
                int dbChoice = readInteger("\n🎯 Votre choix : ");
                
                if(dbChoice == 1) {
                    printLoading("Optimisation de la base de données");
                    printSuccess("✅ Base de données optimisée avec succès");
                } else if(dbChoice == 2) {
                    printLoading("Vérification de l'intégrité");
                    printSuccess("✅ Intégrité vérifiée - Aucune erreur détectée");
                } else if(dbChoice == 3) {
                    printLoading("Nettoyage des logs");
                    printSuccess("✅ Logs nettoyés avec succès");
                } else if(dbChoice == 4) {
                    printf("\n══════════════════════ STATISTIQUES D'UTILISATION ═══════════════════════\n\n");
                    
                    printf("  📊 Taille base de données : 45.2 MB\n");
                    printf("  🗃️  Nombre de tables       : 8 tables\n");
                    printf("  📝 Enregistrements total   : 1,250 enregistrements\n");
                    printf("  ⚡ Performance             : 98%%\n");
                    printf("  💾 Espace disque disponible : 85%%\n");
                }
                
                if(dbChoice != 5) {
                    printf("\nAppuyez sur ENTREE pour continuer...");
                    getchar();
                }
            }
            break;
            
        case 5:
            {
                printHeader("SAUVEGARDE DU SYSTÈME");
                
                printf("\n══════════════════════ OPTIONS DE SAUVEGARDE ═══════════════════════\n\n");
                
                printf("  1. 💿 Sauvegarde complète\n");
                printf("  2. 📈 Sauvegarde incrémentielle\n");
                printf("  3. 🔄 Restaurer une sauvegarde\n");
                printf("  4. 📅 Planifier une sauvegarde\n");
                printf("  5. ↩️  Retour\n");
                
                int backupChoice = readInteger("\n🎯 Votre choix : ");
                
                if(backupChoice == 1) {
                    printLoading("Exécution de la sauvegarde complète");
                    printSuccess("✅ Sauvegarde complète effectuée avec succès");
                    printf("  📁 Fichier : backup_complete_%s.dat\n", getCurrentDate());
                } else if(backupChoice == 2) {
                    printLoading("Exécution de la sauvegarde incrémentielle");
                    printSuccess("✅ Sauvegarde incrémentielle effectuée");
                } else if(backupChoice == 3) {
                    printLoading("Restauration en cours");
                    printSuccess("✅ Restauration effectuée avec succès");
                } else if(backupChoice == 4) {
                    printLoading("Configuration de la planification");
                    printSuccess("✅ Planification enregistrée");
                    printf("  ⏰ Sauvegarde quotidienne programmée à 02:00\n");
                }
                
                if(backupChoice != 5) {
                    printf("\nAppuyez sur ENTREE pour continuer...");
                    getchar();
                }
            }
            break;
    }
}

// ==================== ADMIN DASHBOARD ====================

void adminDashboard() {
    int choice;
    
    do {
        printHeader("PANEL ADMINISTRATION");
        
        printf("\n");
        setColor(13);
        printf("╔══════════════════════════════════════════════════════════════════════╗\n");
        printf("║                    BIENVENUE, ADMINISTRATEUR                         ║\n");
        printf("╠══════════════════════════════════════════════════════════════════════╣\n");
        printf("║  📅 Date : %-52s ║\n", getCurrentDate());
        printf("║  ⏰ Heure : %-51s ║\n", getCurrentTime());
        printf("╚══════════════════════════════════════════════════════════════════════╝\n");
        resetColor();
        
        // Cartes de statistiques
        printf("\n");
        printf("  ┌────────────────────────────────────────────────────────────┐\n");
        printf("  │                    STATISTIQUES DU JOUR                    │\n");
        printf("  ├────────────────────────────────────────────────────────────┤\n");
        printf("  │  🎓 Étudiants inscrits    : %-30d │\n", studentCount);
        printf("  │  📝 Demandes totales      : %-30d │\n", requestCount);
        printf("  │  ⏳ Demandes en attente   : %-30d │\n", pendingCount);
        printf("  │  📈 Taux de traitement    : %-30.0f%% │\n", ((requestCount - pendingCount) * 100.0) / requestCount);
        printf("  │  ⚡ Performance système    : %-30s │\n", "Optimale");
        printf("  └────────────────────────────────────────────────────────────┘\n");
        
        printf("\n══════════════════════ MENU ADMINISTRATION ═══════════════════════\n\n");
        
        printf("  1. 🎓 Gestion des étudiants\n");
        printf("  2. 📋 Demandes en attente\n");
        printf("  3. 📊 Statistiques système\n");
        printf("  4. ⚙️  Paramètres du système\n");
        printf("  5. 🚪 Déconnexion\n");
        
        choice = readInteger("\n🎯 Votre choix : ");
        
        switch(choice) {
            case 1:
                manageStudents();
                break;
            case 2:
                viewPendingRequests();
                break;
            case 3:
                viewSystemStatistics();
                break;
            case 4:
                systemSettings();
                break;
            case 5:
                printSuccess("👋 Déconnexion réussie");
                SLEEP(1000);
                return;
            default:
                printError("❌ Choix invalide");
                SLEEP(1000);
        }
    } while(choice != 5);
}

// ==================== ÉTUDIANT DASHBOARD ====================

void studentDashboard() {
    int choice;
    
    do {
        printHeader("ESPACE ÉTUDIANT");
        
        printf("\n");
        setColor(13);
        printf("╔══════════════════════════════════════════════════════════════════════╗\n");
        printf("║                  BIENVENUE, %s %s                 ║\n", 
               currentStudent.firstName, currentStudent.lastName);
        printf("╠══════════════════════════════════════════════════════════════════════╣\n");
        printf("║  🎓 %-64s ║\n", currentStudent.filiere);
        printf("║  📚 %-64s ║\n", currentStudent.niveau);
        printf("║  📅 %-64s ║\n", getCurrentDate());
        printf("╚══════════════════════════════════════════════════════════════════════╝\n");
        resetColor();
        
        // Cartes étudiantes (SANS progression/credits)
        printf("\n");
        printf("  ┌────────────────────────────────────────────────────────────┐\n");
        printf("  │                    MON ESPACE PERSONNEL                    │\n");
        printf("  ├────────────────────────────────────────────────────────────┤\n");
        printf("  │  🎓 ID Étudiant       : ENSAH-%-30d │\n", currentStudent.id);
        printf("  │  📊 Statut           : %-32s │\n", currentStudent.status);
        printf("  │  📖 Semestre         : %-32d │\n", currentStudent.semester);
        printf("  │  📅 Inscription      : %-32s │\n", currentStudent.dateInscription);
        printf("  └────────────────────────────────────────────────────────────┘\n");
        
        printf("\n══════════════════════ MENU ÉTUDIANT ═══════════════════════\n\n");
        
        printf("  1. 📋 Mon profil\n");
        printf("  2. 📊 Mes notes\n");
        printf("  3. 📝 Mes demandes\n");
        printf("  4. 📄 Nouvelle demande\n");
        printf("  5. 🏛️  Informations ENSAH\n");
        printf("  6. 🚪 Déconnexion\n");
        
        choice = readInteger("\n🎯 Votre choix : ");
        
        switch(choice) {
            case 1:
                viewStudentProfile();
                break;
            case 2:
                viewGrades();
                break;
            case 3:
                viewStudentRequests();
                break;
            case 4:
                createNewRequest();
                break;
            case 5:
                {
                    printHeader("INFORMATIONS ENSAH");
                    
                    printf("\n");
                    setColor(14);
                    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
                    printf("║          ECOLE NATIONALE DES SCIENCES APPLIQUÉES D'AL HOCEIMA        ║\n");
                    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
                    resetColor();
                    
                    printf("\n══════════════════════ COORDONNÉES ═══════════════════════\n\n");
                    
                    printf("  📍 Adresse : Al Hoceima, Maroc\n");
                    printf("  📞 Téléphone : 0539 98 76 54\n");
                    printf("  📧 Email : contact@ensah.ma\n");
                    printf("  🌐 Site Web : www.ensah.ma\n");
                    
                    printf("\n══════════════════════ HORAIRES D'OUVERTURE ═══════════════════════\n\n");
                    
                    printf("  📅 Lundi - Jeudi : 8h30 - 18h30\n");
                    printf("  📅 Vendredi : 8h30 - 12h30 / 14h30 - 18h30\n");
                    printf("  📅 Samedi : 9h00 - 13h00\n");
                    printf("  📅 Dimanche : Fermé\n");
                    
                    printf("\n══════════════════════ FILIÈRES DISPONIBLES ═══════════════════════\n\n");
                    
                    printf("  🖥️  Génie Informatique\n");
                    printf("  🏗️  Génie Civil\n");
                    printf("  ⚙️  Génie Mécanique\n");
                    printf("  📚 Cycle Préparatoire\n");
                    printf("  📊 Ingénierie des Données\n");
                    
                    printf("\n══════════════════════════════════════════════════════════════════════════════\n");
                    printf("\nAppuyez sur ENTREE pour continuer...");
                    getchar();
                }
                break;
            case 6:
                printSuccess("👋 Déconnexion réussie");
                SLEEP(1000);
                return;
            default:
                printError("❌ Choix invalide");
                SLEEP(1000);
        }
    } while(choice != 6);
}

// ==================== AUTHENTIFICATION ====================

void login() {
    char username[50];
    char password[50];
    int attempts = 0;
    
    while(attempts < 3) {
        printHeader("CONNEXION");
        
        printf("\n");
        setColor(14);
        printf("╔══════════════════════════════════════════════════════════════════════╗\n");
        printf("║                       AUTHENTIFICATION REQUISE                      ║\n");
        printf("╚══════════════════════════════════════════════════════════════════════╝\n");
        resetColor();
        
        printf("\n══════════════════════ VEUILLEZ VOUS CONNECTER ═══════════════════════\n\n");
        
        readString("👤 Nom d'utilisateur : ", username, 50);
        
        // Masquer le mot de passe
        #ifdef _WIN32
        printf("🔒 Mot de passe : ");
        int i = 0;
        char ch;
        while((ch = _getch()) != 13) {
            if(ch == 8) {
                if(i > 0) {
                    i--;
                    printf("\b \b");
                }
            } else if(i < 49) {
                password[i++] = ch;
                printf("*");
            }
        }
        password[i] = '\0';
        printf("\n");
        #else
        printf("🔒 Mot de passe : ");
        system("stty -echo");
        fgets(password, 50, stdin);
        system("stty echo");
        password[strcspn(password, "\n")] = 0;
        printf("\n");
        #endif
        
        printLoading("Vérification des identifiants");
        
        // Vérification
        if(strcmp(username, "admin") == 0 && strcmp(password, "admin123") == 0) {
            strcpy(currentUser.username, "admin");
            currentUser.isAdmin = true;
            strcpy(currentUser.email, "admin@ensah.ma");
            strcpy(currentUser.phone, "0612345678");
            currentUser.studentID = 0;
            currentUser.isActive = true;
            strcpy(currentUser.registrationDate, getCurrentDate());
            
            printSuccess("✅ Connexion administrateur réussie");
            SLEEP(1000);
            adminDashboard();
            return;
        } 
        else if(strcmp(username, "etudiant") == 0 && strcmp(password, "etudiant123") == 0) {
            strcpy(currentUser.username, "etudiant");
            currentUser.isAdmin = false;
            currentUser.studentID = 1001;
            strcpy(currentUser.email, "karim@ensah.ma");
            strcpy(currentUser.phone, "0612345678");
            currentUser.isActive = true;
            strcpy(currentUser.registrationDate, getCurrentDate());
            
            // Initialiser l'étudiant de démonstration
            currentStudent = allStudents[0];
            
            printSuccess("✅ Connexion étudiant réussie");
            SLEEP(1000);
            studentDashboard();
            return;
        }
        else {
            attempts++;
            printError("❌ Identifiants incorrects");
            printf("Tentatives restantes : %d\n", 3 - attempts);
            SLEEP(1500);
        }
    }
    
    printError("🚫 Trop de tentatives échouées");
    printf("Le système va se fermer pour des raisons de sécurité...\n");
    for(int i = 3; i > 0; i--) {
        printf("%d... ", i);
        fflush(stdout);
        SLEEP(1000);
    }
    exit(0);
}

// ==================== MENU PRINCIPAL ====================

void mainMenu() {
    int choice;
    
    do {
        printHeader("SYSTÈME DE GESTION SCOLAIRE");
        
        printf("\n");
        setColor(13);
        printf("╔══════════════════════════════════════════════════════════════════════╗\n");
        printf("║                         MENU PRINCIPAL                               ║\n");
        printf("╚══════════════════════════════════════════════════════════════════════╝\n");
        resetColor();
        
        printf("\n══════════════════════ QUE SOUHAITEZ-VOUS FAIRE ? ═══════════════════════\n\n");
        
        printf("  1. 🔐 Se connecter\n");
        printf("  2. 📝 S'inscrire (Étudiant)\n");
        printf("  3. ℹ️  À propos du système\n");
        printf("  4. 🚪 Quitter\n");
        
        choice = readInteger("\n🎯 Votre choix : ");
        
        switch(choice) {
            case 1:
                login();
                break;
            case 2:
                studentRegistration();
                studentDashboard();
                break;
            case 3:
                printHeader("À PROPOS DU SYSTÈME");
                
                printf("\n");
                setColor(14);
                printf("╔══════════════════════════════════════════════════════════════════════╗\n");
                printf("║                    ENSAH MANAGEMENT SYSTEM v2.0                      ║\n");
                printf("╚══════════════════════════════════════════════════════════════════════╝\n");
                resetColor();
                
                printf("\n══════════════════════ INFORMATIONS SYSTÈME ═══════════════════════\n\n");
        
                printf("  📅 Date de publication : Décembre 2026\n");
                printf("  👥 Développeur : Imane Megouar\n");
                printf("  📧 Contact : megouarimane@etu.uae.ac.ma\n");
                printf("  📞 Téléphone : +212 539 98 76 54\n");
                printf("  🌐 Site Web : www.ensah.ma\n");
                
                printf("\n══════════════════════ FONCTIONNALITÉS ═══════════════════════\n\n");
                
                printf("  ✅ Gestion complète des étudiants\n");
                printf("  ✅ Système de demandes en ligne\n");
                printf("  ✅ Interface professionnelle\n");
                printf("  ✅ Statistiques avancées\n");
                printf("  ✅ Sécurité renforcée\n");
                printf("  ✅ Rapports automatisés\n");
                
                printf("\n══════════════════════ COPYRIGHT ═══════════════════════\n\n");
                
                printf("  © 2025 École Nationale des Sciences Appliquées d'Al Hoceima\n");
                printf("  Tous droits réservés\n");
                
                printf("\n══════════════════════════════════════════════════════════════════════════════\n");
                printf("\nAppuyez sur ENTREE pour continuer...");
                getchar();
                break;
            case 4:
                printSuccess("👋 Merci d'avoir utilisé notre système");
                SLEEP(1000);
                exit(0);
            default:
                printError("❌ Choix invalide");
                SLEEP(1000);
        }
    } while(choice != 4);
}

// ==================== MAIN ====================

int main() {
    #ifdef _WIN32
    system("chcp 65001 > nul");
    system("title ENSAH Management System v2.0 Professional");
    system("mode con: cols=80 lines=40");
    #endif
    
    srand(time(NULL));
    
    // Initialiser les données
    initializeData();
    
    // Écran de démarrage
    printLogo();
    printf("\n");
    printLoading("Initialisation du système");
    printSuccess("✅ Système initialisé avec succès");
    printf("  ⏰ Heure système : %s\n", getCurrentTime());
    printf("  📅 Date système : %s\n", getCurrentDate());
    SLEEP(1500);
    
    // Lancer le menu principal
    mainMenu();
    
    return 0;
}