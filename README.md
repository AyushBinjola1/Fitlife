# FitLife – Smart Fitness & Nutrition Management System

FitLife is a local, single-user OOP laboratory project. A responsive HTML/CSS/JavaScript dashboard talks to a real C++ backend that validates inputs, performs calculations, and stores records in text files. The code deliberately favors basic loops, classes, vectors, exceptions, and file streams so a second-year student can explain it.

## Problem statement and objectives

Fitness records are often scattered between notebooks and unrelated calculators. FitLife combines workout history, an exercise library, nutrition calculation, daily food records, progress, BMI, water intake, and a local profile. Its academic objective is to demonstrate useful object-oriented C++ rather than enterprise architecture.

## Features

- Dashboard based only on stored backend records
- Workout entry/history/delete and a 30-item searchable exercise library
- 30-food database, C++ serving calculation, dated meal log, totals, and delete
- Progress totals and a lightweight CSS chart
- C++ BMI calculation and daily water tracker
- Persistent local profile
- Independent interactive console demonstration
- Responsive dark interface with accessible labels and backend error messages

Nutrition values are estimates and vary with product and preparation. BMI is an adult screening measure, not a diagnosis. Water and fitness targets are user-defined, not medical advice.

## Technology and architecture

- Frontend: HTML5, CSS3, vanilla JavaScript
- Backend: beginner-friendly C++ compatible with GCC 6.3; standard library plus Windows Winsock
- Storage: pipe-delimited local text files
- No cloud service, login, database, package manager, or third-party source code

```text
Browser UI
   | fetch (HTTP form data / JSON responses)
   v
Server.cpp (thin routing and serialization adapter)
   |
   v
FitLife classes and FitLifeService
   |
   v
data/*.txt
```

Class relationships:

```text
             Record (abstract)
              /           \
         Workout         Nutrition
            |                |
     vector<Exercise>  vector<FoodEntry> -> Food

User       FitnessTools       FitLifeService (loads/saves objects)
```

## Project structure

```text
backend/include/FitLife.h      Class declarations (student-written)
backend/src/FitLife.cpp        Business logic and file handling (student-written)
backend/src/ConsoleMain.cpp    Console menu (student-written)
backend/src/Server.cpp         Windows HTTP adapter (student-written)
frontend/index.html            Application structure
frontend/styles.css            Responsive visual design
frontend/app.js                UI, fetch calls, and safe rendering
data/                          Runtime text records (Git-ignored)
build.bat                      Builds both modes
run.bat                        Builds/starts web mode
run_console.bat                Builds/starts console mode
VIVA_GUIDE.md                  Academic explanation and questions
```

There is no third-party code in this repository. `winsock2.h` is a Windows system header; the HTTP-specific code is isolated in `Server.cpp`.

## Build and run on Windows

Requirements: MinGW `g++` on `PATH` and a modern browser. The project was compiled with MinGW GCC 6.3.0.

```powershell
cd "C:\Users\ayush\OneDrive\Desktop\Fitlife"
.\build.bat
```

Web mode:

```powershell
.\run.bat
```

Open <http://127.0.0.1:8080>. Keep the terminal open. Press `Ctrl+C` to stop.

Console mode:

```powershell
.\run_console.bat
```

Equivalent compiler commands are recorded directly in `build.bat`. All sources are compiled together rather than relying on the currently open VS Code file.

## Storage format

Files are created when required. `|`, line breaks, and malformed numeric inputs are rejected or safely skipped.

- `workouts.txt`: `id|name|date|exercise,group,sets,reps,weight,duration;...`
- `nutrition.txt`: `id|date|meal|food|quantity|calories|protein|carbs|fats`
- `profile.txt`: `name|age|height|weight|level|goal`
- `water.txt`: `date|millilitres`
- `water_goal.txt`: one positive number

The service scans existing IDs and sets the next ID above the greatest stored value, preventing duplicates after restart. Changes rewrite the relevant collection; malformed lines are ignored instead of crashing startup.

## OOP concepts present

`Exercise`, `Food`, and `User` encapsulate private state. `Record` is an abstract base with a protected date, pure virtual `display`, and virtual destructor. `Workout` and `Nutrition` inherit it and override `display`. The console uses `Record*` pointers for runtime polymorphism. `Workout::addExercise` is overloaded for compile-time polymorphism. Workouts compose exercises; nutrition composes foods. `NutritionSummary::operator+` combines totals. Constructors, access control, vectors, exceptions, and file streams are used for practical tasks.

## Testing

Run the build, then start web mode. Test health with:

```powershell
Invoke-RestMethod http://127.0.0.1:8080/api/health
```

The verified integration checks included compilation of both modes, server health, BMI (`70 kg`, `175 cm` → `22.9`), a 150 g banana calculation (`133.5 kcal`), workout create/delete, food create/delete, and empty-state loading. Test records were deleted after the round trip. Browser responsiveness should be checked at desktop, tablet, and mobile widths.

## Known limitations

- Windows-only web adapter because it uses Winsock; console business logic is portable.
- One exercise is entered per completed workout from the current web form; the C++ model supports multiple exercises and overloaded addition.
- Food editing and saved workout-plan generation are not exposed in the present UI; entries can be deleted and recreated.
- Charts summarize stored totals and do not provide advanced date-range analytics.
- This educational HTTP server is intended only for `127.0.0.1`, one local user, and low traffic.

