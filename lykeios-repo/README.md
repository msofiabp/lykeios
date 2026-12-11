# 🐺 Lykeios

> *"Deep into that darkness peering, long I stood there wondering, fearing, doubting, dreaming dreams no mortal ever dared to dream before."* — Edgar Allan Poe

A dark gothic text-based RPG written in **C** for the Windows console, featuring turn-based combat, stamina and item management, player leveling, branching narrative dialogues, and custom ASCII art environments.

---

## ✨ Features

- **Turn-Based Combat System:** Tactical encounters with light attacks, heavy strikes, critical slashes, defensive stances, and silver bullets.
- **RPG Progression & Inventory:** Level-up mechanics scaling HP, Stamina, Base Attack, and max inventory capacity, plus gold crowns earned from defeated beasts.
- **Custom ASCII Environments & HUD:** Handcrafted terminal illustrations for the Cabin, Village, Church, Tavern, Shop, and Dark Woods alongside a live combat HUD.
- **Atmospheric Narrative:** Typewriter-style dialogue system and branching story events.

---

## 🗂️ Project Structure

```text
lykeios/
├── src/
│   └── lykeios_main.c    # Main game source code (structs, combat, ASCII scenes & narrative)
├── .gitignore            # Ignores compiled executables and temporary build files
└── README.md             # Project documentation
```

---

## 🚀 How to Compile & Run (Windows)

Because the game uses `<windows.h>` for console cursor positioning (`SetConsoleCursorPosition`) and `Sleep`, compile it on Windows using **GCC (MinGW)**:

```bash
gcc src/lykeios_main.c -o lykeios.exe
./lykeios.exe
```

*(Tip: Maximize your terminal window before running so all ASCII scenes and HUD borders render properly!)*

---

## 👥 Credits

**Programming, Game Design & Narrative:**
- Daniela Santiago Santos
- Maria Sofia Batista Pereira
- Mariana Aparecida Neves Pavani
