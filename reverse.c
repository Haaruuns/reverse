#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

// Linkitetyn listan tietorakenne.
typedef struct rivi {
    char *teksti;
    struct rivi *pSeuraava;
} RIVI;

RIVI *varaa(RIVI *pAlku, char *teksti);
RIVI *vapauta(RIVI *pAlku);

int main(int argc, char *argv[]) {

    FILE *Tiedosto;
    char *rivi = NULL;
    size_t pituus = 0;
    RIVI *pAlku = NULL;
    RIVI *ptr = NULL;
    FILE *Tuloste;
    struct stat input, output;

    // Tarkistetaan, ettei argumentteja ole liikaa.
    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    // Tarkistetaan, ettei syöte- ja tulostiedosto ole sama tiedosto.
    if (argc == 3) {
        if (stat(argv[1], &input) == 0 && stat(argv[2], &output) == 0 && input.st_dev == output.st_dev && input.st_ino == output.st_ino) {
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }

    }

    // Avataan tiedosto tai luetaan syöte käyttäjältä.
    if (argc == 1) {
        Tiedosto = stdin;
    } else {
        if ((Tiedosto = fopen(argv[1], "r")) == NULL ) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }

    // Luetaan tiedosto rivi kerrallaan listaan.
    while ((getline(&rivi, &pituus, Tiedosto)) != -1) {
        pAlku = varaa(pAlku, rivi);

    }

    // Avataan tulostiedosto, jos se on annettu.
    if (argc == 3) {
        if ((Tuloste = fopen(argv[2], "w")) == NULL ) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            exit(1);
        }
    }

    // Kirjoitetaan rivit tiedostoon käänteisessä järjestyksessä.
    if (argc == 3) {
        ptr = pAlku;

        while (ptr != NULL) {
            fprintf(Tuloste, "%s", ptr->teksti);
            ptr = ptr->pSeuraava;
        }

        fclose(Tuloste);
    } else {
        // Tulostetaan rivit näytölle.
        ptr = pAlku;

        while (ptr != NULL) {
            printf("%s", ptr->teksti);
            ptr = ptr->pSeuraava;
        }
    }

    // Vapautetaan muisti ja suljetaan tiedosto.
    pAlku = vapauta(pAlku);

    free(rivi);

    if (Tiedosto != stdin) {
        fclose(Tiedosto);
    }

    return(0);
}

// Varataan muistia uudelle riville.
RIVI *varaa(RIVI *pAlku, char *teksti) {
    RIVI *pUusi = NULL;

    if ((pUusi = (RIVI *)malloc(sizeof(RIVI))) == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }

    if ((pUusi->teksti = (char *)malloc(strlen(teksti)+1)) == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }

    strcpy(pUusi->teksti, teksti);

    // Lisätään uusi rivi listan alkuun, jolloin järjestys kääntyy.
    pUusi->pSeuraava = pAlku;
    pAlku = pUusi;

    return (pAlku);
}

// Käydään lista läpi ja vapautetaan varattu muisti.
RIVI *vapauta(RIVI *pAlku) {
    RIVI *ptr = pAlku;

    while (ptr != NULL) {
        pAlku = ptr->pSeuraava;
        free(ptr->teksti);
        free(ptr);
        ptr = pAlku;
    }

    return(pAlku);
}