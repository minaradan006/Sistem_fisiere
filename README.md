# Sistem simplificat de indexare a fisierelor


# Descriere

Acest program implementeaza un sistem de indexare a fisierelor pe baza unor
cuvinte cheie.

Fiecare fisier are:
- un ID unic
- un scor numeric
- o lista de cuvinte cheie asociate

Programul permite:
- adaugarea unui fisier nou in sistem
- stergerea unui fisier existent
- adaugarea unui cuvant cheie unui fisier
- stergerea unui cuvant cheie dintr-un fisier
- cautarea fisierelor asociate unui keyword
- afisarea celor mai relevante fisiere pentru un cuvant cheie
- afisarea tuturor fisierelor asociate cuvintelor cheie care incep cu un prefix
- afisarea intregului sistem

Comenzile sunt citite din `indexare.in`, iar rezultatele sunt scrise in
`indexare.out`.

# Structuri de date folosite

## Lista dublu inlantuita (DLL)

- pentru lista de fisiere: `files`
- pentru lista de cuvinte cheie ale fiecarui fisier: `keywords`
- pentru lista de fisiere asociata fiecarui cuvant cheie din trie: `keyword_files`

## Trie

- pentru a stoca cuvintele cheie si fisierele asociate lor: `keywords_trie`

## Heap

- pentru max_heap folosit in comanda topk

# Comenzi implementate

### ADD

Comanda ADD creeaza un fisier nou si il insereaza in sistem astfel:
- se aloca structura `file_data`
- se copiaza ID-ul si scorul citite din fisier
- se insereaza lista de cuvinte cheie citite din fisier
- pentru fiecare cuvant cheie se insereaza fisierul in trie
- daca un cuvant cheie se repeta este ignorat
- daca ID-ul exista deja, se afiseaza `EXISTS`

### DEL

Comanda DEL sterge un fisier din sistem astfel:
- se cauta fisierul cu ID-ul `id` in lista de fisiere
- pentru fiecare cuvant cheie al fisierului:
    - se sterge fisierul din lista cuvantului cheie
    - daca lista devine goala, cuvantul cheie este eliminat din trie
- se elibereazamemoria asociata fisierului
- se afiseaza `OK` sau `NOT FOUND`

### ADDKW

Comanda ADDKW adauga un cuvant cheie unui fisier astfel:
- se cauta fisierul cu ID-ul `id` in lista de fisiere
- se verifica daca cuvantul cheie exista deja
- se insereaza cuvantul cheie in lista fisierului
- se insereaza fisierul in lista cuvantului cheie din trie
- se afiseaza `OK` sau `NOT FOUND`

### DELKW

Comanda DELKW sterge un cuvant cheie dintr-un fisier:
- se cauta fisierul cu ID-ul `id` in lista de fisiere
- se cauta cuvantul cheie in lista lui
- se elimina cuvantul cheie
- se elimina fisierul din lista cuvantului cheie din trie
- daca lista cuvantului cheie devine goala, cuvantul cheie este stres din trie
- se afiseaza `OK` sau `NOT FOUND`

### FIND

Comanda FIND afiseaza toate fisierle care contin exact cuvantul cheie dat astfel:
- se cauta cuvantul cheie in trie
- se sorteaza lista fisierelor alfabetic dupa ID
- se afiseaza numarul si ID-urile fisierelor
- daca cuvantul cheie nu exista, se afiseaza `EMPTY`

### TOPK

Comanda TOPK afiseaza primele k fisiere cu scorul cel mai mare pentru un cuvant
cheie astfel:
- se insereaza scorurile in heap maxim
- se sorteaza fisierle alfabetic
- se afiseaza primele k ID-uri
- daca cuvantul cheie nu exista, se afiseaza `EMPTY`

### PREFIX

Comanda PREFIX afiseaza toate fisierle asociate cuvantului cheie care incepe
cu un prefix astfel:
- se parcurge trie-ul incepand de la ultimul nod al prefixului
- se colecteaza toate fisierele din toate cuvintele cheie descendente
- se elimina duplicatele
- se sorteaza alfabetic
- se afiseaza lista
- daca nu exista nimic, se afiseaza `EMPTY`

### PRINT

Comanda PRINT afiseaza intregul sistem astfel:
- se parcurge trie-ul in ordine lexicografica
- pentru fiecare cuvant cheie se afiseaza:
	- cuvantul cheie
	- numarul de fisiere asociate
	- lista fisierelor sortata alfabetic
