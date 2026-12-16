### Question 1

`push_back()` => O(1) et `sort()` => O(n log(n))

Donc :

`backInsert()` => O(n log(n))

### Question 2

`insert()` => O(n) et est utilisée dans une boucle `while`.

Donc :

`frontInsert()` => O(n²)

La méthode `vector.insert()` doit décaler les éléments existants pour insérer le nouvel élément. Comme on cherche à insérer au début, elle doit déplacer tous les éléments déjà présents. C'est moins optimisé que `push_back()`.

### Question 3

Dans ce cas, on utilise `sort()` à chaque ajout d'élément.

Donc :

`sortEachInsert()` => O(n² log(n))

### Question 4

Comme c'est une liste chaînée, elle n'a pas besoin de décaler les éléments, contrairement à vector. Elle est donc plus efficace pour insérer les éléments au début de la liste.

`vector.insert(begin(), *p )` => O(n)

`list.insert(begin(),*p )` => O(1)

(Vector) Temps d'excution backInsert : 0.5 secondes ecoulees

(Vector) Temps d'excution frontInsert : 0.96 secondes ecoulees

(Vector) Temps d'excution sortEachInsert : 2.646 secondes ecoulees

(List) Temps d'excution backInsert : 0.1 secondes ecoulees

(List) Temps d'excution frontInsert : 0.2 secondes ecoulees

(List) Temps d'excution sortEachInsert : 0.787 secondes ecoulees
