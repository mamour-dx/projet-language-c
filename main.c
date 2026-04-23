#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGNE 1024

int calu;

int erreur;

char ligne[MAX_LIGNE];
int pos;

void lire_car(void);
void lire_utile(void);
int expression(void);
int terme(void);
int facteur(void);
int nombre(void);

int main(void) {
  printf("A toi : ");
  fflush(stdout);

  while (fgets(ligne, MAX_LIGNE, stdin) != NULL) {
    size_t len = strlen(ligne);
    if (len > 0 && ligne[len - 1] == '\n')
      ligne[len - 1] = '\0';

    pos = 0;
    lire_utile();

    if (calu == '.')
      break;

    if (calu == '\0') {
      printf("A toi : ");
      fflush(stdout);
      continue;
    }

    while (calu != '\0' && calu != '.') {
      erreur = 0;
      int val = expression();

      if (!erreur && calu == '=') {
        printf("la syntaxe de l'expression est correcte\n");
        printf("sa valeur est %d\n", val);
      } else {
        printf("la syntaxe de l'expression est erronee\n");

        while (calu != '=' && calu != '.' && calu != '\0')
          lire_car();
      }

      if (calu == '=')
        lire_utile();
    }

    if (calu == '.')
      break;

    printf("A toi : ");
    fflush(stdout);
  }

  printf("Au revoir...\n");

  return 0;
}

void lire_car(void) {
  calu = ligne[pos];
  if (calu != '\0')
    pos++;
}

void lire_utile(void) {
  do {
    lire_car();
  } while (calu == ' ' || calu == '\t');
}

int nombre(void) {
  if (calu < '0' || calu > '9') {
    erreur = 1;
    return 0;
  }

  int val = calu - '0';

  lire_car();
  while (calu >= '0' && calu <= '9') {
    val = val * 10 + (calu - '0');
    lire_car();
  }

  while (calu == ' ' || calu == '\t')
    lire_car();

  return val;
}

int facteur(void) {
  if (erreur)
    return 0;

  if (calu == '(') {
    lire_utile();
    int val = expression();
    if (erreur)
      return 0;

    if (calu == ')') {
      lire_utile();
      return val;
    } else {
      erreur = 1;
      return 0;
    }
  } else {
    return nombre();
  }
}

int terme(void) {
  if (erreur)
    return 0;

  int val = facteur();
  if (erreur)
    return 0;

  if (calu == '*' || calu == '/') {
    char op = calu;
    lire_utile();
    int val2 = terme();
    if (erreur)
      return 0;

    if (op == '*') {
      return val * val2;
    } else {
      if (val2 == 0) {
        fprintf(stderr, "Erreur : division par zero\n");
        erreur = 1;
        return 0;
      }
      return val / val2;
    }
  }

  return val;
}

int expression(void) {
  if (erreur)
    return 0;

  int val = terme();
  if (erreur)
    return 0;

  if (calu == '+' || calu == '-') {
    char op = calu;
    lire_utile();
    int val2 = expression();
    if (erreur)
      return 0;

    if (op == '+') {
      return val + val2;
    } else {
      return val - val2;
    }
  }

  return val;
}