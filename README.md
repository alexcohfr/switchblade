[![Switchblade, a small, sharp launcher](site/og.png)](https://anoma.ly/switchblade/)

# Switchblade

A small, sharp launcher for macOS, Windows and Linux, written in [Blood](https://github.com/anomalyco/blood). Press a key to open apps, find files, search your clipboard and get quick answers.

[Try it in your browser](https://anoma.ly/switchblade/), no install needed.

## Download

| Platform | |
| --- | --- |
| **macOS 15+**, Apple Silicon | [Disk image](https://anoma.ly/release/switchblade/desktop/stable/macos-arm64-dmg) · [Zip](https://anoma.ly/release/switchblade/desktop/stable/macos-arm64) |
| **Windows 11 x64** | [Installer](https://anoma.ly/release/switchblade/desktop/stable/windows-x64-setup) · [Zip](https://anoma.ly/release/switchblade/desktop/stable/windows-x64-zip) |
| **Linux x64**, Wayland or X11 | [AppImage](https://anoma.ly/release/switchblade/desktop/stable/linux-x64-appimage) · [DEB](https://anoma.ly/release/switchblade/desktop/stable/linux-x64-deb) · [RPM](https://anoma.ly/release/switchblade/desktop/stable/linux-x64-rpm) · [Executable](https://anoma.ly/release/switchblade/desktop/stable/linux-x64) |

The Mac app is signed and notarized, the Windows builds are Authenticode-signed, and both update themselves.

Linux needs glibc 2.38 or newer (`getconf GNU_LIBC_VERSION`). Make the AppImage or executable runnable with `chmod +x`, start `switchblade --background`, then bind a shortcut to `switchblade` in your compositor.


## What’s inside

- **Search:** apps, files, settings and commands, ranked by what you use most.
- **Answers:** type `20% off 150`, `72 F to C` or `3pm pst in est` and press Return to copy the result.
- **Clipboard history:** find a clip by app or by day, or queue several and paste them together. It stays in files only your account can read, and skips password managers.
- **Windows:** snap windows into place and switch between them.
- **Storage and Uninstall** (macOS): see what fills your disk, and remove apps with the files they leave behind.
- **Everyday tools:** emoji, snippets, Quicklinks, translation, weather and timers.
- **Extensions:** add commands with a text file, or write sandboxed WebAssembly plugins in Blood.
- **Command line:** script the launcher with `switchblade ctl`, or connect an agent with `switchblade mcp`.

> [!WARNING]
> Uninstall normally moves apps to the Trash, but Homebrew removals are permanent. The optional Deep Clean runs Homebrew’s `--zap`, which can also delete data that isn’t on the list you reviewed.

## Languages

The desktop launcher reads your UI language at startup. English is built in. For a supported language, it loads the matching text pack from the local data directory or downloads just that pack in the background. English commands, shortcuts and `ctl` identifiers keep working. Try `Wetter in Köln`, `2 kilómetros a metros` or `東京の天気`.

Available packs: Czech, Danish, Dutch, Finnish, French, German, Indonesian, Italian, Japanese, Korean, Norwegian Bokmål, Polish, Portuguese, Russian, Spanish, Swedish, Turkish, Ukrainian, Simplified Chinese and Traditional Chinese. Regional variants share a pack. Coverage varies: some prompts, dynamic messages and specialized queries still use English. French also has built-in translations and additional query support.

- Set `SWITCHBLADE_LANGUAGE=de` (or `fr-CA`, `zh-TW`, `en`, etc.) to override detection. On Linux, detection uses `LC_ALL`, `LC_MESSAGES`, then `LANG`.
- Set `SWITCHBLADE_LANGUAGE_DOWNLOAD=0` to use only built-in text and previously cached packs. Demo and headless modes default to English and never download packs.
- The pack request is a public HTTPS GET to `raw.githubusercontent.com` for the language code and a pinned revision of this fork. It sends no search text, filenames or clipboard contents. Switchblade checks the size and SHA-256 before use, including on every cache read. Missing or invalid packs leave the built-in text available. The next normal launch can retry.

### Français

Switchblade suit la langue du système au démarrage. Pour forcer le français ou l’anglais, lancez le programme avec `SWITCHBLADE_LANGUAGE=fr` ou `SWITCHBLADE_LANGUAGE=en`. Les démos utilisent l’anglais par défaut.

Dans la barre de recherche, essayez `météo à La Rochelle`, `72 °F en °C`, `500 Mo en Go`, `1 500 dollars en euros`, `15 % de 240`, `demain à 14h30` ou `minuteur 5 minutes`. En français, la virgule sépare les décimales et l’espace sépare les milliers. Utilisez `;` entre les arguments d’une fonction.

Validez une recherche météo avec Entrée pour consulter une ville sans remplacer votre lieu habituel. Pour changer le lieu enregistré, choisissez une ville dans Météo. Essayez aussi `:café` pour un émoji, `$AAPL` pour un cours boursier ou `traduire Bonjour en anglais` pour préparer une traduction à confirmer. Les commandes anglaises et les identifiants `switchblade ctl` restent disponibles.

Pour `définir bonjour`, macOS consulte en priorité le Multidictionnaire de la langue française s’il est installé, puis les dictionnaires anglais. Sous Windows et Linux, la saisie en français consulte uniquement le cache local. Validez avec Entrée pour chercher le mot dans le [Wiktionnaire](https://fr.wiktionary.org/) et afficher un aperçu de la première définition, avec les synonymes et l’étymologie disponibles.

## Build

```sh
git clone https://github.com/anomalyco/switchblade
cd switchblade
```

**macOS** on Apple Silicon, with the Xcode Command Line Tools:

```sh
./scripts/bootstrap.sh   # installs the pinned Blood compiler and a local signing certificate
./scripts/build.sh
./scripts/run.sh
```

**Linux x64**, with Clang, [wgpu-native](https://github.com/gfx-rs/wgpu-native) and the packages listed in the [release workflow](.github/workflows/release.yml):

```sh
./scripts/install-toolchain.sh linux-x86_64
./scripts/build-linux.sh   # builds .build/switchblade
```

**Windows 11 x64**, from Git Bash with LLVM, the MSVC Build Tools and the Windows SDK:

```sh
./scripts/install-toolchain.sh windows-x86_64
./scripts/build-windows.sh   # builds .build/win/switchblade.exe
```

To report a bug or suggest a feature, [open an issue](https://github.com/anomalyco/switchblade/issues). Pull requests are currently limited to collaborators.

## Docs

- [Deep links](docs/DEEP-LINKS.md)
- [Extensions](docs/EXTENSIONS.md)
- [WebAssembly plugins](docs/PLUGINS.md)
- [Moving from Raycast or Alfred](docs/MIGRATING-FROM-RAYCAST.md)
- [Syncing your settings](docs/SYNC.md)
- [Architecture](docs/ARCHITECTURE.md)

## License

[MIT](LICENSE)
