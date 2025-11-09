#include <stdio.h>
int main() {
    int a, b, c, d, r, q, a0, b0;
    int u = 1, v = 0;   // Coefficients finaux u, v (tels que a0*u + b0*v = d)
    int u1 = 0, v1 = 1; // Coefficients intermediaires u1, v1
    int temp;           // Pour les echanges

    printf("donner le premier nombre a :\n");
    scanf("%d", &a);
    printf("donner le deuxieme nombre b :\n");
    scanf("%d", &b);

    a0 = a; // Sauvegarde des valeurs initiales
    b0 = b;
    // L'algorithme d'Euclide travaille avec les valeurs absolues (PGCD positif)
    if (a < 0) a = -a;
    if (b < 0) b = -b;

    // --- Algorithme d'Euclide Étendu ---
    while (b != 0) { // b est utilise comme r1 (le diviseur)
        q = a / b;  // Quotient
        r = a % b;  // Reste

        printf("%d = %d * %d + %d\n", a, q, b, r);
        a = b;
        b = r;
        // Mise a jour des coefficients de Bezout
        temp = u;
        u = u1;
        u1 = temp - q * u1;
        temp = v;
        v = v1;
        v1 = temp - q * v1;
    }

    d = a; // Le dernier a est le PGCD

    // --- Fin de l'Algorithme et Ajustement ---
    // Ajustement des signes pour les coefficients de Bezout
    if (a0 < 0) u = -u;
    if (b0 < 0) v = -v;

    if (d == 1) {
        printf("Le PGCD de ces deux nombres est : 1\n donc ils sont premiers entre eux :\n");
    } else {
        printf("Le PGCD de ces deux nombres est : %d\n", d);
    }

    // --- Resolution de l'equation Diophantienne ---
    printf("donner un troisieme nombre c :\n");
    scanf("%d", &c);

    printf("Maintenant on va trouver les solutions particulieres de l'equation diophantienne suivante: %dx +%dy = %d\n", a0, b0, c);

    if (c % d != 0) {
        printf("Ona %d divise %d alors cette equation n'admet aucune solution entiere.\n", c, d);
    } else {
        printf("Ona  %lld divise %d donc cette equation admet aux moins une solution entiere.\n", c, d);
        // Calcul du facteur multiplicatif et de la solution particuliere (x, y)
        int k = c / d;
        int x = u * k;
        int y = v * k;

        // Composantes pour la solution generale
        int a_prime = b0 / d; // Utilise b/d pour x
        int b_prime = a0 / d; // Utilise a/d pour y

        printf("\nSolution particuliere (x, y) : x = %d et y = %d\n", x, y);
        printf("L'ensemble des solutions generales est de la forme:\n");
        printf("S = { (%d + (%d)t, %d -(%d)t) pour tout entier t }\n", x, a_prime, y, b_prime);
    }

    return 0;
}
