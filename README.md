# 🏎️ Formula 1 Qualifying Simulator 🏁

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B)
![Status](https://img.shields.io/badge/Status-Finished-success?style=for-the-badge)
![Vibe](https://img.shields.io/badge/Vibe-Race%20Ready-red?style=for-the-badge)

**Bring the speed and adrenaline of Formula 1 qualifying right to your terminal!** 🚀

This project simulates a live qualifying session using real-time data structures (`unordered_map`) and efficient algorithms (`std::sort`). Update driver lap times, report crashes, and watch the grid shuffle as you fight for Pole Position!

---

## 🔥 Features (Under the Hood)

* **⚡ Lightning Fast Access:** Utilizing `unordered_map` (Hash Table) for O(1) time complexity when accessing driver telemetry.
* **🔄 Live Sector Updates:** Lap times are updated only if the driver sets a personal best (conditional logic).
* **💥 Dynamic Crash Mechanic:** When the Red Flag waves, the `.erase()` function dynamically removes the crashed driver from the session memory.
* **📊 Smart Grid Sorting:** A custom `comparator` algorithm ranks the final grid from fastest to slowest automatically.
* **🛡️ Crash-Proof Inputs:** Robust `cin` validation ensures the simulation never crashes, even if you smash the wrong keys.

---

## 🎮 How to Run

Open your terminal, buckle up, and start the engine:

1.  **Compile (Start Engine):**
    ```bash
    g++ main.cpp -o f1_sim
    ```

2.  **Race (Lights Out!):**
    ```bash
    ./f1_sim
    ```

---

## 📸 Sneak Peek (ASCII Art)

You'll be greeted by this beauty upon launch:

```text
  ______ __  
 |  ____/_ | 
 | |__   | |      F1 QUALIFYING SIMULATOR v1.0
 |  __|  | | 
 | |     | | 
 |_|     |_|
