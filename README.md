# Hexasort 3D (C + Raylib)

> 🇬🇧 **English** | 🇹🇷 [Türkçe açıklama için aşağı kaydırın](#-türkçe)

<p align="center">
  <img src="assets/screenshots/in-game.png" alt="Hexasort 3D Gameplay" width="720">
</p>

<p align="center">
  <a href="https://muzaffermut.github.io/hexasort-3d-c-raylib/">
    <img src="https://img.shields.io/badge/%E2%96%B6_PLAY_LIVE_DEMO-In_Browser_(No_Download)-2ea44f?style=for-the-badge" alt="Play Live Demo in Browser">
  </a>
  <br>
  <sub>No installation or download required — runs directly in your browser via WebAssembly. (<a href="https://muzaffermut.github.io/hexasort-3d-c-raylib/">Open Demo</a>)</sub>
</p>

## About the Project & Motivation
When I started building this 3D Hexa Sort game using **C** and **Raylib**, my goal was never to create a visually or logically flawless commercial product. My primary motivation was to explore the raw capabilities of C and put my **Data Structures** knowledge—specifically `structs`, **manual memory management**, **pointers**, **sorting**, and **listing**—into real-world practice.

The core game logic and C architecture were written **100% by hand without any AI assistance**. It represents a Computer Engineering student's hands-on attempt to build a custom, pseudo-Object-Oriented architecture in a procedural language from the ground up. *(Note: CMake packaging, repository structure, and the WebAssembly/GitHub Pages wrapper were added later for publishing.)*

### Technical Challenges & Learnings
* **Memory Management & Pointer Architecture:** The biggest challenge was optimizing memory allocation and designing the `struct` hierarchies and pointer connections needed to access and manipulate game states reliably. It was a tough process—one that had me knocking on my university professor's door multiple times—but the experience I gained in understanding how memory behaves under the hood was well worth it.
* **Intentional Trade-offs:** Because my main focus was mastering software architecture and low-level coding mechanics, I deliberately skipped spending time on dynamic map generation or clean neighbor-checking algorithms. You will clearly see plenty of hardcoded `if-else` blocks for neighbor checks, rough edge cases, and unconventional variable names throughout the code.

### Current State & Roadmap (Spoiler: It's Done!)
The game is currently playable on its default map with core mechanics intact:
* Custom struct-based OOP-like state management
* Easy (5 colors) & Hard (6 colors) difficulty modes
* Automatic color matching/stacking on adjacent cells and clearing at 20+ blocks (40 points to win)
* Free 3D FPS camera inspection

**Known Limitations:**
* There is no "Restart" function in-game (you need to close and relaunch the executable).
* Maps are static, and neighbor checks rely on brute-force `if-else` chains rather than graph/grid math.
* Visual animations, polish, and strict code refactoring are missing.

**Will I fix these?** To be completely honest: **no.** This project has already served its exact purpose. I practiced, struggled with pointers, learned how things actually work in memory, and moved on to new challenges.

---

## Screenshots

<table>
  <tr>
    <td align="center"><strong>Main Menu</strong></td>
    <td align="center"><strong>In-Game</strong></td>
    <td align="center"><strong>Game Over</strong></td>
  </tr>
  <tr>
    <td align="center"><img src="assets/screenshots/menu.png" alt="Main Menu" width="260"></td>
    <td align="center"><img src="assets/screenshots/in-game.png" alt="In-Game" width="260"></td>
    <td align="center"><img src="assets/screenshots/lose-screen.png" alt="Lose Screen" width="260"></td>
  </tr>
</table>

---

## How to Play & Controls

> **Note:** In-game UI labels and status messages are partially in Turkish (e.g., `KOLAY` = Easy, `ZOR` = Hard, `LOBIYE DON` = Return to Lobby).

1. On the start screen, choose **KOLAY** (Easy - 5 colors) or **ZOR** (Hard - 6 colors).
2. **Left Click** a stack in the bottom slots (`Baseler`), then **Left Click** an empty hexagon cell on the board to place it.
3. Adjacent cells with matching top colors automatically merge their blocks together.
4. When a stack has **20 or more** consecutive matching blocks on top, it clears and adds to your score. Reach **40 points** to win; if all 14 board cells fill up, the game ends.

### Gameplay
| Input | Action |
| :--- | :--- |
| **Left Click** | Select block stack / base or target cell |
| **Right Click** | Toggle free 3D camera mode |
| **ESC** | Exit game |

---

## Configuration (`src/main.c`)

Gameplay rules and display constants can be customized at the top of [src/main.c](src/main.c):

| Constant / Variable | Default | Description |
| :--- | :--- | :--- |
| `REMOVEBLOCK_AMOUNT` | `20` | Minimum consecutive same-color blocks on top required to clear a stack and earn points |
| `FINISH_SCORE` | `40` | Target score required to win (`YOU WIN`) |
| `BASE_AMOUNT` | `3` | Number of bottom distribution slots |
| `screenWidth` / `screenHeight` | `1920` / `1080` | Window resolution (fullscreen is toggled via `ToggleFullscreen()` in `main()`) |
| `SetTargetFPS(...)` | `144` | Frame rate limit |

> After modifying any value in `src/main.c`, rebuild the project with `cmake --build build`.

---

## Build & Run

> **Just want to play without building?** Try the **[live browser demo](https://muzaffermut.github.io/hexasort-3d-c-raylib/)** (no download required) or download the standalone Windows binary from [Releases](https://github.com/MuzafferMut/hexasort-3d-c-raylib/releases).

### Requirements
* A C compiler (`GCC` / `MinGW-w64`, `Clang`, or `MSVC`)
* [CMake](https://cmake.org/) 3.14 or higher
* Internet connection on the first build (CMake automatically fetches Raylib v5.5)

### Windows (MinGW / w64devkit)
```powershell
cmake -B build -G "MinGW Makefiles"
cmake --build build
.\build\hexasort.exe
```

### Linux / macOS
```bash
cmake -B build
cmake --build build
./build/hexasort
```

## Project Structure
```text
hexasort-3d-c-raylib/
├── .github/
│   └── workflows/
│       └── deploy-web.yml
├── assets/
│   ├── screenshots/
│   │   ├── in-game.png
│   │   ├── lose-screen.png
│   │   └── menu.png
│   ├── logo.ico
│   └── resource.rc
├── src/
│   └── main.c
├── web/
│   └── shell.html
├── CMakeLists.txt
├── .gitignore
├── LICENSE
└── README.md
```

---

## 🇹🇷 Türkçe

> 🎮 **İndirmeden ve kurulum yapmadan doğrudan tarayıcıda oyna:** **[Canlı Web Demosunu Aç](https://muzaffermut.github.io/hexasort-3d-c-raylib/)** *(veya [Releases](https://github.com/MuzafferMut/hexasort-3d-c-raylib/releases) bölümünden hazır Windows `.exe` sürümünü indir)*

### Proje Hakkında ve Motivasyon
**C dili** ve **Raylib (v5.5)** kullanarak geliştirdiğim bu 3 boyutlu altıgen blok sıralama (Hexa Sort) oyununu yaparken görsel veya mantıksal olarak kusursuz bir ürün ortaya çıkarmak gibi bir amacım yoktu. Asıl motivasyonum C dilinin imkanlarını tecrübe etmek; üniversitedeki **Veri Yapıları (Data Structures)** dersinden edindiğim `struct`, **bellek yönetimi**, **pointer bağlantıları**, **sorting** ve **listing** bilgimi pratiğe döküp geliştirmekti.

Oyunun çekirdek mantığı ve C mimarisi **hiçbir yapay zeka (AI) desteği alınmadan, tamamen elle yazılmıştır.** Bir yazılım öğrencisinin prosedürel bir dilde kendi "Object-Oriented" benzeri mimarisini sıfırdan kurma girişimidir. *(Not: CMake paketlemesi, klasör düzeni ve WebAssembly/GitHub Pages uyarlaması yalnızca yayınlama aşamasında eklenmiştir.)*

### Teknik Zorluklar ve Kazanımlar
* **Bellek Yönetimi ve Pointer Mimarisi:** Teknik tarafta beni en çok zorlayan kısım bellek yönetiminin kusursuz çalışması ve bellekteki verilere ulaşabilmek için gerekli `struct` yapıları ile pointer bağlantılarını kurmaktı. Üniversite hocamın kapısını defalarca çalmama sebep olan bu süreç, işin mutfağını öğrenmem açısından bana çok büyük bir tecrübe kazandırdı.
* **Bilinçli Tercihler:** Projedeki asıl odağım yazılım mimarisine hakimiyet ve kod becerilerimi geliştirmek olduğu için harita tasarımı, dinamik komşuluk algoritmaları veya temiz kod standartları gibi kısımlara özellikle vakit ayırmadım. Kodun içinde komşuluk kontrolleri için yazılmış uzun `if-else` bloklarını ve yer yer standart dışı değişken isimlerini açıkça görebilirsiniz.

### Mevcut Durum ve Gelecek Planı
Oyun şu an mevcut haritada temel kurallarıyla oynanabilir durumda:
* Kolay (5 renk) ve Zor (6 renk) oyun modları
* Yan yana gelen aynı renkteki yığınların birleşmesi ve 20+ blokta temizlenerek puan kazandırması (40 puanda kazanma)
* Sağ tık ile sahneyi gezebileceğiniz serbest 3D kamera kontrolü

**Bilinen Eksikler:**
* Oyun içi yeniden başlatma (Restart) fonksiyonu bulunmuyor; tekrar oynamak için kapatıp açmak gerekiyor.
* Haritalar dinamik değil ve komşuluk kontrolleri matematiksel bir grid yapısı yerine `if-else` bloklarıyla çözüldü.
* Görsel animasyonlar, cilalama ve kod refaktöring eksik.

**Peki bunları düzeltecek miyim?** Dürüst olmak gerekirse: **Hayır.** Bu proje benim için asıl amacına hizmet etti ve görevini tamamladı. Pratik yaptım, hatalarla boğuştum, öğrendim ve yeni projelere geçtim.

### Nasıl Oynanır?
1. Açılış ekranında **KOLAY** (5 renk) veya **ZOR** (6 renk) seviyesini seçin.
2. Alt kısımdaki slotlardan bir blok yığınını **Sol Tık** ile seçin, ardından tahtadaki boş bir altıgen hücreye **Sol Tık** yaparak yerleştirin.
3. Komşu hücrelerin en üstündeki renkler eşleşirse yığınlar otomatik olarak birleşir.
4. Bir hücrenin üstünde **20 veya daha fazla** aynı renk blok biriktiğinde temizlenir ve puan eklenir. **40 puana** ulaştığınızda kazanırsınız; 14 hücrenin tamamı dolarsa oyun biter.

### Kontroller
| Girdi | İşlev |
| :--- | :--- |
| **Sol Tık** | Blok grubu / taban veya hedef hücre seçimi |
| **Sağ Tık** | Serbest 3D kamera modunu aç / kapat |
| **ESC** | Oyundan çık |

### Yapılandırma / Oyun Ayarları (`src/main.c`)
Oyunun kurallarını ve pencere ayarlarını [src/main.c](src/main.c) dosyasının üst kısmından değiştirebilirsiniz:

| Sabit / Değişken | Varsayılan | Açıklama |
| :--- | :--- | :--- |
| `REMOVEBLOCK_AMOUNT` | `20` | Bir yığının temizlenip puan vermesi için üst üste gereken en az aynı renk blok sayısı |
| `FINISH_SCORE` | `40` | Oyunu kazanmak için ulaşılması gereken hedef puan (`YOU WIN`) |
| `BASE_AMOUNT` | `3` | Alt kısımdaki başlangıç/dağıtım slotu sayısı |
| `screenWidth` / `screenHeight` | `1920` / `1080` | Pencere çözünürlüğü (`main()` içinde `ToggleFullscreen()` ile tam ekran açılır) |
| `SetTargetFPS(...)` | `144` | Kare hızı (FPS) sınırı |

> `src/main.c` üzerinde değişiklik yaptıktan sonra `cmake --build build` komutuyla yeniden derlemeniz gerekir.

---

## Lisans / License
Bu proje [MIT Lisansı](LICENSE) altında lisanslanmıştır. / Licensed under the [MIT License](LICENSE).
