# Valex External Tools

## 🇫🇷 Français

### Description
Outils pour analyser et patcher les exécutables Valex External. Comprend un générateur de patterns et un patcher d'authentification.

### Version 100% Sans Signature
L'ancienne version utilisais des signatures qu'il fallait souvent mettre à jour mais maintenant, c'est entierement sans signature.

### Ou trouver le lien de téléchargement de *VALEX*
https://valex.io

### Outils inclus
- **pattern_generator.exe** - Genere des signatures si vous voulez sois mettre a jour l'ancien patcher sois si vous voulez essayer de faire le votre.
- **auth_patcher.exe** - Permet de bypass l'auth

### Fichiers inclus au téléchargement du dépot
- **old/** - Contient les anciennes versions des outils et patterns
- **Valex_External_16_12_2025.exe.i64** - Base de données IDA Pro 9.1 avec ~90% des fonctions << importantes >> renommées (authentification, vérifications, etc.) pour comprendre la logique complète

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
Tools to analyze and patch Valex External executables. Includes pattern generator and authentication patcher.

### Version 100% Without Signature
The old version used signatures that often needed to be updated but now it’s entirely without a signature.

### Where to find the download link for *VALEX*
https://valex.io

### Tools included
- **pattern_generator.exe** - Generate signatures if you want to update the old patch or if you want to try to do yours.
- **auth_patcher.exe** - Allows to bypass the auth

### Files included in the download of the deposit
- **old/** - Contains older versions of tools and patterns
- **Valex_External_16_12_2025.exe.i64** - IDA Pro 9.1 Database with ~90% of the < < major<> functions renamed (authentication, verifications, etc.) to understand the complete logic

### Compilation
```bash
build.bat
```

### Use

#### Pattern Generator
```bash
cd output
pattern_generator.exe <file.exe>
```
Example:
```bash
pattern_generator.exe Valex_External.exe
```

Generate `patterns.hpp` with:
- Patterns of unique signatures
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

Create `<name>.nizix.exe` with:
- Authentication bypass
- URLs replaced
- Checks disabled

### Features
- Console interface with colored gradients
- Automatic pattern detection (without hardcoded signatures)
- Intelligent wildcard generation
- Support PE64
- Obfuscation of the strings with skCrypt

---

## ⚠️ Disclaimer
For educational and research purposes only. Use responsibly.

---
**Created by https://nizzix.xyz - Free for life**
