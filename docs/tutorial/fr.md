# 3DS KOR Feature Unlock

[한국어](ko.md) · [English](en.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · **Français** · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

Les 3DS coréennes n'ont ni thèmes, ni badges, ni identifiant Nintendo Network, ni Miiverse. Cette application les active directement sur la console, avec des textes en coréen.

![Turn everything on](../images/main-en.png) ![Done](../images/done-en.png)

- **Thèmes et badges** dans le menu HOME
- **Paramètres de l'identifiant Nintendo Network (NNID)** dans les Paramètres de la console
- **Miiverse** dans le menu HOME, avec le dessin. Il se connecte à Pretendo Network, un service géré par des fans, et non à Nintendo
- Pas besoin de PC. L'application crée tout à partir des fichiers de votre console et télécharge les applications système manquantes depuis le serveur de mise à jour officiel de Nintendo
- Chaque fonction s'active et se désactive séparément, et un seul bouton retire tous les patchs

## 1. Ce qu'il vous faut

- Une 3DS ou 2DS **coréenne**. L'application ne modifie pas les consoles d'autres régions
- **Luma3DS 13 ou plus récent** (custom firmware). Si vous ne l'avez pas encore, suivez d'abord [3ds.hacks.guide](https://3ds.hacks.guide/)
- **GodMode9** dans `luma/payloads`. Vous l'avez déjà si vous avez suivi [3ds.hacks.guide](https://3ds.hacks.guide/)
- La dernière version du système (11.16.0-42K)
- 24 Mo libres sur la carte SD
- Pour NNID et Miiverse, il faut en plus : le Wi-Fi, environ 36 Mo libres dans la mémoire de la console, [Nimbus](https://github.com/PretendoNetwork/nimbus/releases) et un compte Pretendo

## 2. Retirer d'abord les autres mods du menu HOME

**Vous utilisez [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) ou un autre patch de thèmes pour consoles coréennes ? Retirez-le avant de commencer.** Les deux utilisent le même dossier, `luma/titles/000400300000A902`. Ensemble, ils entrent en conflit et le menu HOME risque de ne plus démarrer.

1. Ouvrez la partie [How to uninstall ?](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-) sur la page de ce projet.
2. Méthode habituelle : supprimez le dossier que vous aviez copié, `luma/titles/000400300000A902`.
3. Si vous l'aviez installé sous forme de CIA, suivez la partie CIA de cette page. Dans ce cas, seul un script GodMode9 peut rétablir le menu HOME d'origine.

Si vous oubliez, l'application détecte les autres fichiers et vous prévient. Si vous continuez, elle les déplace dans `3ds/kor-feature-unlock/backup` et désactive ce mod. **Remove all patches** le remet en place.

![Retirer d'abord les autres mods du menu HOME](../images/warning-en.png)

## 3. Copier l'application et régler Luma3DS

1. Éteignez la console et insérez la carte SD dans votre PC. Téléchargez `3ds-kor-feature-unlock-v1.4.zip` depuis la page Releases, décompressez-le et copiez les dossiers `3ds` et `gm9` à la racine de la carte SD.
2. Remettez la carte SD dans la console. **Maintenez SELECT** enfoncé en allumant la console.
3. Dans le menu Luma3DS, activez **Enable game patching** et **Enable loading external FIRMs and modules**, puis appuyez sur START pour enregistrer.

## 4. La première fois : applications système, puis GodMode9

Une vraie console ne permet pas aux applications de lire les fichiers des autres applications système, comme le menu HOME. GodMode9 copie donc ces fichiers une fois sur la carte SD. D'ici là, l'application n'affiche que les boutons de cette section. Suivez les étapes ci-dessous dans l'ordre : ainsi, un seul passage par GodMode9 suffit.

![Step 1: Get the system apps](../images/prep-en.png)

1. Ouvrez le Homebrew Launcher et lancez **3DS KOR Feature Unlock**. Pour NNID et Miiverse, touchez **Step 1: Get the system apps**, puis **Continue** : l'application télécharge jusqu'à 32 Mo d'applications système depuis le serveur de Nintendo et les installe (Wi-Fi nécessaire). Si vous ne voulez que les thèmes et les badges, vous pouvez sauter cette étape.
2. Quittez l'application. Éteignez la console. **Maintenez START** enfoncé en la rallumant et choisissez **GodMode9** dans le menu de Luma3DS.
3. Appuyez sur le **bouton HOME**, choisissez **Scripts...**, puis **kor-feature-unlock**, et confirmez avec A.
4. Si GodMode9 demande l'autorisation d'écrire sur la carte SD, appuyez sur les boutons affichés. Le script n'a jamais besoin d'écrire dans la mémoire de la console (SysNAND) : si GodMode9 demande cette autorisation-là, annulez.
5. Quand **Done.** s'affiche, appuyez sur A. Appuyez de nouveau sur le bouton HOME et choisissez **Poweroff system**.
6. Rallumez la console et lancez l'application. Elle affiche maintenant les boutons des sections 5 et 6.

![La première fois : applications système, puis GodMode9](../images/gm9-en.png)

Le script ne fait que lire la mémoire de la console. Il écrit environ 7 Mo de copies sur la carte SD, dans `3ds/kor-feature-unlock/source`. Avant d'utiliser une copie, l'application vérifie qu'elle est identique à l'original.

Si vous sautez l'étape des applications système et activez NNID et Miiverse plus tard, l'application les installera à ce moment-là. Elle vous demandera alors de relancer le script une fois. Relancez aussi le script après chaque mise à jour du système. 

L'application et le script ne fonctionnent qu'avec le firmware coréen. Si vous utilisez une EmuNAND, lancez l'application une fois sur l'EmuNAND avant le script. Le script copiera alors les fichiers depuis l'EmuNAND. Une console passée en région coréenne devrait fonctionner aussi. La SysNAND et l'EmuNAND partagent le dossier `luma`. Pour NNID et Miiverse, gardez aussi la SysNAND à la dernière version du système : une version plus ancienne pourrait ne pas démarrer avec ces patchs. Les Paramètres de la console de la version américaine ne sont pas installés. L'application les enregistre seulement sous forme de fichier sur la carte SD, pour leur bannière, et supprime ce fichier une fois la copie terminée.

## 5. Thèmes et badges

1. Ouvrez le Homebrew Launcher et lancez **3DS KOR Feature Unlock**.
2. Touchez **Themes: Turn on**, puis **Continue**. Cela prend quelques secondes. Faites de même avec **Badges: Turn on** pour les badges.
3. Touchez **Restart the console**.
4. Ouvrez les paramètres du menu HOME (icône en haut à gauche). Le menu des thèmes s'y trouve maintenant.

La boutique de thèmes de Nintendo a fermé. Ajoutez vos propres thèmes avec [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS/releases) et vos propres badges avec [GYTB](https://github.com/MechanicalDragon0687/GYTB/releases). GYTB nécessite un identifiant Nintendo Network associé à la console.

## 6. Tout activer, avec NNID et Miiverse

> **On ne peut pas créer de nouvel identifiant sur une console coréenne.** Nous avons essayé sur une vraie console : cela a échoué avec les erreurs 022-5432 et 022-2402. Créez le compte sur le site [pretendo.network](https://pretendo.network/account/register), puis contentez-vous de l'associer sur la console.

1. Créez un compte Pretendo sur [pretendo.network](https://pretendo.network/account/register). Faites-le vous-même et ne communiquez votre mot de passe à personne.
2. Installez [Nimbus](https://github.com/PretendoNetwork/nimbus/releases), lancez-le une fois, choisissez **Pretendo** et attendez la fin de l'opération.
3. Lancez **3DS KOR Feature Unlock** et touchez **Turn everything on**, puis **Continue**.
4. Patientez. Cela prend quelques minutes. N'éteignez pas la console.
5. Touchez **Restart the console**.
6. Ouvrez les Paramètres de la console, touchez le bouton de l'identifiant Nintendo Network, choisissez `만들어 둔 ID 등록` (associer un identifiant existant) et saisissez les informations de votre compte.
7. Ouvrez Miiverse avec son icône verte dans le menu HOME.

**Si l'erreur 022-5432 apparaît quand vous associez le compte ou ouvrez Miiverse,** essayez ceci : passez sur **Nintendo** dans Nimbus et ouvrez une fois le Nintendo eShop. Une erreur dans l'eShop n'a pas d'importance. Revenez ensuite sur **Pretendo** dans Nimbus et reconnectez-vous. Cela a réglé le problème pour un utilisateur.

Le contrat d'utilisation affiché pendant la configuration vient du serveur Pretendo. Il est proposé en English, Español et Français, mais pas encore en coréen. Après une mise à jour de Nimbus, l'application peut indiquer qu'il faut réactiver NNID et Miiverse : touchez alors encore une fois **Turn everything on**. Pour n'activer que NNID et Miiverse, touchez **NNID and Miiverse: Turn on** au lieu de **Turn everything on**.

## 7. Désactiver des fonctions ou supprimer tous les patchs

Quand une fonction est activée, son bouton affiche **Turn off**. Touchez-le, puis **Continue**, et redémarrez : seule cette fonction est désactivée. **Remove all patches** désactive tout et remet en place vos anciens fichiers. Les applications système téléchargées depuis le serveur de Nintendo restent dans la console. Elles sont invisibles et sans danger.

Si les badges sont désactivés et que le NNID de la console n'est pas celui avec lequel ils ont été obtenus, le menu HOME retire tous les badges placés. Pour conserver la disposition de vos badges, sauvegardez d'abord l'ExtData `14D1` avec Checkpoint.

## 8. En cas de problème

**Le menu HOME ne démarre pas**  
Éteignez la console. Allumez-la en maintenant SELECT enfoncé, désactivez Enable game patching et appuyez sur START. Le menu HOME démarre alors sans modifications. Utilisez ensuite Remove all patches dans l'application.

**La console n'arrive même pas jusqu'au menu HOME**  
Insérez la carte SD dans un PC et supprimez `luma/sysmodules/0004013000008002.ips`.

**Tout est activé, mais rien n'a changé**  
Vérifiez les deux réglages de Luma3DS (section 3). L'application indique leur état sur l'écran supérieur.

**L'application indique que le menu HOME n'est pas l'original**  
Un menu HOME personnalisé a été installé sous forme de CIA. Retirez-le d'abord (voir la section 2).

**L'application indique qu'un fichier copié n'est pas l'original**  
Relancez le script GodMode9 (section 4). Si le message persiste, une application système de la console a été remplacée, par exemple par un menu HOME personnalisé installé sous forme de CIA. Voir la section 2.

**L'application indique que la police coréenne n'est pas celle d'origine**  
Une autre police a été installée par-dessus la police coréenne de la console, par exemple une police coréenne et japonaise combinée. **Keep the current font** crée les lettres des pages web à partir de la police présente et ne touche pas à la mémoire de la console. **Restore the original font** télécharge la police de Nintendo depuis son serveur de mise à jour et l'installe à la place (Wi-Fi requis, fonction en test). Avant cela, sauvegardez la NAND et chargez la console ; ensuite, redémarrez-la. Si l'application demande de ne pas éteindre la console, laissez-la allumée et appuyez sur le bouton pour réinstaller la police.

**L'application indique qu'elle a téléchargé la police coréenne d'origine**  
La police coréenne de la console a été remplacée ou est illisible. L'application enregistre celle d'origine, depuis le serveur de Nintendo, sur la carte SD. La police de la console n'est pas modifiée. Relancez le script GodMode9 (section 4), puis touchez de nouveau le même bouton dans l'application.

**GodMode9 affiche « Not found in this console »**  
Lancez d'abord l'application et touchez **NNID and Miiverse: Turn on** : elle installe les applications système manquantes. Relancez ensuite le script.

**Le téléchargement échoue**  
Vérifiez le Wi-Fi et l'espace libre, puis touchez de nouveau Turn everything on. L'application reprend en téléchargeant ce qui manque.

## 9. Consoles testées

Les essais sur de vraies consoles ont été faits uniquement avec :

| Console | Version du système | Luma3DS | Ce qui a été testé |
|---|---|---|---|
| Ancienne 3DS (Corée) | 11.16.0-42K | 13.5 | **Avec cette application elle-même**, en passant par l'étape de copie GodMode9 et Turn everything on : thèmes, badges, paramètres NNID avec un identifiant existant, Miiverse avec le dessin. Également testés : l'activation et la désactivation de chaque fonction avec son propre bouton, et Remove all patches. L'EmuNAND n'a pas été essayée sur une vraie console |

**Rien d'autre n'a été testé sur une vraie console.** Les autres régions, modèles et versions ont au mieux été essayés dans un émulateur ou par simulation. Faites d'abord une sauvegarde de la carte SD, et ouvrez une issue pour nous dire comment cela s'est passé. La réparation automatique ajoutée dans la version 1.1 n'a été testée que sur PC, pas sur une console.
