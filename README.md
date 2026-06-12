# 🦬 Crossy Road — Buffalo

A 2D arcade game inspired by Crossy Road, built in **C with OpenGL/GLUT** for a Computer Graphics course.

Guide your buffalo across a busy highway without getting hit. Each successful crossing increases car speed — reach **5 points** to win!

![C](https://img.shields.io/badge/language-C-blue) ![OpenGL](https://img.shields.io/badge/graphics-OpenGL%2FGLUT-orange)

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| `W` | Move forward |
| `S` | Move backward |
| `A` | Move left |
| `D` | Move right |
| `R` | Restart |
| `ESC` | Quit |

---

## 🕹️ Gameplay

- Avoid the cars crossing the road
- Each full crossing scores **1 point** and increases car speed
- You have **3 lives** — hitting a car costs one
- Reach **5 points** to win
- A 1.5-second delay occurs after each collision or crossing before repositioning

---

## 📦 Dependencies

- GCC
- OpenGL
- GLUT / FreeGLUT

### Installing on Linux (Debian/Ubuntu)

```bash
sudo apt update
sudo apt install gcc libgl1-mesa-dev libglu1-mesa-dev freeglut3-dev
```

---

## ▶️ Build & Run

```bash
gcc *.c -o jogo -lGL -lGLU -lglut -lm && ./jogo
```

---

## 📁 Project Structure

```
.
├── main.c              # Entry point and GLUT main loop
├── main.h              # Headers, structs and defines
└── prototipe_funcs.c   # Game logic, rendering and input handling
```

---

## 🛠️ VS Code Setup

If building from VS Code, make sure your `.vscode/tasks.json` compiles all `.c` files and links the OpenGL libraries:

```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "type": "cppbuild",
            "label": "C/C++: gcc arquivo de build ativo",
            "command": "/usr/bin/gcc",
            "args": [
                "-fdiagnostics-color=always",
                "-g",
                "${workspaceFolder}/*.c",
                "-o",
                "${workspaceFolder}/jogo",
                "-lGL",
                "-lGLU",
                "-lglut",
                "-lm"
            ],
            "options": { "cwd": "${workspaceFolder}" },
            "problemMatcher": ["$gcc"],
            "group": { "kind": "build", "isDefault": true }
        }
    ]
}
```

Then press `Ctrl+Shift+B` to build.

---

## 📚 About

Developed as a practical project for a **Computer Graphics** course, exploring:

- 2D rendering with legacy OpenGL pipeline (`GL_QUADS`, `glColor3f`, `gluOrtho2D`)
- Game loop with `glutTimerFunc`
- AABB collision detection
- Sprite-like character drawing with animated legs
- HUD rendering with `glutBitmapCharacter`
