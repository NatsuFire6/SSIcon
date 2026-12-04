# 🖥️ SSIcon — Switch Show Icons

**SSIcon** est une petite application Windows développée en C++ qui permet de masquer ou d'afficher rapidement les icônes du bureau Windows grâce à un raccourci clavier global.

Plus besoin de faire un clic droit sur le bureau, d'ouvrir le menu *Affichage*, puis de sélectionner *Afficher les éléments du bureau*. Une simple combinaison de touches suffit !

---

## ✨ Fonctionnalités

- **Afficher / masquer les icônes** du bureau Windows.
- **Raccourci clavier global** : fonctionne même lorsque tu utilises une autre application.
- **Raccourci personnalisable** : possibilité de choisir une autre combinaison si celle par défaut est déjà utilisée.
- **Sauvegarde automatique** : le raccourci choisi est conservé après le redémarrage de Windows.
- **Instance unique** : plusieurs lancements ne créent pas plusieurs processus en arrière-plan.
- **Démarrage discret** : l'application fonctionne en arrière-plan, sans fenêtre permanente.

## ⌨️ Utilisation

### 1. Premier lancement

Double-clique sur `SSIcon.exe`.

L'application démarre en arrière-plan et enregistre son raccourci clavier. Par défaut, celui-ci est :

<kbd>Ctrl</kbd> + <kbd>Alt</kbd> + <kbd>D</kbd>

Le premier lancement ne modifie pas l'affichage des icônes.

### 2. Afficher ou masquer les icônes

Une fois l'application active, utilise :

**Ctrl + Alt + D**

Les icônes du bureau sont alors affichées ou masquées.

Tu peux utiliser ce raccourci depuis n'importe quelle application.

### 3. Lancer une deuxième fois l'application

Si SSIcon fonctionne déjà en arrière-plan, un nouveau double-clic sur `SSIcon.exe` déclenche directement le changement d'affichage des icônes.

Aucun deuxième processus n'est créé.

### 4. Changer le raccourci clavier

Si le raccourci enregistré est déjà utilisé par une autre application, SSIcon ouvre une fenêtre de configuration.

Pour choisir un nouveau raccourci :

1. Maintiens une ou plusieurs touches modificatrices :
    - `Ctrl`
    - `Alt`
    - `Shift`
    - `Windows`
2. Appuie sur la touche principale souhaitée.
3. Le nouveau raccourci est automatiquement enregistré.

Le raccourci est sauvegardé et sera réutilisé lors des prochains lancements, y compris après un redémarrage de Windows.

**Exemple :** `Ctrl + Shift + X`

> Pour quitter la configuration sans enregistrer de raccourci, appuie sur `Échap`.

## 🚀 Démarrage automatique avec Windows

Tu peux configurer SSIcon pour qu'il démarre automatiquement à chaque ouverture de session Windows.

1. Appuie sur `Win + R`.
2. Entre la commande suivante :

   ```text
   shell:startup
   ```

3. Valide avec Entrée.
4. Crée un raccourci vers `SSIcon.exe` dans le dossier qui vient de s'ouvrir.

Au prochain démarrage de Windows, SSIcon se lancera automatiquement en arrière-plan.

Le lancement automatique ne modifie pas l'affichage des icônes.

## ⚙️ Configuration

Le raccourci clavier est sauvegardé dans le fichier :

```text
%APPDATA%\ToggleDesktopIcons.ini
```

Ce fichier contient les informations nécessaires pour restaurer la combinaison de touches au prochain lancement.

Il n'est pas nécessaire de le modifier manuellement.

## 🛠️ Technologies utilisées

- **C++** — Langage de programmation.
- **Win32 API** — Gestion des fenêtres, des messages Windows et des raccourcis clavier.
- **RegisterHotKey** — Enregistrement des raccourcis clavier globaux.
- **Windows Mutex** — Gestion d'une instance unique de l'application.
- **CMake** — Configuration et compilation du projet.
- **MinGW / GCC** — Compilation sous Windows.

## 📦 Compilation

Le projet peut être compilé avec CLion et CMake.

1. Ouvre le projet dans CLion.
2. Sélectionne la configuration `Release`.
3. Lance `Build → Rebuild Project`.
4. Récupère `SSIcon.exe` dans le dossier de compilation.

Le fichier exécutable peut ensuite être utilisé indépendamment de CLion.

## 📋 Prérequis

- Windows.
- Un clavier compatible avec les raccourcis Windows.
- Aucun logiciel supplémentaire nécessaire à l'utilisation normale de l'application.

## 🔒 Fonctionnement et confidentialité

SSIcon ne capture pas les frappes clavier saisies dans les autres applications.

Il utilise le mécanisme Windows `RegisterHotKey` pour recevoir uniquement la combinaison de touches qui lui a été attribuée.

Aucun historique de frappe n'est enregistré.

---

**SSIcon — Un bureau propre en un raccourci clavier.**