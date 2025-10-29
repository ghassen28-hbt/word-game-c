#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>//pour les fontions de temps
#include <conio.h>// bibliotheque pour choisire les option avec le curseure
#include <windows.h>
int test(char mot[], char caractere[]) {
    int i = 0;
    int j, trouve = 0, find;
    while (i <= strlen(mot) - 1 && trouve == 0) {
        find = 1;
        j = 0; // Corrected: Start from 0
        while (j <= strlen(caractere) - 1 && find == 1) { // Corrected: Start from 0
            if (mot[i] == caractere[j]) {
                find = 0;
            }
            j++;
        }
        if (j > strlen(caractere) - 1) { // Corrected: Check against the correct index
            trouve = 1;
        }
        i++;
    }
    return trouve;
}
int mot_possible(char caractere[], char mat_mots[336532][30], char combinaison[1000][100], int l) {
    l = 0;
    int lenCaractere = strlen(caractere); // Calculate the length once
    for (int i = 0; i < 336532; i++) {
        if (test(mat_mots[i], caractere) == 0) {
            // Copy characters to combinaison
           int compt = 0;
            while (mat_mots[i][compt] != '\0' && compt < 99) {
                combinaison[l][compt] = mat_mots[i][compt];
                compt++;
            }
            combinaison[l][compt] = '\0';  // Add null terminator to the end of the word
            l++;
        }
    }
    return l;
}
int recherche_2(char c, char caractere[], int t) {
    int i = 0;
    int valid = 0;
    c = toupper(c);
    while (i < t && valid == 0) {  // Corrected: Start from 0
        if (c == caractere[i]) {
            valid = 1;
        } else {
            i++;
        }
    }
    return valid;
}

// Fonction de recherche de caractères dans un mot
int recherche_car(char mot[], char caractere[], int t) {
    int longueur = strlen(mot);
    int i = 0; // Pour parcourir la chaîne mot
    int valid = 1;

    while (i < longueur && valid == 1) {
        if (recherche_2(mot[i], caractere,t) == 0) {
            valid = 0;
        } else {
            i++;
        }
    }

    return i >= longueur; // Renvoie vrai si tous les caractères ont été trouvés, sinon faux
}

int estDejaUtilise(char c, char utilisations[], int nbUtilisations) {
    for (int i = 0; i < nbUtilisations; i++) {
        if (c == utilisations[i]) {
            return 1; // caractère déjà utilisé
        }
    }
    return 0; // caractère non utilisé
}
void transform(char ligne[]){
    for(int i=0;i<=strlen(ligne)-1;i++){
       if(ligne[i]!='-' && ligne[i]!='à' && ligne[i]!='â' &&ligne[i]!='ä' && ligne[i]!='é' &&ligne[i]!='è' && ligne[i]!='ê' && ligne[i]!='ë' &&ligne[i]!='î' &&ligne[i]!='ï' &&ligne[i]!='ô' && ligne[i]!='ö' && ligne[i]!='û' && ligne[i]!='ù' && ligne[i]!='ü' && ligne[i]!='ÿ' && ligne[i]!='ç'){
            ligne[i]=toupper(ligne[i]);
        }
        if(ligne[i]=='à' || ligne[i]=='â' || ligne[i]=='ä'){
            ligne[i]='A';
        }
        else{
            if(ligne[i]=='é' || ligne[i]=='è' || ligne[i]=='ê' || ligne[i]=='ë'){
                ligne[i]='E';
            }
            else{
                if(ligne[i]=='î' || ligne[i]=='ï' ){
                    ligne[i]='I';
                }

                else{
                    if(ligne[i]=='ô' || ligne[i]=='ö'){
                        ligne[i]='O';
                    }
                    else{
                       if(ligne[i]=='ù' || ligne[i]=='û' || ligne[i]=='ü'){
                           ligne[i]='U';
                       }
                        else{
                            if(ligne[i]=='ÿ'){
                                ligne[i]='Y';
                            }
                            else{
                                if(ligne[i]=='ç'){
                                   ligne[i]='C';
                                }
                            }
                        }
                    }

                }
            }
        }
    }
}
void remplissage_fichier_mat(char mat[336532][30]) {
    char ligne[30];
    int k = 0;
    FILE *f = fopen("dictionnaire.txt", "r");
    while (fgets(ligne, 30, f) != NULL){
        ligne[strcspn(ligne, "\r\n")] = '\0';  // Remove newline characters
        transform(ligne);
        for (int i = 0; i < strlen(ligne); i++) {
            mat[k][i] = ligne[i];
       }
        mat[k][strlen(ligne)] = '\0';  // Add null terminator to the end of the word
        k++;
    }
    fclose(f);

}
/*int option_de_jeu(int choix) { // choisir le choix
    printf("1-jouer a un \n");
    printf("2-jouer a un sous une contrainte du temps\n");
    printf("3-jouer a deux \n");
    printf("0-quitter\n");
    do {
        printf("\t\t\t\t\t\tVotre choix =");
        scanf("%i", &choix);
        if(choix != 1 && choix != 2 && choix != 3 && choix != 0){
            system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
            printf("\t\t\t\t\t\t \033[31m votre choix est errone \033[m\n");
        }
        //system("cls");//pour effacer le contenu précédent de la fenêtre
    } while (choix != 1 && choix != 2 && choix != 3 && choix != 0);  // cette boucle pour réécrire le choix si le joueur donne un choix invalide
    printf("\n");
    return choix;
}*/
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
int option_de_jeu() {
    int choix = 1;
    int keyPressed;

    do {
        system("cls");
        printf("\t 1-jouer a un\n");
        printf("\t 2-jouer a un sous une contrainte du temps\n");
        printf("\t 3-jouer a deux\n");
        printf("\t 0-quitter\n");

        gotoxy(0, choix - 1); // Positionner le curseur à côté de l'option actuelle
        printf("\033[31m ---> \033[0m  "); // Curseur

        keyPressed = getch();

        switch (keyPressed) {
            case 72:
                choix = (choix - 1) < 1 ? 3 : choix - 1;
                break;
            case 80:
                choix = (choix + 1) > 3 ? 0 : choix + 1;
                break;
        }

    } while (keyPressed != 13); // Touche "Entrée" pour valider le choix

    return choix;
}

