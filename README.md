# Membre du projet

Abdourahmane Faye
Mamour Dieng
Serigne Amsatou Lo Seye
Francois Ferdinand Diara
Ousmane Ba
Albert Diène Faye


---

## Qu'est-ce que ce programme fait ?

Ce programme est une **calculatrice interactive** en ligne de commande.
Tu tapes une expression mathematique, il verifie si elle est correcte, et si oui, il donne le resultat.

```
A toi : 2 * 2 =
la syntaxe de l'expression est correcte
sa valeur est 4
A toi : .
Au revoir...
```

---

## Comment compiler et lancer

### Compilation

```bash
gcc -Wall -Wextra -o main main.c
```

Cela produit un fichier executable `main`.

### Lancement

```bash
./main
```

Le programme affiche `A toi : ` et attend ta saisie.

---

## Comment utiliser le programme

### Regles de base

1. **Chaque expression doit se terminer par `=`**

   ```
   A toi : 3 + 6 =
   ```

2. **Pour quitter, tape un point `.`**

   ```
   A toi : .
   Au revoir...
   ```

3. **Les espaces sont autorises** partout sauf a l'interieur d'un nombre
   - `3 + 6 =` est valide
   - `1 2 + 3 =` est invalide (espace dans le nombre `12`)

4. **Plusieurs expressions sur une meme ligne** sont possibles

   ```
   A toi : 2 + 3 = 10 * 5 =
   la syntaxe de l'expression est correcte
   sa valeur est 5
   la syntaxe de l'expression est correcte
   sa valeur est 50
   ```

### Operateurs supportes

| Operateur | Signification    | Priorite |
|-----------|------------------|----------|
| `+`       | Addition         | Basse    |
| `-`       | Soustraction     | Basse    |
| `*`       | Multiplication   | Haute    |
| `/`       | Division entiere | Haute    |

Les parentheses `(` `)` permettent de changer l'ordre d'evaluation.

### Ordre d'evaluation

Les operateurs de **meme priorite** s'evaluent de **droite a gauche**.

Exemple : `3 + 5 * 125 / 7 - 6 + 10 =`

Cela est evalue comme : `3 + ((5 * (125 / 7)) - (6 + 10))`
- `125 / 7 = 17` (division entiere)
- `5 * 17 = 85`
- `6 + 10 = 16`
- `85 - 16 = 69`
- `3 + 69 = 72`

### Exemples

```
A toi : 2 * 2 =
la syntaxe de l'expression est correcte
sa valeur est 4

A toi : (2 + 3) * (10 - 2) - 12 * (1000 + 15) =
la syntaxe de l'expression est correcte
sa valeur est -12140

A toi : 2 ++ 3 =
la syntaxe de l'expression est erronee

A toi : 3 + 6 =
la syntaxe de l'expression est correcte
sa valeur est 9

A toi : .
Au revoir...
```

---

## Comment le code fonctionne

### Principe general : l'analyse par descente recursive

Le programme utilise une technique classique appelee **analyse syntaxique par descente recursive**.

L'idee est simple : on definit une **grammaire** (les regles qui disent ce qui est une expression valide), puis on ecrit **une fonction C par regle**.

### La grammaire BNF

```
expression  ->  terme  ('+' | '-')  expression   |  terme
terme       ->  facteur  ('*' | '/')  terme       |  facteur
facteur     ->  nombre   |   '(' expression ')'
nombre      ->  chiffre nombre  |  chiffre
chiffre     ->  '0' | '1' | ... | '9'
```

En francais :
- Une **expression** c'est un terme, eventuellement suivi de `+` ou `-` et d'une autre expression.
- Un **terme** c'est un facteur, eventuellement suivi de `*` ou `/` et d'un autre terme.
- Un **facteur** c'est soit un nombre, soit une expression entre parentheses.
- Un **nombre** c'est une suite de chiffres.

Cette structure a deux niveaux (expression/terme) permet de gerer la **priorite** : `*` et `/` sont traites avant `+` et `-`.

### Structure du code

Le fichier `main.c` contient les fonctions suivantes :

| Fonction       | Role                                                          |
|----------------|---------------------------------------------------------------|
| `lire_car()`   | Lit le prochain caractere depuis le buffer de la ligne        |
| `lire_utile()` | Lit le prochain caractere en sautant les espaces              |
| `nombre()`     | Reconnait un entier positif (suite de chiffres)               |
| `facteur()`    | Reconnait un nombre ou une expression entre parentheses       |
| `terme()`      | Reconnait des multiplications / divisions                     |
| `expression()` | Reconnait des additions / soustractions                       |
| `main()`       | Boucle principale : lit les lignes et lance l'analyse         |

### Variables globales

- **`calu`** : le caractere courant en cours d'examen ("caractere lu")
- **`erreur`** : vaut 1 si une erreur de syntaxe a ete detectee
- **`ligne[]`** : le buffer qui contient la ligne saisie par l'utilisateur
- **`pos`** : la position actuelle de lecture dans le buffer

### Deroulement d'une saisie

```
Utilisateur tape : 3 + 6 =
                   ^
                   pos commence ici

1. lire_utile() met calu = '3'
2. expression() appelle terme() qui appelle facteur() qui appelle nombre()
3. nombre() lit '3', puis saute l'espace, calu = '+'
4. terme() voit '+', ce n'est pas '*' ou '/', donc retourne 3
5. expression() voit '+', consomme le '+', appelle expression() recursivement
6. La recursion lit '6', retourne 6
7. expression() calcule 3 + 6 = 9, retourne 9
8. main() voit calu = '=', affiche le resultat
```

---

## Gestion des erreurs

Le programme detecte les erreurs suivantes :
- **Caractere inattendu** : par exemple `2 ++ 3`
- **Parenthese manquante** : par exemple `(2 + 3`
- **Pas de `=` en fin d'expression** : par exemple `3 + 6` sans `=`
- **Division par zero** : par exemple `5 / 0`

En cas d'erreur, le programme saute tout ce qui reste jusqu'au prochain `=` et redemande une nouvelle expression. La session ne plante jamais.
