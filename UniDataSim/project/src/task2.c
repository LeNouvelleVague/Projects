#include "task2.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <task2.h>
#include <ctype.h>

#define MAX_BITS 256
#define MAX_CAMP 6
#define SAPTE 7
#define CINCI 5

//  void interogare(char text[], secretariat *lista_secretariat) {
//      char *p = strtok(text, ", ");
//      if (strcmp())
//  }

//  int main(int argc, char *argv[]) {
//      char nume_fisier[MAX_BITS] = "";
//      FILE *file = fopen(argv[1], "r");
//      secretariat *lista_secretariat = citeste_secretariat(nume_fisier);
//      int nr_comenzi;
//      char endline;
//      scanf(nr_comenzi);
//      scanf(endline);
//      for (int i = 0; i < nr_comenzi; i++) {
//          char text[MAX_BITS] = "", campuri[MAX_BITS] = "";
//          int nr_campuri = 0;
//          scanf(text);
//          interogare(text, &lista_secretariat);
//      }
//      fclose(file);
//      return 0;
//  }
//  typedef struct {
//      char fields[100][40];  //  Câmpurile selectate
//      int num_fields;        //  Numărul de câmpuri
//      char table[40];        //  Numele tabelului
//      char where_field[40];  //  Câmpul pentru filtrare
//      char operator[3];      //  Operatorul de comparație
//      char value[40];        //  Valoarea pentru comparație
//      char where_field2[40]; //  Al doilea câmp pentru filtrare (pentru AND)
//      char operator2[3];     //  Al doilea operator
//      char value2[40];       //  A doua valoare
//      int has_where;         //  Flag pentru clauza WHERE
//      int has_and;          //  Flag pentru clauza AND
//  } Query;

//  //  Funcție pentru a elimina spațiile de la început și sfârșit
//  void trim(char *str) {
//      char *start = str;
//      while(isspace(*start)) start++;
//      if (*start == 0) {
//          *str = 0;
//          return;
//      }
//      char *end = str + strlen(str) - 1;
//      while(end > start && isspace(*end)) end--;
//      *(end + 1) = 0;
//      memmove(str, start, end - start + 2);
//
//  int parse_condition(char *condition, char *field, char *operator, char *value) {
//      char *op = strpbrk(condition, "=<>!");
//      if (!op) return 0;
//      strncpy(field, condition, op - condition);
//      field[op - condition] = '\0';
//      trim(field);
//      int op_length = (*op == '=' || *op == '<' || *op == '>') + (*(op + 1) == '=');
//      strncpy(operator, op, op_length);
//      operator[op_length] = '\0';
//      strcpy(value, op + op_length);
//      trim(value);
//      return 1;
//  }
//  //  Funcție pentru parsarea query-ului
//  Query parse_query(const char *query_str) {
//      Query q = {0};
//      char query_copy[CINCI12];
//      strcpy(query_copy, query_str);
//      trim(query_copy);
//      char *fields_start = strstr(query_copy, "SELECT ");
//      while (strtok(fields_start, " ,")) {
//          if (strcmp(fields_start()))
//      }
//  }
//  //  Funcție pentru verificarea condițiilor WHERE
//  int check_condition(void* record, const char* field, const char* op, const char* value, const char* table) {
//      if (strcmp(table, "studenti") == 0) {
//          student* s = (student*)record;
//          if (strcmp(field, "id") == 0) {
//              int val = atoi(value);
//              if (strcmp(op, "=") == 0) return s->id == val;
//              if (strcmp(op, ">") == 0) return s->id > val;
//              if (strcmp(op, "<") == 0) return s->id < val;
//              if (strcmp(op, ">=") == 0) return s->id >= val;
//              if (strcmp(op, "<=") == 0) return s->id <= val;
//              if (strcmp(op, "!=") == 0) return s->id != val;
//          }
//          else if (strcmp(field, "an_studiu") == 0) {
//              int val = atoi(value);
//              if (strcmp(op, "=") == 0) return s->an_studiu == val;
//              if (strcmp(op, ">") == 0) return s->an_studiu > val;
//              if (strcmp(op, "<") == 0) return s->an_studiu < val;
//              if (strcmp(op, ">=") == 0) return s->an_studiu >= val;
//              if (strcmp(op, "<=") == 0) return s->an_studiu <= val;
//              if (strcmp(op, "!=") == 0) return s->an_studiu != val;
//          }
//          else if (strcmp(field, "statut") == 0) {
//              if (strcmp(op, "=") == 0) return s->statut == value[0];
//              if (strcmp(op, "!=") == 0) return s->statut != value[0];
//          }
//          //  Similar pentru alte câmpuri
//      }
//      //  Similar pentru alte tabele
//      return 0;
//  }