char genererConsonne2() {
    srand(time(NULL));
    char consonnes[] = "BCDFGHJKLMNPQRSTVWXZ";
    char c;
    c = consonnes[rand() % (sizeof(consonnes) -1)];
    return c;
}

char genererVoyelle2() {
    srand(time(NULL));
    char voyelles[] = "AEIOUY";
    char v;
    v = voyelles[rand() % (sizeof(voyelles) - 1)];
    return v;
}

void affichage_car(char caractere[], int t) {
    for (int i = 0; i < t; i++) {
        printf("\t\033[35m %c \033[0m\ ", caractere[i]);
    }  // fin affichage
    printf("\n");
}
int recherche_plus_long(char combinaison [1000][100],int l){
    int longeur=0;
    for(int i=0;i<l;i++){
        if(strlen(combinaison[i])>longeur){
            longeur=strlen(combinaison[i]);
        }
    }
    return longeur;
}

int recherche_mot(char mot[],char combinaison[1000][100],int l){
    char ligne;
    int valid=0;
    for(int i=0;i<strlen(mot);i++){
        mot[i]=toupper(mot[i]);
    }
    for(int i=0;i<l;i++){
        if(strcmp(mot,combinaison[i])==0){
          valid=1;
        }
    }
    return valid;

}
void choix1(char mat_mots[336532][30]) {  // procédure n°1 pour l'option 1
    int i, t;
    int valide = 0;
    char car;  // le caractère v/c
    do {
        printf("tapez la taille (7/8/9) du mot le plus long a retrouver=");
        scanf("%i", &t);
        if (t == 7 || t == 8 || t == 9) {
            valide = 1;  // le choix est correct
        } else {
            printf("\033[31m\t\t\t\t la taille que vous avez saisie est errone \033[0m \n");
            system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
        }
    } while (!valide);  // -------------------- une boucle pour écrire seulement les valeurs 7/8/9
    // -------------------------------------------------------------------------------------------------------
    printf("\033[36m\t\t\t\t maintenant choisir le type de caractère consonne ou voyelle \033[0m \n");
    char caractere[t + 1];  // Correction ici : ajouter 1 à la taille
    char utilisations[20]; // Vous pouvez ajuster la taille en fonction de vos besoins
    srand(time(NULL));
    for (i = 1; i<=t; i++) {
            char random_car;
            char car;  // le caractère v/c
            int valid = 0;
            do {
                printf("caractere %i consonne(c/C) ou voyelle (v/V)=",i);  // Correction ici : ajouter 1 à l'indice
                scanf(" %c", &car);  // on peut mettre un espace pour que le programme ne compte pas l'entrée comme un caractère ou on peut utiliser le getchar() c'est comme ça
                getchar();
                fflush(stdin);  // vider la mémoire temporaire (cache)
                car = toupper(car);  // pour transformer car en majuscule
                if (car == 'C') {  // si le choix est c (consonne), cette boucle va générer les consonnes aléatoirement et les stocker dans un tableau de caractères
                    valid = 1;
                    random_car = genererConsonne2();
                } else if (car == 'V') {  // si le choix est v (voyelle), cette boucle va générer les voyelles aléatoirement et les stocker dans un tableau de caractères
                    valid = 1;
                    random_car = genererVoyelle2();
                } else {  // si le joueur ne choisit ni c ni v
                    system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
                    printf("\033[31m\t\t\t\t Il faut entrer 'C' pour les consonnes et 'V' pour les voyelles \033[0m \n");
                }
            } while (!valid);  // fin du test
            caractere[i - 1] = random_car;
        }
    caractere[t] = '\0';
    //system("cls");
    printf("VOILA LES CARACTERES QUE VOUS ALLEZ UTILISER \t\n");
    affichage_car(caractere, t);
    //------------------------------------------------------------------------------------------------------------------------------
    int l;
    char combinaison[1000][100]; // Assurez-vous que la taille est suffisamment grande
    l=mot_possible(caractere, mat_mots, combinaison,l);
    int longeur;
    longeur=recherche_plus_long(combinaison,l);
    for (int i = 0; i < l; i++) {
            printf("%s\n",combinaison[i]);
    }
    //---------------------------------------------------------------------------------------------------------------------------------
    //---------------------------------------------------------------------------------------------
    int score=0;
    int j=1;
    int find=0;
    char mot [30];
    char mot_ecrit[30][30];
    while(j<=t && find==0){
        printf(" donner le %i mot =\t",j);
        scanf("%s",mot);
        mot[strlen(mot)]='\0';
        strcpy(mot_ecrit[j],mot);
        if (recherche_car(mot, caractere, t)==0){
            printf(" \t\t\t\t  \033[31m vous avez utilise un caractere non donne \033[0m \n");
            system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
         }
         else{
             if(recherche_mot(mot,combinaison,l)==0){printf("\t\t\t\t\033[31m la mot saisi n'existe pas dans le dictionaire francai \033[0m \n");}
             else{
                 if(strlen(mot)==longeur){
                        printf("\t\t\t\t\033[35m bravo vous avez trouver la mot plus long \n \033[0m");score=strlen(mot);find=1;
                 }
                 else{
                        if(strlen(mot)<longeur){
                                printf("\t\t\t\t\033[32m la mot est correcte mais n'est pas la plus long \n\033[0m");
                                if(strlen(mot)>score){
                                    score=strlen(mot);
                                }

                        }

                 }
             }
         }
         j++;

    }
    printf(" \033[35m 'les mots ecrit par le joueur': \033[0m   \n");
    for (int k = 0; k < j; k++) {
            if(recherche_mot(mot_ecrit[k],combinaison,l)==1){
                printf("%s (%i) \n",mot_ecrit[k], strlen(mot_ecrit[k]));
            }
    }

//--------------------------------------------------------------------------------------------------------------------------------------
    printf(" \t\t voici votre score \033[31m %i\033[0m \n",score);
    int op;// le choix de 1 ou 2
    printf("1-afficher la ou les mots plus long \n");
    printf("2-afficher tous les mots possibles \n");
   do{
        printf("\t\t votre choix est = ");
        scanf("%i",&op);
        if(op!=1 && op!=2){
            printf("\033[34m \t\t votre choix est invalide il faut choisire 1 ou 2 \033[0m  \n ");
            system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
        }
    }while(op!=1 && op!=2);
    if(op==1){
        printf("\033[31mla mot plus long de taille \033[0m  \t \033[33m %i \033[0m  \n",longeur);
        for(int i=0;i<l;i++){
            if(strlen(combinaison[i])==longeur){
                printf("%s\n",combinaison[i]);
            }
        }
    }
    else{
        for (int i = 0; i < l; i++) {
            printf("%s\n",combinaison[i]);
    }
    }
    system("pause");
}

