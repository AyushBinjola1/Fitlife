# FitLife Viva Guide

## 60-second introduction

“FitLife is a local fitness and nutrition management project written to demonstrate object-oriented C++. The browser interface collects input and sends it to a C++ server. C++ validates the input, calculates BMI and nutrients, creates workout and food objects, and saves them in text files. The abstract `Record` class is inherited by `Workout` and `Nutrition`, which demonstrates runtime polymorphism through an overridden virtual `display` function. Composition is used because a workout contains exercises and nutrition contains food entries. Function overloading, operator overloading, constructors, a virtual destructor, vectors, exceptions, and file handling all have practical roles. A separate console menu demonstrates the same classes without the website.”

## Complete workflow

1. The user opens `http://127.0.0.1:8080`.
2. `Server.cpp` serves the frontend files.
3. JavaScript calls `/api/...` with `fetch`.
4. The server parses simple form fields and calls `FitLifeService` or a class function.
5. C++ validates and calculates; invalid input throws a standard exception.
6. The server returns JSON. JavaScript renders text safely.
7. Changes are stored under `data` and reloaded at the next start.

## Classes and functions

### `NutritionSummary`

Stores four totals. Its constructor initializes them. `operator+` returns a new summary whose four values are pairwise sums. This is simple operator overloading.

### `Record`

The abstract parent of dated records. The constructor supplies today’s date when none is passed. `getDate` reads the protected date. `display() = 0` forces children to provide their own display. The virtual destructor guarantees correct destruction through a base pointer.

### `Exercise`

Private members protect name, group, sets, repetitions, weight, and duration. The default constructor supplies safe initial values. The parameterized constructor validates values. Getters provide read-only access. `display` prints one exercise.

### `Workout`

Inherits `Record` and contains a `vector<Exercise>`, demonstrating composition. The constructor initializes ID, name, and date. The two `addExercise` versions demonstrate compile-time polymorphism. `editExercise` and `deleteExercise` validate the vector index. The three `calculate...` functions use ordinary loops. `display` overrides the base function.

### `Food` and `FoodEntry`

`Food` stores a serving and values per 100 g. Each calculation applies `per100 * quantity / 100`. `FoodEntry` groups an ID, date, meal, and `Food` object for storage.

### `Nutrition`

Inherits `Record` and contains food entries. Add, edit, and delete modify the vector. `calculateTotals` loops over entries, optionally filters by date, and combines summaries with overloaded `+`. `display` overrides the virtual function.

### `User`

Encapsulates local profile fields. The constructor rejects negative numbers; getters expose the saved profile without making its fields public.

### `FitnessTools`

Static functions need no object state. BMI converts centimetres to metres and evaluates `weight / (height * height)`. Category uses an `if` chain. Water progress evaluates `amount / goal * 100`.

### `FitLifeService`

Owns the stored collections and data directory. The constructor creates the directory/files and calls `load`. `load` reads each line, splits fields, reconstructs objects, skips malformed lines, and advances next IDs. CRUD functions validate, change vectors, then call `saveFiles`. Food database returns 30 reference foods. Water uses a small append-only dated file.

### `ConsoleMain.cpp`

`clearInput` repairs `cin` after invalid input. `main` creates the service and repeatedly shows a menu using `while`, `if/else`, and input streams. Option 8 stores child objects behind `Record*` pointers; calling `display` selects the correct override at runtime.

### `Server.cpp`

HTTP helper functions escape JSON, decode URL form data, build responses, and read files. `api` maps a route to business functions. `main` starts Winsock, binds only to localhost, reads the full request body using `Content-Length`, serves either an API response or frontend file, and converts exceptions into status 400 JSON errors. HTTP details are deliberately isolated here.

## Core code, line by line conceptually

- Includes import declarations for strings, vectors, streams, formatting, exceptions, time, and Windows networking.
- `using namespace std` shortens beginner code; in larger systems explicit `std::` is preferred.
- Constructors use initializer lists to initialize members before the body.
- Validation throws `invalid_argument`; callers catch the base `exception` reference.
- `for` loops visit every vector item and accumulate totals.
- `ifstream` reads files, `ofstream` rewrites files, and `ios::app` appends water entries.
- `c_str()` supplies the C-style path expected by this older compiler’s stream implementation.
- `size_t` is the unsigned type used for vector sizes.
- `const` member functions promise not to modify the object.
- A returned `const vector&` avoids copying while preventing callers from modifying it.

## Standard libraries

- `iostream`: console input/output.
- `string`: dynamic text.
- `vector`: resizable list of objects.
- `fstream`: text-file input/output.
- `sstream`: split records and build responses.
- `iomanip`: decimal formatting.
- `stdexcept`: meaningful standard exceptions.
- `ctime`: current local date.
- `map`: basic form key/value fields in the HTTP adapter.
- `winsock2.h`: Windows TCP sockets, used only by web mode.

## Key explanations