//  //  Funcție pentru afișarea unui câmp specific
//  void print_field(void* record, const char* field, const char* table) {
//      if (strcmp(table, "studenti") == 0) {
//          student* s = (student*)record;
//          if (strcmp(field, "*") == 0) {
//              printf("%d %s %d %c %.2f", s->id, s->nume, s->an_studiu, s->statut, s->medie_generala);
//          }
//          else if (strcmp(field, "id") == 0) printf("%d", s->id);
//          else if (strcmp(field, "nume") == 0) printf("%s", s->nume);
//          else if (strcmp(field, "an_studiu") == 0) printf("%d", s->an_studiu);
//          else if (strcmp(field, "statut") == 0) printf("%c", s->statut);
//          else if (strcmp(field, "medie_generala") == 0) printf("%.2f", s->medie_generala);
//      }
//      else if (strcmp(table, "materii") == 0) {
//          materie* m = (materie*)record;
//          if (strcmp(field, "*") == 0) {
//              printf("%d %s %s", m->id, m->nume, m->nume_titular);
//          }
//          else if (strcmp(field, "id") == 0) printf("%d", m->id);
//          else if (strcmp(field, "nume") == 0) printf("%s", m->nume);
//          else if (strcmp(field, "nume_titular") == 0) printf("%s", m->nume_titular);
//      }
//      else if (strcmp(table, "inrolari") == 0) {
//          inrolare* i = (inrolare*)record;
//          if (strcmp(field, "*") == 0) {
//              printf("%d %d %.2f %.2f %.2f", i->id_student, i->id_materie,
//                     i->note[0], i->note[1], i->note[2]);
//          }
//          else if (strcmp(field, "id_student") == 0) printf("%d", i->id_student);
//          else if (strcmp(field, "id_materie") == 0) printf("%d", i->id_materie);
//          else if (strcmp(field, "note") == 0) {
//              printf("%.2f %.2f %.2f", i->note[0], i->note[1], i->note[2]);
//          }
//      }
//  }

//  //  Funcția principală de execuție a query-ului
//  void execute_query(secretariat* s, const char* query_str) {
//      Query q = parse_query(query_str);
//      //  Determinăm ce tabel vom procesa
//      void* records = NULL;
//      int num_records = 0;
//      // printf("q.table %s\n", q.table);
//      if (strcmp(q.table, "studenti") == 0) {
//          records = s->studenti;
//          num_records = s->nr_studenti;
//      }
//      else if (strcmp(q.table, "materii") == 0) {
//          records = s->materii;
//          num_records = s->nr_materii;
//      }
//      else if (strcmp(q.table, "inrolari") == 0) {
//          records = s->inrolari;
//          num_records = s->nr_inrolari;
//      }
//      //  Procesăm fiecare înregistrare
//      int record_size = 0;
//      if (strcmp(q.table, "studenti") == 0) record_size = sizeof(student);
//      else if (strcmp(q.table, "materii") == 0) record_size = sizeof(materie);
//      else if (strcmp(q.table, "inrolari") == 0) record_size = sizeof(inrolare);
//      for (int i = 0; i < num_records; i++) {
//          void* record = (char*)records + i * record_size;
//          //  Verificăm condițiile WHERE dacă există
//          if (q.has_where) {
//              int condition1 = check_condition(record, q.where_field, q.operator, q.value, q.table);
//              if (q.has_and) {
//                  int condition2 = check_condition(record, q.where_field2, q.operator2, q.value2, q.table);
//                  if (!(condition1 && condition2)) continue;
//              }
//              else if (!condition1) continue;
//          }
//          //  Afișăm câmpurile selectate
//          for (int j = 0; j < q.num_fields; j++) {
//              if (j > 0) printf(" ");
//              print_field(record, q.fields[j], q.table);
//          }
//          printf("\n");
//      }

//  }

