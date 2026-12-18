# Knapsack Problem Analysis

Implementation and comparison of exhaustive search, dynamic programming and greedy algorithms for the 0/1 and fractional knapsack problems, in C++. The full analysis is in [`report/Knapsack_Report.pdf`](report/Knapsack_Report.pdf).

## Team

| Member | Responsible for |
|---|---|
| Amiri Mourad | Exhaustive search |
| Louni Ely Rabah | Dynamic programming |
| Mahdjoub Ayoub | Greedy strategies |
| Labiod Ali Alaa Eddine | Data handling and testing |

## How to run

1. Create a new C++ project in your IDE (Code::Blocks, Dev-C++, Visual Studio, CLion...).
2. Add all the files from `src/` to the project: `main.cpp`, `exhaustive.cpp`, `dp.cpp`, `greedy.cpp` and `knapsack.h`.
3. Put the benchmark CSV files in a folder called `data` next to the project.
4. Press Run.
5. When asked, press Enter to use the `data` folder, then type an instance id (for example `KB000701`).

The program runs every algorithm on that instance and shows the results.

all the files must be in the same project.