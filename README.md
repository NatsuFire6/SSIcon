# 🖥️ SSIcon — Switch Show Icons

[🇫🇷 Français](#-français) | [🇬🇧 English](#-english)

---

# 🇫🇷 Français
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

---

# 🇬🇧 English

## Overview

**SSIcon (Switch Show Icons)** is a small Windows application that allows you to show or hide desktop icons using a global keyboard shortcut.

It runs in the background and lets you keep your desktop clean in seconds, without having to navigate through Windows context menus.

## Features

- Show or hide Windows desktop icons.
- Use a global keyboard shortcut, even when another application is active.
- Customize the shortcut if the default one is already in use.
- Save the custom shortcut across Windows restarts.
- Prevent multiple instances of the application from running simultaneously.
- Run quietly in the background.

## Usage

### First launch

When started for the first time, SSIcon runs in the background and attempts to register the default keyboard shortcut:

**`Ctrl + Alt + D`**

The first launch does not show or hide the desktop icons. It only starts the application and registers the shortcut.

### Using the shortcut

Once the application is running, press:

**`Ctrl + Alt + D`**

The desktop icons will alternate between visible and hidden.

The shortcut works even while you are using another application.

### Launching the application multiple times

If SSIcon is already running, launching the program again directly triggers the show/hide action.

A second application instance will not be created.

### Customizing the shortcut

If the default shortcut is already being used by another application, SSIcon opens a configuration window.

1. Hold the desired modifier keys (`Ctrl`, `Alt`, `Shift` or `Windows`).
2. Press the desired main key.
3. The new shortcut is saved automatically.

To exit without configuring a shortcut, press `Escape` or close the window.

Your custom shortcut will be saved for future launches.

## Starting automatically with Windows

To launch SSIcon automatically when Windows starts:

1. Press `Win + R`.
2. Enter `shell:startup`.
3. Press Enter to open the Startup folder.
4. Create a shortcut to `SSIcon.exe` inside this folder.

SSIcon will now start automatically every time Windows boots.

**Important:** automatic startup only launches the application in the background. It does not hide the desktop icons.

## Configuration

The custom keyboard shortcut is saved in:

`%APPDATA%\ToggleDesktopIcons.ini`

This file is automatically created or updated by the application.

## Technologies used

- **Language:** C++
- **API:** Windows API (Win32)
- **Keyboard shortcuts:** `RegisterHotKey`
- **Instance management:** Windows Mutex
- **Build system:** CMake
- **Compiler:** MinGW / GCC

## Building the project

The project can be built using **CLion** and **CMake**.

1. Open the project in CLion.
2. Select the `Release` configuration.
3. Run `Build > Rebuild`.
4. Find `SSIcon.exe` in the build output directory.

**Required operating system:** Windows.

## Privacy

SSIcon only uses the Windows `RegisterHotKey` API to monitor its assigned keyboard shortcut.

- The application does not capture keystrokes entered in other software.
- No typing history is recorded.
- Only the configured shortcut is used to trigger the action.

---

*SSIcon — A clean desktop, one keyboard shortcut away.*