void execute_query(secretariat *lista, char *query) {
    char fields[MAX_CAMP][MAX_BITS], table[MAX_BITS];
    for (int i = 0; i < MAX_CAMP; i++) {
        for (int j = 0; j < MAX_BITS; j++)
            fields[i][j] = '\0';
    }
    //  Remove newline if present
    if (query[strlen(query) - 1] == '\n') {
        query[strlen(query) - 1] = '\0';
    }

    //  Parse the query
    if (strncmp(query, "SELECT ", SAPTE) != 0) {
        printf("Query invalid\n");
        return;
    }

    //  Skip "SELECT "
    char *ptr = query + SAPTE;
    //  Extract fields until FROM
    int i = 0;
    int j = 0;
    int nr_campuri = 0;
    while (*ptr != 'F' && *ptr != '\0') {
        fields[j][i++] = *ptr++;
        if (*ptr ==  ' ') {
            fields[j][i] = '\0';
            nr_campuri++;
            j++;
        }
    }
    // nr_campuri--;

    //  Skip " FROM "
    ptr = strstr(ptr, "FROM");
    if (ptr == 0) {
        printf("Query invalid\n");
        return;
    }
    ptr += CINCI;

    //  Extract table name
    i = 0;
    while (*ptr != ';' && *ptr != '\0') {
        table[i++] = *ptr++;
    }
    //  int i = 0;
    //  int j = 0;
    //  int nr_conditii = 0;
    //  int avem_where = 0;
    //  if (*ptr == 'W') {
    //      // skip "WHERE "
    //      *ptr += MAX_CAMP;
    //      int operator[2] = {0, 0};
    //      char operand_char[2] = "";
    //      int operand_int[2] = {-100, -100};
    //      int nr_operand_int = 0;
    //      int nr_operand_char = 0;
    //      char tabele_operate[2][MAX_BITS];
    //      for (int i = 0; i < 2; i++) {
    //          for (int j = 0; j < MAX_BITS; j++) {
    //              tabele_operate[i][j] = "";
    //          }
    //      }
    //      while (*ptr != ';' && *ptr != '\0') {
    //          if (isalpha(*ptr)) {
    //              tabele_operate[j][i++] = *ptr;
    //              if (*ptr + 1 == ' ')
    //                  tabele_operate[j][i] = '\0';
    //          }
    //          if (!isalpha(*ptr) && *ptr != ' ' && !isalnum(*ptr)) {
    //              if(*ptr == '=' && *ptr + 1 == ' ') {
    //                  operator[nr_conditii] = 1;
    //              } else if (*ptr == '!') {
    //                  operator[nr_conditii] = 2;
    //              } else if (*ptr == '<' && *ptr + 1 == ' ') {
    //                  operator[nr_conditii] = 3;
    //              } else if (*ptr == '<' && *ptr + 1 == '=') {
    //                  operator[nr_conditii] = 4;
    //              } else if (*ptr == '>' && *ptr + 1 == ' ') {
    //                  operator[nr_conditii] = CINCI;
    //              } else if (*ptr == '>' && *ptr + 1 == '=') {
    //                  operator[nr_conditii] = MAX_CAMP;
    //              *ptr += 2;
    //              if (*ptr != 'A' && *ptr != ';') {
    //                  if (isalpha(*ptr)) {
    //                      operand_char[nr_operand_char++] = *ptr;
    //                  } else {
    //                      while(*ptr != ' ') {
    //                          operand_int[nr_operand_int] = *ptr++;
    //                      }
    //                      nr_operand_int++;
    //                  }
    //              }
    //          }
    //          *ptr++;
    //          if (*ptr ==  'A') {
    //              nr_conditii++;
    //              j++;
    //              // skip "AND "
    //              *ptr += 4;
    //          }
    //      }
    //      avem_where = 1;
    //  }

    table[i] = '\0';

    //  Process based on table type
    if (strcmp(table, "studenti") == 0) {
        for (int i = 0; i < lista->nr_studenti; i++) {
            //  if (avem_where) {
            //      // verif daca studentul indeplineste conditiile
            //      // facem
            //  }
            for (int j = 0; j < nr_campuri; j++) {
                int cnt = 0;
                if (strcmp(fields, "*") == 0) {
                    printf("%d %s %d %c", lista->studenti[i].id, lista->studenti[i].nume,
                        lista->studenti[i].an_studiu, lista->studenti[i].statut);
                } else {
                    if (strstr(fields[j], "id")) {
                        printf("%d", lista->studenti[i].id);
                        cnt = 1;
                    }
                    if (strstr(fields[j], "nume")) {
                        if (cnt)
                            printf(" ");
                        printf("%s", lista->studenti[i].nume);
                        cnt = 1;
                    }
                    if (strcmp(fields[j], "an_studiu") == 0) {
                        if (cnt)
                            printf(" ");
                        printf("%d", lista->studenti[i].an_studiu);
                        cnt = 1;
                    }
                    if (strcmp(fields[j], "statut") == 0) {
                        if (cnt)
                            printf(" ");
                        printf("%c", lista->studenti[i].statut);
                    }
                }
                if (j + 1 < nr_campuri)
                    printf(" ");
            }
            printf("\n");
        }
    } else if (strcmp(table, "materii") == 0) {
        for (int i = 0; i < lista->nr_materii; i++) {
            for (int j = 0; j < nr_campuri; j++) {
                if (strcmp(fields[j], "*") == 0) {
                    printf("%d %s %s", lista->materii[i].id, lista->materii[i].nume,
                        lista->materii[i].nume_titular);
                } else {
                    int cnt = 0;
                    // lista->materii.
                    if (strstr(fields[j], "id")) {
                        cnt = 1;
                        printf("%d", lista->materii[i].id);
                    }
                    if (strstr(fields[j], "nume")) {
                        if (cnt) {
                            printf(" ");
                        }
                        cnt = 1;
                        printf("%s", lista->materii[i].nume);
                    }
                    if (strstr(fields[j], "nume_titular")) {
                        if (cnt) {
                            printf(" ");
                        }
                        printf("%s", lista->materii[i].nume_titular);
                    }
                }
                if (j + 1 < nr_campuri)
                    printf(" ");
            }
            printf("\n");
        }
    } else if (strcmp(table, "inrolari") == 0) {
        for (int i = 0; i < lista->nr_inrolari; i++) {
            for (int j = 0; j < nr_campuri; j++) {
                if (strcmp(fields[j], "*") == 0) {
                    printf("%d %d %.2f %.2f %.2f",
                        lista->inrolari[i].id_student,
                        lista->inrolari[i].id_materie,
                        lista->inrolari[i].note[0],
                        lista->inrolari[i].note[1],
                        lista->inrolari[i].note[2]);
                } else {
                    int cnt = 0;
                    if (strstr(fields[j], "note")) {
                        if (cnt)
                            printf(" ");
                        printf("%.2f %.2f %.2f", lista->inrolari[i].note[0],
                            lista->inrolari[i].note[1], lista->inrolari[i].note[2]);
                        cnt = 1;
                    }
                    if (strstr(fields[j], "id_student")) {
                        if (cnt) {
                            printf(" ");
                        }
                        printf("%d", lista->inrolari[i].id_student);
                        cnt = 1;
                    }
                    if (strstr(fields[j], "id_materie")) {
                        if (cnt)
                            printf(" ");
                        printf("%d", lista->inrolari[i].id_materie);
                        cnt = 1;
                    }
                }
                if (j + 1 < nr_campuri)
                    printf(" ");
            }
            printf("\n");
        }
    }
}

int main(int argc, char *argv[]) {
    // char db[] = "/root/pclp/tema3/schelet/tests/db/big.db";
    secretariat *lista_secretariat = citeste_secretariat(argv[1]);
    // FILE *file = fopen("/root/pclp/tema3/schelet/tests/input/test1.in", "r");
    int nr_comenzi = 0;
    char prima_linie[MAX_BITS] = "";
    // fgets(prima_linie, sizeof(prima_linie), file);
    fgets(prima_linie, sizeof(prima_linie), stdin);
    nr_comenzi = atoi(prima_linie);
    // printf("%d", nr_comenzi)
    for (int i = 0; i < nr_comenzi; i++) {
        char text[MAX_BITS] = "";
        fgets(text, sizeof(text), stdin);
        // printf("%s\n", text);
        // text[strlen(text) - 1] = '\0';
        execute_query(lista_secretariat, text);
    }
    // fclose(file);
    elibereaza_secretariat(&lista_secretariat);
    return 0;
}