- **Encapsulation:** fields stay private and valid access goes through constructors/functions.
- **Abstraction:** `Record` states what a dated record must do without defining a universal display.
- **Inheritance:** `Workout` and `Nutrition` reuse the date behavior of `Record`.
- **Compile-time polymorphism:** the compiler chooses one of two `addExercise` signatures.
- **Runtime polymorphism:** a `Record*` calls the child’s overridden `display` through a virtual function.
- **Composition:** a workout “has” exercises; inheritance says a workout “is a” record.
- **Vector:** a dynamic contiguous collection that grows with `push_back`.
- **String:** a standard object for variable-length text.
- **Constructor/destructor:** constructor establishes initial state; destructor cleans up. The base destructor is virtual for safe polymorphic deletion.
- **File handling:** serialize each object as one delimited line, then deserialize at startup.
- **Frontend/backend:** JavaScript handles interaction; C++ owns validation, calculations, objects, and persistence.

## Formulae

- Food nutrient: `value per 100 g × serving grams / 100`.
- BMI: `weight kg / (height metres × height metres)`.
- Water progress: `recorded ml / goal ml × 100`.
- Exercise repetitions: sum of `sets × repetitions` for each exercise.
- Macronutrient energy, if added to a chart: protein and carbohydrate use about 4 kcal/g; fat uses about 9 kcal/g.

## 50 viva questions and short answers

1. **What is FitLife?** A local workout and nutrition record system with a C++ backend.
2. **Why use OOP?** It groups data and related behavior into understandable domain objects.
3. **What is a class?** A blueprint defining data members and member functions.
4. **What is an object?** A runtime instance of a class.
5. **Where is encapsulation used?** Private fields in `Exercise`, `Food`, `User`, and `Workout`.
6. **Why are fields private?** To prevent uncontrolled invalid modification.
7. **What is abstraction here?** The abstract `Record` class requires a display operation.
8. **Why can’t `Record` be instantiated?** It has a pure virtual function.
9. **What is inheritance?** A child class reuses and specializes a parent.
10. **Which classes inherit?** `Workout` and `Nutrition` inherit `Record`.
11. **Why is date protected?** Child record classes may use it, but outside code cannot access it directly.
12. **What is overriding?** A child supplies its own implementation of a virtual parent function.
13. **Which function is overridden?** `display`.
14. **What is runtime polymorphism?** Selecting the correct override through a base pointer/reference at runtime.
15. **Show it in this project.** Console option 8 calls `display` through `Record*`.
16. **What is compile-time polymorphism?** Selecting an overloaded function at compilation.
17. **Show it here.** Two `Workout::addExercise` functions accept different arguments.
18. **What is composition?** One object contains objects of another class.
19. **Show composition here.** `Workout` contains `vector<Exercise>`.
20. **What is operator overloading?** Giving an operator a meaning for a user-defined type.
21. **Which operator is overloaded?** `NutritionSummary::operator+`.
22. **Why overload plus?** Combining two nutrition totals naturally means adding each nutrient.
23. **What does a constructor do?** Initializes a new valid object.
24. **Default versus parameterized constructor?** One uses defaults; the other receives values.
25. **Why a virtual destructor?** Safe destruction through a base-class pointer.
26. **What is a vector?** A standard resizable array.
27. **Why vector instead of a fixed array?** Record counts are not known in advance.
28. **What does `push_back` do?** Adds an item at the end.
29. **What does `erase` do?** Removes an item and shifts later elements.
30. **What does `const` after a function mean?** The function does not change object state.
31. **Why return a const reference?** Avoid a copy and prevent external modification.
32. **How are errors handled?** Validation throws exceptions; UI layers catch them.
33. **Why catch `const exception&`?** It handles standard derived exceptions without copying.
34. **How is BMI calculated?** kg divided by squared height in metres.
35. **Is BMI a diagnosis?** No, it is an adult screening measure.
36. **How are food values calculated?** Per-100-g value multiplied by grams and divided by 100.
37. **Where does business logic run?** In C++ classes/service, not JavaScript.
38. **What does JavaScript do?** Collects input, calls APIs, and renders responses.
39. **Why bind to localhost?** The educational server should be available only on the same computer.
40. **What is JSON?** A text format used for API responses.
41. **What is an endpoint?** A method and URL representing an operation.
42. **How does persistence work?** C++ serializes records to text and reloads them at startup.
43. **Why pipe-delimited files?** They are simple to open and explain.
44. **How are duplicate IDs prevented?** Startup finds the greatest ID and increments from it.
45. **What happens with a missing file?** The service creates an empty one.
46. **What happens with a malformed line?** It is safely skipped during loading.
47. **Why have console mode?** It demonstrates C++ OOP without HTTP or a browser.
48. **Why isolate `Server.cpp`?** Networking should not mix with fitness calculations.
49. **Is Winsock third-party?** No, it is the Windows system socket API.
50. **Main limitation?** It is a local educational single-user system, not a medical or production service.

## Likely live modifications

### Add a getter

Add a declaration such as `double getWeight() const;` in the class and define `return weight;` in the `.cpp`. Rebuild to show declaration and definition must agree.

### Add an exercise

Create `Exercise("Plank", "Core", 3, 1, 0, 3)` and call `workout.addExercise(exercise)`. This demonstrates construction and composition.

### Add a new BMI category message

Modify the `if` chain inside `determineBMICategory`, then rebuild and test boundary values.

### Add a new console option

Print a new numbered line, add an `else if(choice == number)` block, and move the exit number consistently.

### Add a food database row

Add one name and its four per-100-g values to the parallel initializer data, increase the loop count, rebuild, and verify `/api/foods`.

### Calculate average duration

Loop over workouts, sum durations, check that the vector is not empty, then divide by `workouts.size()`. The empty check avoids division by zero.