void choix2(char mat_mots[336532][30]){
    int i, t;
    int valide = 0;
    char car;  // le caractère v/c
    do {
        printf("tapez la taille (7/8/9) du mot le plus long a retrouver=");
        scanf("%i", &t);
        if (t == 7 || t == 8 || t == 9) {
            valide = 1;  // le choix est correct
        } else {
            printf("\033[31m\t\t\t\t la taille que vous avez saisie est errone \033[0m \n");
            system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
        }
    } while (!valide);  // -------------------- une boucle pour écrire seulement les valeurs 7/8/9
    // -------------------------------------------------------------------------------------------------------
    printf("\033[36m\t\t\t\t maintenant choisir le type de caractère consonne ou voyelle \033[0m \n");
    char caractere[t + 1];
    char utilisations[20];
    srand(time(NULL));
    for (i = 1; i<=t; i++) {
            char random_car;
            char car;  // le caractère v/c
            int valid = 0;
            do {
                printf("caractere %i consonne(c/C) ou voyelle (v/V)=",i);  // Correction ici : ajouter 1 à l'indice
                scanf(" %c", &car);  // on peut mettre un espace pour que le programme ne compte pas l'entrée comme un caractère ou on peut utiliser le getchar() c'est comme ça
                getchar();
                fflush(stdin);  // vider la mémoire temporaire (cache)
                car = toupper(car);  // pour transformer car en majuscule
                if (car == 'C') {  // si le choix est c (consonne), cette boucle va générer les consonnes aléatoirement et les stocker dans un tableau de caractères
                    valid = 1;
                    random_car = genererConsonne2();
                } else if (car == 'V') {  // si le choix est v (voyelle), cette boucle va générer les voyelles aléatoirement et les stocker dans un tableau de caractères
                    valid = 1;
                    random_car = genererVoyelle2();
                } else {  // si le joueur ne choisit ni c ni v
                    printf("\033[31m\t\t\t\t Il faut entrer 'C' pour les consonnes et 'V' pour les voyelles \033[0m \n");
                    system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
                }
            } while (!valid);  // fin du test
            caractere[i - 1] = random_car;
        }
    //----------------------------------------------------------------------------------------------
    caractere[t] = '\0';
    system("cls");
    printf("VOILA LES CARACTERES QUE VOUS ALLEZ UTILISER \t\n");
    affichage_car(caractere, t);
    int l;
    char combinaison[1000][100];
    l=mot_possible(caractere, mat_mots, combinaison,l);
    int longeur;
    longeur=recherche_plus_long(combinaison,l);
    for (int i = 0; i < l; i++) {
            printf("%s\n",combinaison[i]);
    }
    //---------------------------------------------------------------------------------------------------------------------------------
    //---------------------------------------------------------------------------------------------
    float temps,temps_totale=0;
    //clock_t debut,fin;
    time_t debut, fin;
    int score=0;
    int j=1;
    int find=0;
    char mot [30];
    char mot_ecrit[30][30];
    float temps_de_jeu=t*t;
    while(j<=t && find==0 && temps_totale<=temps_de_jeu){
        //debut=clock();
        time(&debut);
        printf(" donner le %i mot =\t",j);
        scanf("%s",mot);
        //fin=clock ();
        time(&fin);
        mot[strlen(mot)]='\0';
        strcpy(mot_ecrit[j],mot);
        //temps=(float)fin-debut;
        temps= difftime(fin, debut);
        temps_totale=temps_totale+temps;
        if (recherche_car(mot, caractere, t)==0){
            printf(" \t\t\t\t  \033[31m vous avez utilise un caractere non donne \033[0m \n");
            //printf("\t\t\t\t\le %i mot est ecrit dans %3f \n",j,temps/CLOCKS_PER_SEC);
            printf("\t\t\t\t\le %i mot est ecrit dans %3f \n", j, temps);

         }
         else{
             if(recherche_mot(mot,combinaison,l)==0){
                    printf("\t\t\t\t\033[31m la mot saisi n'existe pasdans le dictionaire francai \033[0m \n");
                    //printf("\t\t\t\t\le %i mot est ecrit dans %3f \n",j,temps/CLOCKS_PER_SEC);
                    printf("\t\t\t\t\le %i mot est ecrit dans %3f \n", j, temps);
                    if(temps>t){
                       printf("\t\t\t\t\033[31m   vous aves depasser le temps de la tenttaives %i s \033[0m \n",t);
                       score=0;
                    }

             }
             else{
                 if(strlen(mot)==longeur){
                        printf("\t\t\t\t\033[35m bravo vous avez trouver la mot plus long \n \033[0m");
                       // printf("\t\t\t\t\le %i mot est ecrit dans %3f \n",j,temps/CLOCKS_PER_SEC);
                       printf("\t\t\t\t\le %i mot est ecrit dans %3f \n", j, temps);
                       score=strlen(mot);find=1;
                 }
                    if(temps>t){
                            printf("\t\t\t\t\033[31m   vous aves depasser le temps de la tettaives %i s \033[0m \n",t);
                            score=0;
                            find=0;
                    }

                 else{
                        if(strlen(mot)<longeur){
                                printf("\t\t\t\t\033[32m la mot est correcte mais n'est pas la plus long \n\033[0m");
                                //printf("\t\t\t\t\le %i mot est ecrit dans %3f \n",j,temps/CLOCKS_PER_SEC);
                                printf("\t\t\t\t\le %i mot est ecrit dans %3f \n", j, temps);

                                if(strlen(mot)>score && temps<=t){
                                    score=strlen(mot);
                                }
                                if(temps>t){
                                        printf("\t\t\t\t\033[31m   vous aves depasser le temps de la tettaives %i s \033[0m \n",t);
                                        score=0;
                                }

                        }

                 }
             }
         }
         if(temps_totale>temps_de_jeu){
            printf("----------------------------------------------\033[31m lose \033[0m ---------------------------------------");
            printf(" \t\t\t\t\033[31m  vous avez perdu le jeu car vous avez deppaser le temps totale de jeu %i s \033[0m \n",t*t);
            score=0;
         }
         j++;
    }
    printf(" \033[35m 'les mots ecrit par le joueur': \033[0m   \n");
    for (int k = 0; k < j; k++) {
            if(recherche_mot(mot_ecrit[k],combinaison,l)==1){
                printf("%s (%i) \n",mot_ecrit[k], strlen(mot_ecrit[k]));
            }
    }
//--------------------------------------------------------------------------------------------------------------------------------------
    printf(" \t\t voici votre score \033[31m %i\033[0m \n",score);
    int op;// le choix de 1 ou 2
    printf("1-afficher la ou les mots plus long \n");
    printf("2-afficher tous les mots possibles \n");
   do{
        printf("\t\t votre choix est = ");
        scanf("%i",&op);
    }while(op!=1 && op!=2);
    if(op==1){
        printf("\033[31mla mot plus long de taille \033[0m  \t \033[33m %i \033[0m  \n",longeur);
        for(int i=0;i<l;i++){
            if(strlen(combinaison[i])==longeur){
                printf("%s\n",combinaison[i]);
            }
        }
    }
    else{
        for (int i = 0; i < l; i++) {
            printf("%s\n",combinaison[i]);
    }
    }
    system("pause");




}


