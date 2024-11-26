# SAE S5.A.01

S5.A.01 - BUT3A, développement avancé - projet émulateur

## Objectifs

Dans le cadre de cette SAÉ, vous allez être confronté.e.s au développement d’un logiciel qui sort du périmètre dans lequel vous avez l’habitude d’évoluer dans les différentes ressources du BUT. L’objectif de la SAÉ est triple :

- apprendre un nouveau langage de programmation, voire un nouveau paradigme de programmation (ou au moins faire utiliser un autre langage que Java ou Javascript) ;
- (re)découvrir le fonctionnement d’un processeur ;
- écrire un programme respectant une spécification stricte.

Pour répondre à ces objectifs, vous allez développer un logiciel permettant d’émuler un ordinateur basé sur un processeur RISC-V, en utilisant le langage de programmation de votre choix. 

## Livrable 1: un premier décodeur

Un décodeur d'instruction RISC-V RV32I

### Utilisation

Commande: decode_riscv [OPTIONS] FICHIER_BIN

Arguments:
  FICHIER_BIN      Un fichier au format binaire contenant les instructions à décoder

Options:
  -h               Affiche ce message d'aide

### Sortie

La sortie du programme respecte scrupuleusement6 le format CSV suivant:

- Chaque mot de 32 bits déclenchera l’affichage d’une ligne sur la sortie standard.
- Chaque ligne contiendra les valeurs suivantes, séparées par une virgule :
    - offset: à combien d’octets se situe le mot de 32 bits depuis le début du fichier, en hexadecimal,
    - valeur: la valeur du mot de 32 bits, affiché en hexadecimal,
    - opcode: le type d’opcode (BRANCH, OP-IMM… c.f. tableau 1),
    - encoding: le type d’encodage à utiliser (I, SB, R, S, UJ ou U, c.f. tableau 1)
- La première ligne doit contenir le nom des champs.

## Livrable 2 : un désassembleur complet

Un désassembleur RISC-V pour le jeu d'instruction RV32I

### Utilisation

Commande: disas [OPTIONS] FICHIER_BIN

Arguments:
  FICHIER_BIN          Un fichier contenant les instructions à désassembler

Options:
  -h                   Affiche ce message d'aide

### Sortie

Le programme affiche sur la sortie standard, une instruction complètement décodée par ligne. Le format de la sortie est le suivant :
- Les registres sont écrits x0, x1, …, x31 ;
- Les valeurs immédiates sont affichées en décimal (e.g. 10, -12,…) ;
- Les opérandes d’une instructions sont séparées par une virgule.

Les valeurs immédiates sont affichées telles qu’elle seront utilisées par la processeur (c’est à dire avec extention du bit de signe et décalage éventuel, comme dans le cas de l’instruction ___lui___ par exemple).

Pour rendre l’utilisation du désassembleur plus pratique, l’offset de chaque instruction est indiqué en début de chaque ligne et la valeur immédiate est également affichée en hexadécimal en commentaire. 

## Livrable 3 : Vers un vrai émulateur : modélisation du processeur et de la mémoire






## Docker : utilisation

Construire les images :
```sh
docker build -t riscv-decode:1.0 Livrable1
docker build -t riscv-disas:1.0 Livrable2
docker build -t rivmul:1.0 Livrable3
docker build -t emulator:1.0 Livrable4
```

Lancer un conteneur :
```sh
docker run --rm -it -v $PWD/res:/app/res <image>
```

## Auteurs

Delin Noé
- Mail : noe.delin.etu@univ-lille.fr
- Gitlab :[@noe.delin.etu](https://gitlab.univ-lille.fr/noe.delin.etu)

Camille Fourmaintraux
- Mail : camille.fourmaintraux.etu@univ-lille.fr
- Gitlab : [@camille.fourmaintraux.etu](https://gitlab.univ-lille.fr/camille.fourmaintraux.etu)