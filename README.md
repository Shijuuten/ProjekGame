# Chick The Game (Platform Jump)

Game platformer 2D sederhana berbasis **C++** dan **OpenGL** yang dikembangkan dengan Visual Studio.

## Fitur Utama
- Menu utama, layar kemenangan (*Win Screen*), dan layar kekalahan (*Game Over / Death Screen*) dengan navigasi tombol berbasis *class* `MenuScreen`.
- Pergerakan karakter, lompat dengan gravitasi, serta serangan proyektil (*fireball*).
- Deteksi tabrakan (*collision detection*) berbasis **SAT (Separating Axis Theorem)** melalui `BoundingBox` dan `SATCollision`.
- Dukungan musik latar (`SDL2_mixer`), efek suara, dan rendering teks (`FreeType`).
- Dukungan kontrol Keyboard dan Game Controller.

## Teknologi & Library
Semua library eksternal berada di folder `deps/`:
- **SDL2 & SDL2_mixer** — Windowing, input, dan audio
- **OpenGL & GLEW** — Rendering grafis 2D
- **GLM** — Operasi matematika vektor dan matriks
- **FreeType** — Rendering font TrueType (`.ttf`)
- **SOIL** — Pemuatan tekstur gambar (`.png`)

## Struktur Folder
```text
.
├── deps/                   # Library eksternal (include & lib)
└── vs/
    ├── Project.sln         # File solution Visual Studio
    └── Project/
        ├── src/
        │   ├── Core/       # Game, ProGame, Screen, Setting, Input
        │   ├── Engine/     # Sprite, Texture, Shader, Text, Quad, Sound, Music
        │   ├── Objects/    # GameObject, Button, BoundingBox, SATCollision
        │   └── Screens/    # MenuScreen, MainMenuScreen, InGame, DeathScreen, WinScreen
        ├── Shaders/        # Vertex & fragment shader (.vert, .frag)
        ├── assets/
        │   ├── images/     # Aset gambar & sprite (.png)
        │   ├── audio/      # Musik & efek suara (.ogg, .wav)
        │   └── fonts/      # Aset font (.ttf)
        └── (*.dll, Project.vcxproj, Project.vcxproj.filters)