void obtenirMot(int numeroJoueur, char mot[],int j) {
    printf("Joueur %d, donnez votre %i eme mot : ", numeroJoueur,j);
    scanf("%s", mot);
}

int identique( char matrice[30][30],char mot[30], int k) {
    int valid = 0;
    int i = 0;
    for(int i=0;i<=strlen(mot);i++){
        mot[i]=toupper(mot[i]);
    }
    while (valid == 0 && k > i) {
        if (strcmp(matrice[i], mot) == 0) {
            valid = 1;
        }
        i++;
    }
    return valid;
}

void choix3(char mat_mots[336532][30]){
    char continu;
    int manche=1;
    int score_j1[50],score_j2[50];

   do{
        printf("--------------------------------------------------MANCHE°%i---------------------------------------------",manche);
        int i, t;
        int valide = 0;
        char car;  // le caractère v/c
        do {
            printf("\n");
            printf(" \033[32m ! le taille doit etre entre 2 et 26 et paire ! \n\033[0m");
            printf("tapez la taille  du mot le plus long a retrouver =");
            scanf("%d",&t);
            if (t>1 && t<=26 && t%2==0 ) {
                valide = 1;  // le choix est correct
            } else {
                printf("\033[31m\t\t\t\t la taille que vous avez saisie est errone \033[0m \n");
                system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
            }
        } while (!valide);  // -------------------- une boucle pour écrire seulement les valeurs 7/8/9
    // -------------------------------------------------------------------------------------------------------
        printf("\n");
        printf("\033[36m\t\t\t\t maintenant choisir le type de caractère consonne ou voyelle \033[0m \n");
        char caractere[t + 1];  // Correction ici : ajouter 1 à la taille
        //char utilisations[t+1]; // Vous pouvez ajuster la taille en fonction de vos besoins
        srand(time(NULL));
        for (i = 1; i<=t; i++) {
            char random_car;
            char car;  // le caractère v/c
            int valid = 0;
            do {
                printf("caractere %i consonne(c/C) ou voyelle (v/V)=",i);  // Correction ici : ajouter 1 à l'indice
                scanf(" %c", &car);  // on peut mettre un espace pour que le programme ne compte pas l'entrée comme un caractère ou on peut utiliser le getchar() c'est comme ça
                getchar();
                fflush(stdin);  // vider la mémoire temporaire (cache)
                car = toupper(car);  // pour transformer car en majuscule
                if (car == 'C') {  // si le choix est c (consonne), cette boucle va générer les consonnes aléatoirement et les stocker dans un tableau de caractères
                    valid = 1;
                    random_car = genererConsonne2();
                } else if (car == 'V') {  // si le choix est v (voyelle), cette boucle va générer les voyelles aléatoirement et les stocker dans un tableau de caractères
                    valid = 1;
                    random_car = genererVoyelle2();
                } else {  // si le joueur ne choisit ni c ni v
                    printf("\033[31m\t\t\t\t Il faut entrer 'C' pour les consonnes et 'V' pour les voyelles \033[0m \n");
                    system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
                }
            } while (!valid);  // fin du test
            caractere[i - 1] = random_car;
        }
        caractere[t] = '\0';
        system("cls");
        printf("--------------------------------------------------MANCHE°%i---------------------------------------------\n",manche);
        printf("VOILA LES CARACTERES QUE VOUS ALLEZ UTILISER \t\n");
        affichage_car(caractere, t);
    //------------------------------------------------------------------------------------------------------------------------------
        int l;
        static char combinaison[10000][100]; // Assurez-vous que la taille est suffisamment grande
        l=mot_possible(caractere, mat_mots, combinaison,l);
        int longeur;
        longeur=recherche_plus_long(combinaison,l);
        for (int i = 0; i < l; i++) {
                printf("%s\n",combinaison[i]);
        }
        int find=0;
        int score1=0,score2=0;
        char mot1[30],mot2[30];
        char mot_ecrit[30][30];

        int j=1;
        int k=0;
        while( j<=t/2 && find==0){
            if (manche % 2 == 1) {
                obtenirMot(1, mot1,j);
                mot1[strlen(mot1)]='\0';
                if(identique(mot_ecrit,mot1,k)==1){
                    printf(" \t\t\t  \033[31m  cette mot est deja ecrit \033[0m \n ");
                    system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
                }
                else{
                    if (recherche_car(mot1, caractere, t)==0){
                        printf(" \t\t\t\t  \033[31m vous avez utilise un caractere non donne \033[0m \n");
                    }
                    else{
                        if(recherche_mot(mot1,combinaison,l)==0){printf("\t\t\t\t\033[31m la mot saisi n'existe pasdans le dictionaire francai \033[0m \n");}
                        else{
                            if(strlen(mot1)==longeur){printf("\t\t\t\t\033[35m bravo vous avez trouver la mot plus long \n \033[0m");score1=strlen(mot1);find=1;}
                            else{
                                if(strlen(mot1)<longeur){
                                    printf("\t\t\t\t\033[32m la mot est correcte mais n'est pas la plus long \n\033[0m");
                                }
                                if(strlen(mot1)>score1){
                                        score1=strlen(mot1);
                                }
                            }

                        }
                    }
                }
                for(int i=0;mot1[i]!='\0';i++){
                    mot_ecrit[k][i]=mot1[i];
                }mot_ecrit[k][strlen(mot1)] = '\0';k++;
                score_j1[manche]=score1;
//---------------------------------------------------------------------------------------------------------------
                printf("\n");
                if (find==0) {obtenirMot(2, mot2,j);
                mot2[strlen(mot2)]='\0';
                if(identique(mot_ecrit,mot2,k)==1){
                    printf(" \t\t\t  \033[31m  cette mot est deja ecrit \033[0m \n ");
                    system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
                }
                else{
                    if (recherche_car(mot2, caractere, t)==0){
                        printf(" \t\t\t\t  \033[31m vous avez utilise un caractere non donne \033[0m \n");
                    }
                    else{
                        if(recherche_mot(mot2,combinaison,l)==0){printf("\t\t\t\t\033[31m la mot saisi n'existe pasdans le dictionaire francai \033[0m \n");}
                        else{
                            if(strlen(mot2)==longeur){printf("\t\t\t\t\033[35m bravo vous avez trouver la mot plus long \n \033[0m");score2=strlen(mot2);find=1;}
                            else{
                                if(strlen(mot2)<longeur){
                                    printf("\t\t\t\t\033[32m la mot est correcte mais n'est pas la plus long \n\033[0m");
                                }
                                if(strlen(mot2)>score2){
                                    score2=strlen(mot2);
                                }


                            }

                        }
                    }

                }
                for(int i=0;mot2[i]!='\0';i++){
                    mot_ecrit[k][i]=mot2[i];
                }mot_ecrit[k][strlen(mot2)] = '\0';k++;
                score_j2[manche]=score2;
                j++;

                }
            }//--------------------------------------------------------------------------

             else {
                obtenirMot(2, mot2,j);
                mot2[strlen(mot2)]='\0';
                if(identique(mot_ecrit,mot2,k)==1){
                    printf(" \t\t\t  \033[31m  cette mot est deja ecrit \033[0m \n ");
                    system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
                }
                else{

                    if (recherche_car(mot2, caractere, t)==0){
                        printf(" \t\t\t\t  \033[31m vous avez utilise un caractere non donne \033[0m \n");
                    }
                    else{
                        if(recherche_mot(mot2,combinaison,l)==0){printf("\t\t\t\t\033[31m la mot saisi n'existe pasdans le dictionaire francai \033[0m \n");}
                        else{
                            if(strlen(mot2)==longeur){printf("\t\t\t\t\033[35m bravo vous avez trouver la mot plus long \n \033[0m");score2=strlen(mot2);find=1;}
                            else{
                                if(strlen(mot2)<longeur){
                                    printf("\t\t\t\t\033[32m la mot est correcte mais n'est pas la plus long \n\033[0m");
                                }
                                if(strlen(mot2)>score2){
                                        score2=strlen(mot2);
                                    }

                            }

                        }
                    }
                }
                for(int i=0;mot2[i]!='\0';i++){
                    mot_ecrit[k][i]=mot2[i];
                }mot_ecrit[k][strlen(mot2)] = '\0';k++;

                score_j2[manche]=score2;
//---------------------------------------------------------------------

                printf("\n");
                if (find==0) {obtenirMot(1, mot1,j);
                mot1[strlen(mot1)]='\0';
                if(identique(mot_ecrit,mot1,k)==1){
                    printf(" \t\t\t  \033[31m  cette mot est deja ecrit \033[0m \n ");
                    system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
                }
                else{
                    if (recherche_car(mot1, caractere, t)==0){
                        printf(" \t\t\t\t  \033[31m vous avez utilise un caractere non donne \033[0m \n");
                    }
                    else{
                        if(recherche_mot(mot1,combinaison,l)==0){printf("\t\t\t\t\033[31m la mot saisi n'existe pasdans le dictionaire francai \033[0m \n");}
                        else{
                            if(strlen(mot1)==longeur){printf("\t\t\t\t\033[35m bravo vous avez trouver la mot plus long \n \033[0m");score1=strlen(mot1);find=1;}
                            else{
                                if(strlen(mot1)<longeur){
                                    printf("\t\t\t\t\033[32m la mot est correcte mais n'est pas la plus long \n\033[0m");
                                }
                                if(strlen(mot1)>score1){
                                        score1=strlen(mot1);
                                }

                            }

                        }

                    }


                }
                 for(int i=0;mot1[i]!='\0';i++){
                    mot_ecrit[k][i]=mot1[i];
                }mot_ecrit[k][strlen(mot1)] = '\0';k++;
                score_j1[manche]=score1;
                j++;
            }

        }
        }
        //--------------------------------------------------------------------------------------------------------------
        if(score1>score2){
            printf("\033[31m le jouer 1 a gangne le manche n° %i \033[0m \n",manche);
        }
        else{
            if(score1==score2){
                printf("\033[31m meme score   dnas le manche n° %i \033[0m \n",manche);
            }
            else{
              printf("\033[31m le jouer 2 a gangne le manche n° %i \033[0m \n",manche);
            }


        }
        printf("le score de joueur 1:%i\n",score1);
        printf("le score de joueur 2:%i\n",score2);

        //------------------------------------------------------------------------------------------------------------------
        printf("1-afficher la ou les mots plus long \n");
        printf("2-afficher tous les mots possibles \n");
        int op;
        do{
            printf("\t\t votre choix est = ");
            scanf("%i",&op);
        }while(op!=1 && op!=2);
        if(op==1){
            printf("\033[31m la mot plus long de taille \033[0m  \t \033[33m %i \033[0m  \n",longeur);
            for(int i=0;i<l;i++){
                    if(strlen(combinaison[i])==longeur){
                        printf("%s\n",combinaison[i]);
                    }
            }
        }
        else{
            for (int i = 0; i < l; i++) {
                printf("%s\n",combinaison[i]);
            }
        }



        //---------------------------------------------------------------------------------------------------------------
        printf("\n");
        int validation=0;
        do {
            printf("voulez vous continuez \033[32m tapes 'O' si oui sinon tapez 'N' \033[0m");
            scanf(" %c",&continu);//on peut mettre l'espace pour ne contabilise pas l'entrer comme un caractere ou getchar()
            if (toupper(continu)=='O' || toupper(continu)=='N') {
                validation = 1;  // le choix est correct
            } else {
                printf("\033[31m\t\t\t\t vous devez tapez 'O' ou 'N' \033[0m \n");
                system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\mplay32.wav').PlaySync();");
            }
        } while (!validation);
        manche++;
   }while(toupper(continu)=='O');
    system("cls");
   int score_tot1=0,score_tot2=0;
   printf("les scores de jouer 1 et 2\n");
   printf("\n");
   printf("\033[31m \t\t\t\t\t J1 \t J2 \033[0m \n");
   printf("|-------------------------------------------------------|\n");
   for(int i=1;i<manche;i++){
    printf(" \033[31m le score de manche n %i \033[0m \t\t %i \t %i\n",i,score_j1[i],score_j2[i]);
    score_tot1=score_tot1+score_j1[i];
    score_tot2=score_tot2+score_j2[i];
    printf("|-----------------------------------------------------|\n");
   }
   printf("\n\n");
   if (score_tot1 > score_tot2) {
        printf(" \t\t\t\t \033[32m le joueur 1 a gagne le jeu avec score = \033[0m%i \n", score_tot1);
    } else if (score_tot1 == score_tot2) {
        printf(" \t\t\t\t \033[32m les deux joueurs ont le même score = \033[0m %i \n", score_tot1);
    } else {
        printf(" \t\t\t\t \033[32m le joueur 2 a gagne le jeu avec score = \033[0m %i \n", score_tot2);
    }
    system("pause");




}
//------------------------------------------------------------------------------------------------------------------------

