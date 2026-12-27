# Fonctionnement de 3DS KOR Feature Unlock

[English](en.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · **Français** · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

Cette page explique ce que l'application modifie réellement, et pourquoi chaque modification est nécessaire. Vous n'en avez pas besoin pour utiliser l'application. Pour cela, consultez le [guide](../tutorial/fr.md).

Termes utilisés ici :

- **Title ID** : le numéro d'un programme dans la console. Celui du menu HOME coréen est `000400300000A902`.
- **RomFS** : les fichiers de données d'un programme, comme les textes, les images et la disposition des écrans.
- **Les adresses** comme `0x00280BDC` sont des emplacements dans le code du programme (`code.bin`) tel qu'il se trouve en mémoire, où il commence à `0x00100000`. Dans un fichier de patch (`code.ips`), l'adresse du même emplacement est diminuée de `0x100000`.

## 1. L'idée en bref

Le firmware coréen a été créé à partir de la même source que les autres. La plus grande partie du code et des écrans pour les thèmes, les badges, l'identifiant Nintendo Network (NNID) et Miiverse s'y trouve encore. Ces fonctions sont désactivées de trois façons :

1. **Une vérification de la région.** Le numéro de région de la Corée est 5. Le code dit : « si la région est 5, masquer ce bouton ».
2. **Des textes vides.** Les fichiers de texte coréens contiennent les entrées de ces fonctions, mais rien n'y est écrit.
3. **Des applications système manquantes.** Les paramètres NNID et Miiverse sont des programmes séparés, qui ne sont jamais sortis en Corée.

L'application n'ajoute donc pas de nouvelles fonctions. Elle inverse les vérifications, remplit les textes vides et installe les programmes manquants.

## 2. Comment modifier un programme sans y écrire

Le menu HOME et les Paramètres de la console, dans la mémoire de la console (NAND), ne sont **jamais modifiés**. [Luma3DS](https://github.com/LumaTeam/Luma3DS) applique les modifications chaque fois qu'un programme est chargé :

| Fichier sur la carte SD | Ce que Luma3DS en fait | Réglage de Luma3DS |
|---|---|---|
| `luma/titles/<title ID>/code.ips` | modifie quelques octets du code en mémoire | Enable game patching |
| `luma/titles/<title ID>/romfs/...` | donne ce fichier au programme quand celui-ci demande son propre fichier du même nom (LayeredFS) | Enable game patching |
| `luma/sysmodules/<title ID>.ips` | comme `code.ips`, mais pour un module système qui démarre avec la console | Enable loading external FIRMs and modules |

Si les fichiers sont supprimés ou si le réglage est désactivé, c'est de nouveau le programme d'origine qui s'exécute.

Un patch ne convient qu'à une seule version d'un programme, car les adresses changent à chaque version. L'application vérifie donc d'abord les versions et s'arrête si l'une d'elles est différente :

| Programme | Title ID | Version |
|---|---|---|
| Menu HOME | `000400300000A902` | 15361 |
| Paramètres de la console | `0004001000027000` | 7168 |
| l'écran de connexion de Miiverse | `000400300000E302` | 22530 |
| NS, le module qui lance les programmes | `0004013000008002` | 23553 |

## 3. Thèmes

Quatre instructions du menu HOME sont modifiées.

**Le bouton.** La fenêtre des paramètres du menu HOME contient un groupe avec le bouton des thèmes. Sur une console coréenne, une animation masque ce groupe : l'image 1 signifie « masqué », l'image 0 signifie « affiché ». À l'adresse `0x00280BDC`, le nombre 1 devient 0.

**L'emplacement des thèmes.** Les thèmes sont conservés sur la carte SD, dans un dossier « ExtData » qui porte un numéro. La fonction située à `0x00220944` donne le numéro de la région : `2CC` pour le Japon, `2CD` pour les États-Unis, `2CE` pour l'Europe, et 0 pour toutes les autres régions. Avec 0, le menu des thèmes fonctionne, mais il utilise un dossier qu'aucun autre programme ne connaît. Trois instructions (`0x00220948`, `0x0022094C`, `0x0022095C`) remplacent ce numéro par `2CF`. C'est celui qu'[Anemone3DS](https://github.com/astronautlevel2/Anemone3DS) utilise pour les consoles coréennes : les thèmes que vous installez avec cette application apparaissent donc dans le menu HOME.

**Les textes.** Sur les 589 textes du menu HOME coréen, 147 sont vides. L'application les remplit en coréen.

## 4. Badges

L'écran des badges est complet dans le menu HOME coréen, et son bouton apparaît quand la carte SD contient des données de badges (ExtData `14D1`). Ce qui bloque, c'est une vérification à l'adresse `0x0026F524` : elle compare le NNID inscrit dans le fichier des badges à celui de la console. S'ils sont différents, **tous les badges sont retirés**. Une console sans NNID a le numéro 0 : des badges qui portent un autre numéro ne correspondent donc jamais.

Une instruction (`0x0026F54C`) est modifiée pour que le résultat soit toujours « identique ».

C'est aussi pour cela que le guide vous met en garde avant de désactiver les badges : le menu HOME d'origine refait alors cette vérification, et retire les badges si les numéros sont différents.

## 5. NNID et Miiverse

C'est la partie la plus volumineuse. Quatre programmes de la console coréenne et quatre programmes de la console américaine sont modifiés.

### 5.1 Les applications système manquantes

Il manque sept titres système à une console coréenne. L'application récupère les versions américaines sur le serveur de mise à jour de Nintendo, celui d'où viennent les mises à jour des consoles :

| Title ID | Contenu | Taille |
|---|---|---|
| `000400100002C000` | paramètres NNID | 5,0 Mo |
| `0004001B00018002` | pages des paramètres NNID | 3,1 Mo |
| `0004001B00018102` | pages que Miiverse affiche sans connexion | 0,9 Mo |
| `0004001B00018202` | caractères (polices) utilisés par les deux | 12,0 Mo |
| `000400300000BD02` | Miiverse | 4,9 Mo |
| `0004003000008B02` | publication sur Miiverse depuis un jeu | 1,2 Mo |
| `000400300000F602` | la planche à dessin | 0,8 Mo |

- Ils sont installés **sans modification**. Ils sont signés par Nintendo, et la console vérifie les signatures comme pour une mise à jour.
- L'application connaît le SHA-256 de la liste du contenu (TMD) de chaque titre. Tout ce qui est différent est refusé avant l'installation.
- L'application communique avec le serveur au moyen de son propre petit code HTTP, et non du service HTTP de la console. [Nimbus](https://github.com/PretendoNetwork/nimbus) modifie en effet ce service pour que les adresses de Nintendo mènent à Pretendo : le serveur de mise à jour serait donc introuvable.
- Les Paramètres de la console américains (`0004001000021000`) sont téléchargés aussi, mais seulement enregistrés sous forme de fichier. Une image en est extraite (voir 5.3), puis le fichier est supprimé. Ils ne sont jamais installés.

### 5.2 Menu HOME : le bouton Miiverse

Quand toutes les fonctions sont activées, le patch du menu HOME compte 233 enregistrements de 4 octets : 4 pour les thèmes, 1 pour les badges et 228 pour Miiverse. Il en faut autant parce qu'il n'y a pas seulement une vérification à changer : de petits morceaux de code manquent aussi pour la Corée.

- Le bouton du bas et son équivalent dans la fenêtre qui s'affiche par-dessus un jeu en pause sont masqués. Ces vérifications sont inversées.
- Deux tables indiquent quel programme correspond à quel bouton (`0x002254CC` et `0x0021E0CC`). La colonne coréenne reçoit les numéros des programmes américains pour Miiverse, la publication et les paramètres NNID.
- Il n'y avait pas de code pour toucher le bouton, appuyer sur A quand il est sélectionné, s'y déplacer avec la croix directionnelle ou afficher l'image sur l'écran supérieur. L'application place de courts morceaux de nouveau code par-dessus des fonctions qui ne sont jamais appelées dans le menu HOME coréen (entre `0x00221F34` et `0x002222F0`). L'espace libre à la fin du programme n'est pas utilisable : Luma3DS y met son propre code.
- Le menu HOME garde un numéro qui indique ce qu'il est en train d'ouvrir. Le numéro utilisé pour Miiverse (`0xD8`) sert aussi au raccourci vers les **paramètres de la console** dans les paramètres du menu HOME. Le bouton Miiverse laisse donc une marque en mémoire, et le nouveau code ne s'exécute que si elle est présente. Sinon, le code d'origine s'exécute sans changement.

### 5.3 Paramètres de la console : le cinquième bouton

Les Paramètres de la console ont une disposition à quatre boutons et une autre à cinq. Le fichier qui décrit la première page indique cinq, mais pour la Corée, le code ramène ce nombre à quatre. L'application annule ce changement :

| Adresse | Avant | Après |
|---|---|---|
| `0x00231C54` | 4 boutons | 5 boutons |
| `0x00231D34` | disposition `Top_D_01` | disposition `Top_D_02` |
| `0x00270D78` | pas de nom pour le cinquième bouton | son nom |
| `0x001D0F18` | ouvre le titre `2C200`, qui n'est jamais sorti | ouvre `2C000`, les paramètres NNID américains |
| `0x0019C058` | exige un contrat d'utilisation plus récent | voir 5.5 |

L'écran supérieur du menu HOME montre aussi un petit modèle des Paramètres de la console avec ses boutons. Luma3DS ne peut pas remplacer cette image (elle se trouve dans une partie appelée ExeFS). Le menu HOME est donc modifié pour ouvrir `banner_mset.bin` sur la carte SD, pour ce seul programme. Si le fichier n'y est pas, il utilise l'original. L'application crée ce fichier à partir du modèle américain à cinq boutons et de l'image du titre en coréen de votre propre console.

### 5.4 NS : lancer le bon programme

Les programmes s'appellent entre eux par un numéro court (AppID), par exemple `117` pour Miiverse. Au démarrage de la console, le module NS établit une table qui associe chaque numéro à un titre. Pour la Corée, les numéros de Miiverse et de la publication mènent aux titres japonais, qui ne sont pas présents. Quatre instructions sont modifiées pour lire la colonne américaine à la place (`luma/sysmodules/0004013000008002.ips`).

### 5.5 Les programmes américains : la langue coréenne

Les programmes américains s'attendent à une console américaine. Sur une console coréenne, ils cherchent des fichiers coréens qu'ils n'ont pas. Leurs patchs sont petits :

- **L'origine des pages.** Les pages se trouvent dans des titres de données séparés, que Luma3DS ne peut pas modifier. Les programmes sont donc modifiés pour chercher dans leur propre RomFS (`file:///rom:/`), où LayeredFS peut ajouter des fichiers. Une liste d'adresses autorisées, dans le programme, est modifiée de la même façon. L'application place ensuite les pages dans ce RomFS, avec des textes en coréen.
- **Le contrat d'utilisation.** Les programmes exigent la version 1.2 ou 1.3 du contrat d'utilisation du réseau de Nintendo. Une console coréenne ne peut enregistrer que « 1.0 accepté ». Sans modification, la question reviendrait à chaque fois et la connexion ne se ferait pas. Les programmes exigent maintenant la version 1.0. Si vous n'avez jamais accepté le contrat, la question vous est toujours posée.
- **Le type de clavier.** Pour un identifiant et un mot de passe, les programmes demandent les types de clavier 4 et 5, que le clavier coréen refuse. Ils reçoivent le type 3, celui des adresses e-mail. Les vérifications de l'identifiant et du mot de passe restent en place, et le mot de passe est toujours masqué.
- **La date en haut.** La police américaine ne contient pas de caractères coréens : le jour de la semaine restait donc vide. Les programmes utilisent maintenant la police coréenne de votre console.

**Deux programmes sans LayeredFS.** Dans la planche à dessin (`F602`) et l'écran de connexion (`E302`, déjà présent dans la console coréenne), Luma3DS ne trouve pas les emplacements dont il a besoin pour LayeredFS, et ces programmes se bloquent s'il y a un dossier `romfs`. Pour ces deux-là, les textes coréens se trouvent dans `code.ips` lui-même, avec un court morceau de code qui les met à la place des textes vides ou anglais.

### 5.6 Nimbus

Miiverse lui-même a fermé en 2017. [Pretendo Network](https://pretendo.network), géré par des fans, propose un service de remplacement, et Nimbus y connecte la console. Nimbus a lui aussi un `code.ips` pour Miiverse, mais Luma3DS n'en lit qu'un par titre. L'application **réunit** donc les deux :

- Les enregistrements identiques ne sont gardés qu'une fois.
- Si les deux veulent modifier le même emplacement de façon différente, l'application s'arrête et vous prévient.
- Le fichier de Nimbus est conservé sous le nom `nimbus_original.ips` et remis en place par **Remove all patches**.
- Si une version ultérieure de Nimbus écrase le fichier réuni, l'application le remarque et vous demande de réactiver la fonction.

### 5.7 Des caractères coréens pour les pages web

Miiverse et les paramètres NNID sont en partie des pages web, et leur navigateur ne lit que les polices TrueType. La police américaine n'a pas de caractères coréens, et nous n'avons pas le droit d'en fournir une. La police système coréenne de la console est faite d'images : chaque caractère est une petite image de 24 × 26 points en 16 niveaux de gris.

L'application transforme ces images en contours. Un point gris devient un carré en partie rempli, du côté de son voisin le plus foncé, puis le bord de la surface remplie est tracé. Le résultat est une police TrueType de 1,6 Mo. (Les pages refusent les polices de plus de 2,6 Mo environ.) Toutes les consoles qui ont la même police système obtiennent exactement le même fichier : son SHA-256 est donc vérifié lui aussi.

## 6. Aucun fichier de Nintendo : les règles de construction

Les fichiers finis contiennent des textes et des dispositions d'écran de Nintendo : ils ne peuvent donc pas être partagés. À la place, l'application contient `data/kit.bin` (149 Ko), une liste de règles de construction pour 276 fichiers. Chaque règle est une suite d'étapes de deux types :

```
copier   200 octets du fichier A de votre console, à partir de 1000
insérer  "테마 변경"                                (notre propre texte)
copier   le reste du fichier A
```

L'application lit l'original sur votre console, vérifie son SHA-256, suit les étapes et vérifie le SHA-256 du résultat. Chaque console obtient donc exactement les fichiers qui ont été testés, ou une erreur claire. `tools/make_kit.py` décrit le format.

## 7. Pourquoi GodMode9 est nécessaire une fois

Une vraie console ne laisse une application lire que ses propres fichiers. Si une application demande le RomFS du menu HOME, la réponse est l'erreur `D9004676`. (Les émulateurs ne font pas cette vérification.) [GodMode9](https://github.com/d0k3/GodMode9) s'exécute avant le démarrage du système et peut tout lire.

Le script `gm9/kor-feature-unlock.gm9` copie donc environ 7 Mo dans `3ds/kor-feature-unlock/source/`. Il ne fait que lire la NAND et n'écrit que dans ce dossier. Avant cela, il vérifie que le menu HOME coréen est présent.

Une console peut avoir deux systèmes, SysNAND et EmuNAND. L'application laisse un petit fichier (`emunand`) si elle a été lancée sur une EmuNAND. Le script cherche ce fichier et lit le même système. Si le menu HOME coréen n'y est pas, il cherche dans l'autre système et dans les autres EmuNAND. Il ne regarde pas la région dans `SecureInfo_A` : une console passée en région coréenne y garde son ancienne région, et Luma3DS fait lire `SecureInfo_C` à la place.

## 8. Ordre des opérations

1. Vérifier les versions, l'espace libre et Nimbus.
2. Installer les titres système manquants (seulement pour NNID et Miiverse).
3. Créer tous les fichiers dans `3ds/kor-feature-unlock/new/` et vérifier chacun d'eux. Si quelque chose échoue ici, rien n'a changé dans `luma/`.
4. Déplacer ce qui gêne dans `luma/` vers `3ds/kor-feature-unlock/backup/`, puis mettre en place les nouveaux dossiers.
5. Si un déplacement échoue, retirer ce qui a déjà été déplacé et remettre les anciens fichiers.

Chaque dossier créé par l'application contient `kor-feature-unlock.txt`. Le seul fichier en dehors d'un tel dossier, le patch de NS, est reconnu à son contenu. Seuls ces éléments sont supprimés par la suite, jamais les fichiers d'un autre mod. `log.txt` indique ce qui a été fait.

**Pourquoi le menu HOME a sept patchs.** Un titre ne peut avoir qu'un seul `code.ips`, mais il y a trois fonctions, chacune avec son propre bouton. L'application contient donc un patch fini pour chacune des sept combinaisons.

## 9. Ce qui reste, et comment revenir en arrière

**Remove all patches** retire de `luma/` tout ce que l'application a créé et remet en place ce qui s'y trouvait avant. Les sept titres américains restent dans la NAND, mais plus rien n'y mène.

Si le menu HOME ne démarre pas, maintenez SELECT enfoncé en allumant la console et désactivez **Enable game patching**. Les modifications ne se trouvent que sur la carte SD : les programmes d'origine s'exécutent donc de nouveau aussitôt.

## 10. Limites

- Uniquement pour le firmware coréen 11.16.0-42K. Une autre version a d'autres adresses.
- On ne peut pas créer de nouveau NNID sur une console coréenne. L'application permet seulement d'en associer un qui existe déjà.
- Ce qui a été testé sur une vraie console, et ce qui ne l'a pas été, est indiqué dans le [README](../../README.md#what-has-been-tested).
