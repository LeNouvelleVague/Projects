#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_BITS 256
#define ZERO 0.0
#include "task1.h"

char *read_line(FILE *file) {
    char buffer[MAX_BITS];
    if (fgets(buffer, sizeof(buffer), file) == NULL) {
        return NULL;
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
    for (int i = 1; i < strlen(buffer); i++) {
        if (buffer[i] == ' ' && buffer[i-1] == ',') {
            char copie[MAX_BITS] = "";
            snprintf(copie, sizeof(copie), "%s", buffer);
            snprintf(buffer + i, sizeof(buffer) - i, "%s", copie + i + 1);
        }
    }
    return strdup(buffer);
}

secretariat *citeste_secretariat(const char *nume_fisier) {
    char *linie = NULL;
    secretariat *lista_secretariat = malloc(sizeof(secretariat));
    lista_secretariat->studenti = malloc(sizeof(student));
    lista_secretariat->nr_studenti = 0;
    lista_secretariat->materii = malloc(sizeof(materie));
    lista_secretariat->nr_materii = 0;
    lista_secretariat->inrolari = malloc(sizeof(inrolare));
    lista_secretariat->nr_inrolari = 0;

    FILE *file = fopen(nume_fisier, "r");
    if (!file) {
        perror("Nu s-a putut deschide fisierul");
        return NULL;
    }

    int citim_studenti = 0;
    int citim_materii = 0;
    int citim_inrolari = 0;
    char sectiune = '\0';
    while ((linie = read_line(file)) != NULL) {
        if (linie[0] == '[' && linie[strlen(linie) - 1] == ']') {
            sectiune = linie[1];
        } else if (sectiune == 'S') {
                lista_secretariat->studenti = realloc(lista_secretariat->studenti,
                    sizeof(student) * (lista_secretariat->nr_studenti + 1));
                if (!lista_secretariat->studenti) {
                    perror("Eroare la realocarea memoriei pentru studenti");
                    free(linie);
                    fclose(file);
                    return NULL;
                }
                student *p = &lista_secretariat->studenti[lista_secretariat->nr_studenti++];
                char *t = strtok(linie, ",");
                p->id = atoi(t);
                t = strtok(NULL, ",");
                strncpy(p->nume, t, sizeof(p->nume) - 1);
                p->nume[sizeof(p->nume) - 1] = '\0';
                t = strtok(NULL, ",");
                p->an_studiu = atoi(t);
                t = strtok(NULL, ",");
                p->statut = t[0];
                p->medie_generala = ZERO;
            } else if (sectiune == 'M') {
                lista_secretariat->materii = realloc(lista_secretariat->materii,
                    sizeof(materie) * (lista_secretariat->nr_materii + 1));
                if (!lista_secretariat->materii) {
                    perror("Eroare la realocarea memoriei pentru materii");
                    free(linie);
                    fclose(file);
                    return NULL;
                }
                materie *p = &lista_secretariat->materii[lista_secretariat->nr_materii++];
                char *t = strtok(linie, ",");
                p->id = atoi(t);
                t = strtok(NULL, ",");
                p->nume = strdup(t);
                t = strtok(NULL, ",");
                p->nume_titular = strdup(t);
            } else if (sectiune == 'I') {
                lista_secretariat->inrolari = realloc(lista_secretariat->inrolari,
                    sizeof(inrolare) * (lista_secretariat->nr_inrolari + 1));
                if (!lista_secretariat->inrolari) {
                    perror("Eroare la realocarea memoriei pentru inrolare");
                    free(linie);
                    fclose(file);
                    return NULL;
                }
                inrolare *p = &lista_secretariat->inrolari[lista_secretariat->nr_inrolari++];
                char *t = strtok(linie, ",");
                p->id_student = atoi(t);
                t = strtok(NULL, ",");
                p->id_materie = atoi(t);
                t = strtok(NULL, " ");
                p->note[0] = strtof(t, NULL);
                t = strtok(NULL, " ");
                p->note[1] = strtof(t, NULL);
                t = strtok(NULL, " ");
                p->note[2] = strtof(t, NULL);
            }
            free(linie);
    }
    for (int i = 0; i < lista_secretariat->nr_studenti; i++) {
        float s = 0;
        int nr = 0;
        for (int j = 0; j < lista_secretariat->nr_inrolari; j++) {
            if (lista_secretariat->inrolari[j].id_student == lista_secretariat->studenti[i].id) {
                for (int k = 0; k < NUMBER_OF_GRADES; k++)
                        s += lista_secretariat->inrolari[j].note[k];
                        nr++;
            }
        }
        if (nr > 0) {
            lista_secretariat->studenti[i].medie_generala = s / (float)nr;
            // printf(""(float)((int)((s / (float)nr) * 1000 + 5) % 10) / 100ZERO);
        }
    }
    fclose(file);
    return lista_secretariat;
}

//  void calculeaza_medie(secretariat *lista_secretariat) {
//  }

void adauga_student(secretariat *s, int id, char *nume, int an_studiu, char statut, float medie_generala) {
    s->studenti = realloc(s->studenti, (s->nr_studenti + 1) * sizeof(student));
    student *student_nou = &s->studenti[s->nr_studenti++];
    student_nou->id = id;
    strncpy(student_nou->nume, nume, sizeof(student_nou->nume) - 1);
    student_nou->nume[sizeof(student_nou->nume) - 1] = '\0';
    student_nou->an_studiu = an_studiu;
    student_nou->statut = statut;
    student_nou->medie_generala = medie_generala;
}

void elibereaza_secretariat(secretariat **s) {
    if (!s || !(*s)) return;
    secretariat *p = *s;
    for (int i = 0; i < p->nr_materii; i++) {
        free(p->materii[i].nume);
        free(p->materii[i].nume_titular);
    }
    free(p->materii);
    free(p->studenti);
    free(p->inrolari);

    free(p);
    *s = NULL;
}
