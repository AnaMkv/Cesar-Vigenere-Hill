#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int determinant(int cle[2][2]) {
    return (cle[0][0] * cle[1][1] - cle[0][1] * cle[1][0]) % 26;
}

void inverseMatrice(int cle[2][2], int inverse[2][2]) {
    int det = determinant(cle);
    if (det < 0) det += 26;
    int detInverse = -1;
    for (int i = 0; i < 26; i++)
        if ((det * i) % 26 == 1) {
            detInverse = i;
            break;
        }
    if (detInverse == -1) {
        printf("Erreur: la matrice n'a pas d'inverse modulaire.\n");
        return;
    }
    inverse[0][0] = (cle[1][1] * detInverse) % 26;
    inverse[0][1] = (-cle[0][1] * detInverse + 26) % 26;
    inverse[1][0] = (-cle[1][0] * detInverse + 26) % 26;
    inverse[1][1] = (cle[0][0] * detInverse) % 26;
}

void chiffreHill(char* texte, int cle[2][2], int chiffrer) {
    int lenTexte = strlen(texte);
    if (lenTexte % 2 != 0) {
        strcat(texte, "X");
        lenTexte++;
    }
    int matrice[2][2];
    if (!chiffrer)
        inverseMatrice(cle, matrice);
    else
        memcpy(matrice, cle, sizeof(matrice));
    printf("%s : ", chiffrer ? "Texte chiffré" : "Texte déchiffré");
    for (int i = 0; i < lenTexte; i += 2) {
        int x1 = toupper(texte[i]) - 'A';
        int x2 = toupper(texte[i + 1]) - 'A';
        int y1 = (matrice[0][0] * x1 + matrice[0][1] * x2) % 26;
        int y2 = (matrice[1][0] * x1 + matrice[1][1] * x2) % 26;
        printf("%c%c", y1 + 'A', y2 + 'A');
    }
    printf("\n");
}

void chiffrecesar(char* mot, int cle, const int chiffrer) {
    if (!mot) return;
    if (!chiffrer)
        cle = -cle;
    for (int i = 0; mot[i] != '\0'; i++) {
        if (isalpha(mot[i])) {
            char base = isupper(mot[i]) ? 'A' : 'a';
            mot[i] = (mot[i] - base + cle + 26) % 26 + base;
        }
    }
    printf("%s\n", mot);
}

void chiffreVigenere(char* texte, const char* cle, int chiffrer) {
    int lenTexte = strlen(texte);
    int lenCle = strlen(cle);
    if (lenCle == 0) return;
    for (int i = 0, j = 0; i < lenTexte; i++) {
        if (isalpha(texte[i])) {
            char base = isupper(texte[i]) ? 'A' : 'a';
            char baseCle = isupper(cle[j % lenCle]) ? 'A' : 'a';
            int decalage = cle[j % lenCle] - baseCle;
            if (!chiffrer) {
                decalage = -decalage;
            }
            texte[i] = (texte[i] - base + decalage + 26) % 26 + base;
            j++;
        }
    }
    printf("%s\n", texte);
}

int main(void) {
    while (1) {
        printf("Choisissez une méthode ((C)esar/(V)igenere/(H)ill) : \n");
        char methode[20];
        scanf("%s", methode);
        for (int i = 0; i < strlen(methode); i++)
            methode[i] = (char)toupper(methode[i]);
        int cesar;
        if (strcmp(methode, "VIGENERE") == 0 || strcmp(methode, "V") == 0)
            cesar = 0;
        else if (strcmp(methode, "CESAR") == 0 || strcmp(methode, "C") == 0)
            cesar = 1;
        else if (strcmp(methode, "HILL") == 0 || strcmp(methode, "H") == 0)
            cesar = 2;
        else if (strcmp(methode, "EXIT") == 0)
            execl("/Users/ana/Documents/Dev/C:CPP/Launcher/cmake-build-debug/Launcher", "Launcher", "noreset", NULL);
        else
            return 0;
        printf("Saisissez le mot à (dé)chiffrer : ");
        char mot[100];
        scanf("%s", mot);
        for (int i = 0; i < strlen(mot); i++)
            mot[i] = (char)toupper(mot[i]);
        if (cesar == 1) {
            printf("Voulez vous chiffrer (1) ou déchiffrer (0) : ");
            int chiffrer;
            scanf("%d", &chiffrer);
            printf("Saisissez votre clé : ");
            int clé;
            scanf("%d", &clé);
            chiffrecesar(mot, clé, chiffrer);
        }
        else if (!cesar){
            printf("Voulez vous chiffrer (1) ou déchiffrer (0) : ");
            int chiffrer;
            scanf("%d", &chiffrer);
            printf("Saisissez votre clé : ");
            char cle[100];
            scanf("%s", cle);
            for (int i = 0; i < strlen(cle); i++)
                cle[i] = (char)toupper(cle[i]);
            chiffreVigenere(mot, cle, chiffrer);
        }
        else if (cesar == 2) {
            printf("Voulez vous chiffrer (1) ou déchiffrer (0) : ");
            int chiffrer;
            scanf("%d", &chiffrer);
            int cle[2][2];
            printf("Saisissez votre clé :\n");
            scanf("%d %d", &cle[0][0], &cle[0][1]);
            scanf("%d %d", &cle[1][0], &cle[1][1]);
            chiffreHill(mot, cle, chiffrer);
        }
        fflush(stdin);
    }
}
