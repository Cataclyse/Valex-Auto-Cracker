# Valex External Tools

## 🇫🇷 Français

### Description
Outils pour analyser et patcher les exécutables Valex External. Comprend un générateur de patterns et un patcher d'authentification.

### ✨ Version 100% Sans Signature
Cette version utilise une détection **100% sans signature hardcodée**, ce qui signifie qu'elle est **presque toujours à jour** automatiquement, sauf en cas de changement majeur dans la structure du programme.

### Download
https://valex.io

### Outils inclus
- **pattern_generator.exe** - Génère des signatures de patterns pour bypass
- **auth_patcher.exe** - Patch l'authentification des exécutables Valex

### 📂 Fichiers inclus
- **old/** - Contient les anciennes versions des outils et patterns
- **Valex_External_16_12_2025.exe.i64** - Base de données IDA Pro 9.1 avec ~90% des fonctions renommées (authentification, vérifications, etc.) pour comprendre la logique complète

### Compilation
```bash
build.bat
```

### Utilisation

#### Pattern Generator
```bash
cd output
pattern_generator.exe <fichier.exe>
```
Exemple:
```bash
pattern_generator.exe Valex_External.exe
```

Génère `patterns.hpp` avec:
- Patterns de signatures uniques
- Adresses RVA et offsets
- Commentaires ASM dynamiques
- Méthodes de bypass détaillées

#### Auth Patcher
```bash
cd output
auth_patcher.exe <fichier.exe>
```
Exemple:
```bash
auth_patcher.exe Valex_External.exe
```

Crée `<nom>.nizix.exe` avec:
- Bypass d'authentification
- URLs remplacées
- Vérifications désactivées

### Fonctionnalités
- Interface console avec gradients colorés
- Détection automatique des patterns (sans signatures hardcodées)
- Génération de wildcards intelligente
- Support PE64
- Obfuscation des strings avec skCrypt

---

## 🇺🇸 English

### Description
Tools for analyzing and patching Valex External executables. Includes pattern generator and authentication patcher.

### ✨ 100% Signature-Free Version
This version uses **100% signature-free detection**, meaning it's **almost always up-to-date** automatically, unless there's a major structural change in the program.

### Download
https://valex.io

### Included Tools
- **pattern_generator.exe** - Generates pattern signatures for bypassing
- **auth_patcher.exe** - Patches authentication in Valex executables

### 📂 Included Files
- **old/** - Contains old versions of tools and patterns
- **Valex_External_16_12_2025.exe.i64** - IDA Pro 9.1 database with ~90% of functions renamed (authentication, checks, etc.) to fully understand the logic

### Building
```bash
build.bat
```

### Usage

#### Pattern Generator
```bash
cd output
pattern_generator.exe <file.exe>
```
Example:
```bash
pattern_generator.exe Valex_External.exe
```

Generates `patterns.hpp` with:
- Unique signature patterns
- RVA addresses and offsets
- Dynamic ASM comments
- Detailed bypass methods

#### Auth Patcher
```bash
cd output
auth_patcher.exe <file.exe>
```
Example:
```bash
auth_patcher.exe Valex_External.exe
```

Creates `<name>.nizix.exe` with:
- Authentication bypass
- Replaced URLs
- Disabled checks

### Features
- Colored gradient console interface
- Automatic pattern detection (no hardcoded signatures)
- Smart wildcard generation
- PE64 support
- String obfuscation with skCrypt

---

## 📁 Output Structure
```
output/
├── pattern_generator.exe
├── auth_patcher.exe
└── patterns.hpp (generated)
```

## 🛠️ Requirements
- Windows 10/11
- MinGW-w64 (for building)
- Target executable file
- IDA Pro 9.1 (for .i64 database)

## ⚠️ Disclaimer
For educational and research purposes only. Use responsibly.

---
**Created by https://nizzix.xyz - Free for life**