//----------------------------------------------------------------------------------------------------------------------
int main() {
    printf("\033[36m \t\t bienvenu dans le jeu de mot cete jeu est cree par ghassen mbarki et mohamed ismail magouri \033[0m\n");
    system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\music1.wav').PlaySync();");
    //printf("\x1b[44m"); pour modifier le coleur d'arrire plan en bleu
    static char mat_mots[336532][30];
    remplissage_fichier_mat(mat_mots);  // procédure pour remplir la matrice à partir d'un fichier
    printf("\t\t\t\t\t\tJEU DE MOTS");
    printf("\n");
    printf("\n");  // pour décaler le titre des options
    int choix;
    do {
        choix = option_de_jeu(choix);  // procédure pour afficher les options de jeu
        switch (choix) {
            case 1:
                system("cls");  // pour réinitialiser la fenêtre
                printf("\033[32m \t\t\t\t\t\t ''option n°1:JOUER A UN''\033[0m\n");  // pour mettre le message en vert
                choix1(mat_mots);  // appel de la procédure pour jouer à 1
                break;
            case 2:
                system("cls"); // pour réinitialiser la fenêtre
                printf("\033[32m \t\t\t\t\t\t ''option n°2:''\033[0m\n"); // pour mettre le message en vert
                choix2(mat_mots); // appel de la procédure pour jouer à 1 sous le contrainte du temps
                break;
            case 3:
                system("cls"); // pour réinitialiser la fenêtre
                printf("\033[32m \t\t\t\t\t\t ''option n°3''\033[0m\n"); // pour mettre le message en vert
                choix3(mat_mots); // appel de la procédure pour jouer à 2
                break;
            case 0:
                system("cls");
                system("powershell -c (New-Object Media.SoundPlayer 'C:\\Users\\ghass\\Desktop\\projet ASD\\jeu_mot\\music2.wav').PlaySync();");
                printf("\n\n\n\t\t\t\t\t\t\t\t\033[34mGOOD BYE BRO\033[0m\n");
                exit(0);  // pour quitter la fenêtre
        }
        system("cls");
        printf("\033[34m \t\t\t\t\t\t ''voulez vous rejouer'' \033[0m \n");
    } while (choix != 0);

    return 0;
}
