# cub3D

> 42 Paris project — Raycasting engine (Wolfenstein 3D–style)
>
> This is a group project done by *tlecuyer* and *jferrand* (me)

## 📌 Description

cub3D is a simplified 3D rendering engine based on raycasting: from a 2D map defined in a config file, the program generates a real-time pseudo-3D first-person view, with wall textures, collision handling, mouse-driven camera rotation, a minimap, and interactive breakable windows.

## 🎮 Controls

| Key | Action |
|-----|--------|
| `W` `A` `S` `D` | Move |
| `←` `→` or mouse | Rotate camera / POV |
| `Space` | Interact with windows (see below) |
| `Esc` | Quit |

## 🎯 Bonus implemented

- ✅ **Collisions** — the player can't walk through walls
- ✅ **Minimap** — real-time top-down view of the map and player position
- ✅ **Mouse rotation** — POV control via mouse movement (in addition to arrow keys)
- ✅ **Interactive windows** — press `Space` 3 times facing a window to break it progressively; a 4th press fully regenerates it
- ❌ Animated sprites — not implemented

## 🎯 Skills demonstrated

- Raycasting algorithm (ray casting, wall collision detection, distance calculation, fish-eye correction)
- Map parsing and validation (`.cub` format, closed perimeter, valid elements)
- Texture management (North/South/East/West) and MinilibX rendering
- Applied mathematics: trigonometry, vectors, 2D→3D projection
- Real-time keyboard/mouse event handling
- Collision detection and simple interactive state machines (window break/regenerate cycle)

## 🛠️ Stack & constraints

- **Language**: C
- **Graphics library**: MinilibX
- **Build**: Makefile
- **Dependency**: Libft
- **Constraints**: 42 Norm, no memory leaks, smooth real-time rendering

## 🚀 Build & usage

```bash
make
./cub3D maps/map.cub
```

## 📁 Structure

```
.
├── Makefile
├── includes/
├── libft/
├── maps/
├── sources/
└── texture/
```

## 📝 Notes

My optics-engineering background helped a lot for the raycasting engine (ray propagation, geometric optics)
