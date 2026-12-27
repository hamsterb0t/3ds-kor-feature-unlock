[English](../../README.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · **Français** · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

# 3DS KOR Feature Unlock

Les 3DS coréennes n'ont ni thèmes, ni badges, ni identifiant Nintendo Network, ni Miiverse. Cette application les active directement sur la console, avec des textes en coréen.

**[Guide pas à pas](../tutorial/fr.md)** : installation et utilisation, avec des images. L'application elle-même est en coréen et en anglais.

| Page principale | Terminé |
|---|---|
| ![Main page](../images/main-en.png) | ![Done](../images/done-en.png) |

Captures faites sur une vraie 3DS coréenne. L'identifiant et le pseudo sont masqués :

| Miiverse dans le menu HOME | Réglages des thèmes et des badges | Démarrage de Miiverse |
|---|---|---|
| ![Miiverse in the HOME Menu](../images/real-home.png) | ![Themes and badges](../images/real-home-settings.png) | ![Miiverse](../images/real-miiverse.png) |
| **Bouton NNID dans les Paramètres de la console** | **Paramètres NNID** | **Communautés Miiverse** |
| ![System Settings](../images/real-settings.png) | ![NNID settings](../images/real-nnid.png) | ![Miiverse communities](../images/real-miiverse-communities.png) |

> [!IMPORTANT]
> **Retirez d'abord [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) et les autres mods du menu HOME ou patchs de thèmes.** Ils utilisent le même dossier (`luma/titles/000400300000A902`) : ils entrent donc en conflit et le menu HOME risque de ne plus démarrer. Suivez [les instructions de désinstallation de ce projet](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-), même si vous l'aviez installé autrefois sous forme de CIA.

> [!IMPORTANT]
> **On ne peut pas créer de nouvel identifiant sur une console coréenne.** Sur notre console, cela a échoué avec les erreurs 022-5432 et 022-2402. Créez d'abord un compte Pretendo sur [pretendo.network](https://pretendo.network/account/register), puis associez-le sur la console.

> [!NOTE]
> **La première fois, il faut passer une fois par GodMode9.** Sur une vraie console, une application ne peut pas lire les fichiers des autres applications système, comme le menu HOME. L'application commence donc par deux étapes : **Step 1: Get the system apps** (pour NNID et Miiverse) et **Step 2: GodMode9**, qui explique comment copier les fichiers avec le script fourni. Le script lit seulement la mémoire de la console et enregistre les copies sur la carte SD. Dans cet ordre, GodMode9 ne sert qu'une seule fois. Voir la section 4 du guide.

## Fonctions

- **Thèmes et badges** dans le menu HOME
- **Paramètres de l'identifiant Nintendo Network** dans les Paramètres de la console
- **Miiverse** dans le menu HOME, avec le dessin. Il se connecte au [Pretendo Network](https://pretendo.network), géré par des fans, et non à Nintendo
- Tout est créé sur votre console à partir de ses propres fichiers, copiés une seule fois avec GodMode9. Les applications système manquantes viennent directement du serveur de mise à jour officiel de Nintendo
- Chaque fonction a son propre bouton pour l'activer ou la désactiver : **Themes**, **Badges**, **NNID and Miiverse**. **Turn everything on** active les trois
- **Remove all patches** supprime tous les patchs avec un seul bouton. Si un autre mod gênait, il est conservé dans un dossier de sauvegarde et remis en place à ce moment-là

## Installation en bref

1. Il vous faut une console **coréenne** avec le firmware coréen 11.16.0-42K, [Luma3DS](https://github.com/LumaTeam/Luma3DS) 13 ou plus récent et [GodMode9](https://github.com/d0k3/GodMode9) 2.1.1 ou plus récent. (SysNAND ou EmuNAND de Luma3DS : l'application et le script GodMode9 utilisent la NAND sur laquelle l'application a été lancée en dernier, et s'arrêtent sur tout autre firmware. Une console passée en région coréenne devrait fonctionner aussi.)
2. Retirez les autres mods du menu HOME (voir plus haut).
3. Téléchargez le zip depuis **Releases** et copiez `3ds` et `gm9` à la racine de la carte SD.
4. Allumez la console en maintenant SELECT, activez **Enable game patching** et **Enable loading external FIRMs and modules**, puis appuyez sur START.
5. Pour NNID et Miiverse : créez un compte Pretendo sur le site, installez [Nimbus](https://github.com/PretendoNetwork/nimbus) et lancez-le une fois.
6. Ouvrez **3DS KOR Feature Unlock** depuis le Homebrew Launcher. Pour NNID et Miiverse, touchez **Step 1: Get the system apps** : l'application télécharge jusqu'à 32 Mo depuis le serveur de mise à jour de Nintendo (y compris les Paramètres de la console de la version américaine, enregistrés seulement sous forme de fichier sur la carte SD pour leur bannière de l'écran du haut avec le bouton NNID : ils ne sont jamais installés, et le fichier est supprimé après la copie). Si vous ne voulez que les thèmes et les badges, passez cette étape.
7. Copiez une fois les fichiers de la console : allumez-la en maintenant START, choisissez GodMode9, appuyez sur HOME, puis **Scripts...** › **kor-feature-unlock**. Éteignez ensuite la console.
8. Rouvrez l'application et choisissez **Turn everything on**, ou activez les fonctions une par une avec les boutons **Themes: Turn on**, **Badges: Turn on** et **NNID and Miiverse: Turn on**. Redémarrez ensuite la console.

## Ce qui est modifié

| Emplacement | Contenu | Après **Remove all patches** |
|---|---|---|
| Carte SD, `luma/` | patchs et textes coréens pour le menu HOME, les Paramètres de la console et Miiverse | supprimés ; vos anciens fichiers sont remis en place |
| Carte SD, `3ds/kor-feature-unlock/source` | copies des fichiers de la console, faites par le script GodMode9 | restent. Vous pouvez supprimer le dossier |
| Mémoire de la console (NAND), uniquement avec NNID et Miiverse | jusqu'à sept petites applications système de la console américaine, non modifiées et signées par Nintendo | restent. Elles n'apparaissent nulle part et ne gênent pas |

Si le menu HOME ne démarre pas : allumez la console en maintenant SELECT, désactivez **Enable game patching** et appuyez sur START. Si la console n'arrive même pas jusqu'au menu HOME, supprimez `luma/sysmodules/0004013000008002.ips` sur un PC.

## Ce qui a été testé

| Console | Version du système | Luma3DS | Éléments testés |
|---|---|---|---|
| Ancienne 3DS (Corée) | 11.16.0-42K | 13.5 | **Cette application elle-même**, sur la SysNAND : Step 1, l'étape de copie dans GodMode9 2.1.1 et **Turn everything on** ; thèmes, badges, paramètres NNID avec un identifiant existant, Miiverse avec le dessin (avec Nimbus 2.2.0 et GYTB 1.0). Également testés : l'activation et la désactivation de chaque fonction avec son propre bouton, et **Remove all patches** |

Les textes affichés par l'application ont été révisés après ces tests. Les nouveaux textes n'ont été vérifiés que dans un émulateur.

**Rien d'autre n'a été testé sur une vraie console.** Cela concerne notamment :

- une EmuNAND, une console passée en région coréenne, et l'arrêt sur un firmware non coréen. Pour ces trois cas, seul le script GodMode9 a été exécuté, dans une simulation sur PC
- les modèles New 3DS et 2DS, et les autres versions du système ou de Luma3DS
- la publication sur Miiverse depuis un jeu

Faites une sauvegarde de la carte SD et, si possible, de la NAND. Si vous essayez l'application, ouvrez une issue pour nous dire comment cela s'est passé.

## Aucun fichier de Nintendo

Ni ce dépôt ni le téléchargement ne contiennent de programmes, d'images ou de polices de Nintendo. (Les captures d'écran montrent seulement l'aspect sur une console.) `data/kit.bin` contient nos textes coréens, nos modifications de code et la liste des parties à copier depuis les fichiers de la console. Chaque fichier d'origine est vérifié avant d'être utilisé, et chaque résultat l'est ensuite. Merci de ne pas partager les fichiers créés par l'application ni les copies de `3ds/kor-feature-unlock/source`, et de ne pas les joindre à des issues.

## Fonctionnement

Pourquoi ces fonctions sont cachées sur les consoles coréennes, ce que change chaque patch, et comment les fichiers sont créés sans inclure ceux de Nintendo.

**[Lire les explications](../how-it-works/fr.md)**

## Pour les développeurs

Voir [docs/BUILD.md](../BUILD.md) (en anglais).

| Dossier | Contenu |
|---|---|
| `source/` | l'application |
| `data/` | les règles de création des fichiers, avec les textes coréens |
| `gm9/` | le script GodMode9 qui copie les fichiers de la console, créé par `tools/make_gm9.py` |
| `tools/` | création des règles et préparation de l'archive à publier |
| `tests/` | tests à exécuter sur PC |

## Licence

[MIT License](../../LICENSE). Les bibliothèques ont leurs propres licences : [THIRD_PARTY.md](../../THIRD_PARTY.md).

Ceci est un projet de fans non officiel. Il n'est ni créé ni pris en charge par Nintendo ou Pretendo. Nintendo 3DS et Miiverse sont des marques de Nintendo. Utilisez-le à vos propres risques et gardez une sauvegarde.
