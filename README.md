# ELEN 209 - Fall 2026: Final Project
**C-Programming Course: Final Project Guidelines & Grading Policy**

---

## 1. Project Objectives
The overarching goals of these final projects are to:
* **Synthesize Knowledge:** Apply multiple concepts you have learned to solve programming tasks more complex than standard lab exercises and homework assignments.
* **Build Practical Software:** Demonstrate that you have sufficient programming skills to produce useful, functional programs that solve real-world problems and can integrate into larger systems.
* **Plan and Execute:** Learn how to plan, develop, test, and debug a programming project step by step.
* **Collaborate and Communicate:** Work in a team and explain your ideas to your peers. You truly grasp a programming concept when you can clearly explain it to someone else.

## 2. Project Options & Scope
You are assigned three distinct projects:
1. **Project 1:** Resistor Color Code Decoder *(Mandatory)*
2. **Project 2:** K-Nearest Neighbors (KNN) Classifier on the Iris Dataset *(Mandatory)*
3. **Project 3:** Hangman Game in C *(Optional / Bonus)*

> **Note:** You must complete both **Project 1** and **Project 2**. If you also choose to complete **Project 3**, you will earn bonus points for your extra effort and initiative.

## 3. General Guidelines & Teamwork
* **Team Structure:** You may work individually or in teams of two to three students.
* **Team Formation & Email Confirmation:** If working in a team, all members must send a confirmation email to the instructor as soon as the team is formed, listing all participating members.
* **Equitable Contribution:** Although you may work in a team, individual grades may vary if it is evident that one student did the vast majority of the work. All team members must thoroughly understand the code and share the effort equally in writing the program and preparing the final report.
* **Academic Integrity & AI Tools:** Your understanding of your code is far more important than its raw execution. Having flawless code that you do not understand because you copied it or relied entirely on AI generation tools is worth significantly less than an imperfect code that you fully mastered and can explain line by line. The ideal scenario is submitting working, high-quality code while demonstrating complete mastery during your defense.

## 4. Submission Deliverables, Format & Deadlines
* **Environment & Compilation:** Your code must be written in standard C and compile and run successfully using GCC in our lab environment or via VS Code.
* **What to Submit:**
  1. The original source files (`.c` files). Please name your source files using team members' first names (e.g., `Mohammad_Hassan_Project1.c`).
  2. A formal project report detailing your approach, code structure, and output examples (with all team members' names clearly stated at the top).
* **Submission Rule:** Only one team member needs to submit the assignment package on Canvas on behalf of the entire group.
* **Deadlines:**
  * **Recommended Submission Date:** Thursday, December 3rd *(to avoid the end-of-semester rush and final exam preparation)*.
  * **Firm Final Deadline:** Thursday, December 10th.
  * *Note: Please manage your time effectively and do not leave all the work until the final few days.*

## 5. Grading Breakdown (Total: 15 Points + 3 Bonus)
The overall project grade accounts for **15%** of your final course grade, distributed as follows:

| Component | Points | Evaluation Focus |
| :--- | :--- | :--- |
| **Source Code** | 7 Points | Scaled based on the rubric provided at the end of each project statement. |
| **Project Report** | 3 Points | Graded according to the report criteria below. |
| **Oral Discussion & Defense** | 5 Points | Assessed through a mandatory 15-minute meeting with the instructor. |
| **Project 3 (Hangman)** | +3 Bonus | Awarded for successfully completing the optional third project. |

### Detailed Report Grading Rubric (3 Points Total)
* **Code Architecture & Structure (1.0 Point):** Clearly describes the general structure of the program and explains what each modular part or function does.
* **Output Examples & Analysis (1.5 Points):** Demonstrates code outputs for each sub-task of the project. Includes an objective analysis of the results and highlights any known limitations or shortcomings of your implementation.
* **Organization & Conclusion (0.5 Point):** Report is clean, well-organized, and features a closing summary detailing what your team succeeded in achieving.

### Detailed Oral Discussion Rubric (5 Points Total)
* Each student must schedule a 15-minute meeting with the instructor to demonstrate their running program.
* Every student must actively participate in explaining the code, demonstrating how it works, and answering the instructor's questions. Conceptual mastery takes precedence over copy-pasted perfection.

---

# Project 1: Resistor Color Code Decoder

### 1. Project Overview
Your task is to write a C program that accepts a string of color bands representing a resistor, decodes the values, and displays the calculated resistance, tolerance, and temperature coefficient (if applicable).

**Example:**
* **Input Color String:** `red blue yellow gold`
* **Output:** `260000 ohm with +/- 5% tolerance`

### 2. How Resistor Color Codes Work
Resistors can have 3, 4, 5, or 6 color bands. Each position has a specific meaning:
* **3-Band Resistors:** The first two bands represent significant digits, and the third band is the multiplier. Because there is no fourth band, all 3-band resistors have a default tolerance of $\pm 20\%$.
* **4-Band Resistors:** The first two bands represent significant digits, the third band is the multiplier, and the fourth band indicates tolerance.
* **5-Band Resistors:** The first three bands represent significant digits, the fourth band is the multiplier, and the fifth band indicates tolerance.
* **6-Band Resistors:** Same as the 5-band resistor, with a sixth band indicating the Temperature Coefficient (TCR).

*Reference: You can learn more about how to calculate resistance values from color bands using an online Resistor Calculator.*

### 3. Color Code Reference Table

| Color | Digit | Multiplier | Tolerance | Temperature Coefficient (TCR) |
| :--- | :---: | :---: | :---: | :---: |
| **Black** | $0$ | $\times 1\ \Omega$ | — | $250\text{ ppm/K}$ |
| **Brown** | $1$ | $\times 10\ \Omega$ | $\pm 1\%$ | $100\text{ ppm/K}$ |
| **Red** | $2$ | $\times 100\ \Omega$ | $\pm 2\%$ | $50\text{ ppm/K}$ |
| **Orange** | $3$ | $\times 1\text{ k}\Omega$ | — | $15\text{ ppm/K}$ |
| **Yellow** | $4$ | $\times 10\text{ k}\Omega$ | — | $25\text{ ppm/K}$ |
| **Green** | $5$ | $\times 100\text{ k}\Omega$ | $\pm 0.5\%$ | $20\text{ ppm/K}$ |
| **Blue** | $6$ | $\times 1\text{ M}\Omega$ | $\pm 0.25\%$ | $10\text{ ppm/K}$ |
| **Violet** | $7$ | $\times 10\text{ M}\Omega$ | $\pm 0.1\%$ | $5\text{ ppm/K}$ |
| **Grey** | $8$ | $\times 100\text{ M}\Omega$ | $\pm 0.05\%$ | $1\text{ ppm/K}$ |
| **White** | $9$ | $\times 1\text{ G}\Omega$ | — | — |
| **Gold** | — | $\times 0.1\ \Omega$ | $\pm 5\%$ | — |
| **Silver** | — | $\times 0.01\ \Omega$ | $\pm 10\%$ | — |

### 4. Program Requirements
1. **Case-Insensitive & Single-Space Formatting:** The program must handle color names regardless of letter casing (e.g., `RED`, `Red`, `red`). Colors must be separated by a single white space only. Any commas, hyphens, extra spaces, or incorrect formatting will trigger an invalid input error.
2. **Band Support:** The program must fully support 3, 4, 5, and 6-band resistors. For 6-band resistors, it must display the temperature coefficient.
3. **Input Validation:** If the user enters an invalid color, an invalid band combination, incorrect spacing/delimiters, or fewer than 3 / more than 6 words, the program must display an error message and re-prompt for a valid string.
4. **Continuous Execution:** After displaying a valid result, the program must keep running and accepting new inputs until the user types `exit` (case-insensitive).

### 5. Edge Cases & Band Position Rules
Look closely at the dashes (`—`) in the reference table above—not every color is valid in every position. Your program must treat the following cases as **Invalid Input**:
* **Gold and Silver in Digit Positions:** Gold and Silver have no digit values. Using either color in Bands 1 or 2 (or Band 3 for 5- and 6-band resistors) must be rejected.
* **Colors Without Tolerance Values:** Black, Orange, Yellow, and White have no tolerance rating. Using any of these in the tolerance position (Band 4 on a 4-band resistor, or Band 5 on a 5/6-band resistor) must be rejected.
* **Colors Without TCR Values:** White, Gold, and Silver have no temperature coefficient. Using any of these as Band 6 on a 6-band resistor must be rejected.
* **Spacing Violations:** Leading spaces, trailing spaces, multiple consecutive spaces, or using commas/dashes instead of single spaces (e.g., `"red  blue"` vs `"red, blue"`) must be rejected.
* **Sub-Ohm Precision:** Because Gold ($\times 0.1$) and Silver ($\times 0.01$) produce decimal resistance values (e.g., `brown black gold gold` = $1.0\ \Omega$), use `double` rather than `int` when calculating resistance so fractional values are not truncated to `0`.

### 6. Sample Program Interactions
```text
Enter the color code that you see on the resistor:
Red blue yellow gold
Calculated resistance: 260000 ohm
with +/- 5% tolerance

Enter the color code that you see on the resistor:
Brown black RED brown silver violet
Calculated resistance: 1020 ohm
with +/- 10% tolerance
and 5ppm/K temperature coefficient

Enter the color code that you see on the resistor:
Gold black red gold
Invalid input! Please try again.

Enter the color code that you see on the resistor:
Cyan brown red gold
Invalid input! Please try again.

Enter the color code that you see on the resistor:
Exit
Thank you for using this program! Goodbye!
```

### 7. Grading & Implementation Notes

| Criteria | Weight | Expectations |
| :--- | :---: | :--- |
| **Core Decoding (3–6 Bands)** | 40% | Accurately calculates resistance, tolerance, and TCR across all four band configurations, including decimal multipliers (Gold/Silver). |
| **Input Parsing & Formatting** | 25% | Enforces single-space separation cleanly, handles case-insensitivity, and prevents buffer overflows using `fgets`. |
| **Edge-Case & Position Validation** | 20% | Rejects unknown words, out-of-range word counts, and valid colors placed in invalid band positions (marked `—` in the table). |
| **Program Loop & Clean Exit** | 10% | Repeats seamlessly after both valid and invalid entries, exiting cleanly on `exit` (any casing). |
| **Code Structure & Readability** | 5% | Uses modular helper functions, lookup tables or struct arrays, and clean variable naming conventions. |

---

# Project 2: K-Nearest Neighbors (KNN) Classifier on the Iris Dataset

### 1. Project Overview
Your task is to implement the K-Nearest Neighbors (KNN) machine learning algorithm in C to classify iris flowers. Your program will load a dataset of 150 flower records, prompt the user for the features of an unknown flower, calculate distances, and classify the flower using majority voting among its $K$ nearest neighbors.

*Reference: You can learn more about the background of this classic dataset on the [Wikipedia Iris Flower Data Set Page](https://en.wikipedia.org/wiki/Iris_flower_data_set).*

### 2. Dataset Specifications (`iris.csv`)
A file named `iris.csv` will be provided on Canvas. It contains 150 lines of data, where each row represents one flower record in the following comma-separated format:
```text
sepal_length,sepal_width,petal_length,petal_width,species
```
* **Features (Floating-point numbers):** Sepal length, sepal width, petal length, and petal width.
* **Species (String):** The three possible flower classes are `Setosa`, `Versicolor`, and `Virginica`.

### 3. Step-by-Step Implementation Guide
1. **Data Structures:** Create a `struct` with six data members: five for numerical values (`float` or `double` for sepal length, sepal width, petal length, petal width, and calculated distance) and one `char` array/string for the flower species. Create an array of 150 of these structs to hold the training dataset.
2. **File Handling:** Open `iris.csv` for reading, parse each line, and load all 150 records into your struct array. *(Distance will be calculated later)*.
3. **Get the Value of K:** Prompt the user to enter a positive integer for $K$ (the number of nearest neighbors). Reject non-positive entries or values greater than 49.
4. **Get Query Features:** Prompt the user to enter the four floating-point features of the flower they want to classify: sepal length, sepal width, petal length, and petal width.
5. **Calculate Euclidean Distance:** Calculate the distance between the user's query point and every training record in the array using the Euclidean distance formula:
   $$d = \sqrt{(x_1 - y_1)^2 + (x_2 - y_2)^2 + (x_3 - y_3)^2 + (x_4 - y_4)^2}$$
   Store the resulting distance in the `distance` member of each struct.
6. **Custom Sorting Algorithm:** Sort your array of structs in ascending order based on the `distance` field (from smallest distance to largest). You must write your own sorting algorithm (e.g., Quicksort, Insertion Sort, or Selection Sort)—**do not use built-in functions like `qsort`**.
7. **Find the K Nearest Neighbors:** Identify the top $K$ training points that are closest to the query point and extract their species labels.
8. **Majority Voting & Prediction:** Count the frequency of each species among the $K$ neighbors and assign the most frequent label.
   * **Tie-Breaking Rule:** If there is a tie in votes between two or more categories, break the tie by selecting the category belonging to the neighbor with the shortest actual distance to the query point.
9. **Display the Result:** Print the predicted flower species clearly to the user.

### 4. Edge Cases & Implementation Rules
* **Input Validation for K:** If $K \le 0$ or $K > 49$, the program must display an error message and re-prompt the user.
* **No Built-in Sorters:** Using standard library sorting functions will result in a deduction; students must implement sorting from scratch.
* **Floating-Point Precision:** Use `float` or `double` consistently for all measurements and distance calculations to avoid rounding discrepancies.

### 5. Sample Program Interactions
```text
Enter Value of K: 3
Enter the sepal length of your flower: 5.05
Enter the sepal width of your flower: 3.42
Enter the petal length of your flower: 1.45
Enter the petal width of your flower: 0.27
Your flower is "Setosa"
```

### 6. Grading & Implementation Notes

| Criteria | Weight | Expectations |
| :--- | :---: | :--- |
| **File Parsing & Struct Setup** | 20% | Correctly reads `iris.csv`, handles file I/O safely, and structures data cleanly using structs and arrays. |
| **Distance Calculation & Query Input** | 25% | Accurately prompts for features, validates $K$ ($1 \le K \le 49$), and computes Euclidean distance correctly. |
| **Custom Sorting Algorithm** | 25% | Implements a working sorting algorithm from scratch to order structs by distance in ascending order without `qsort`. |
| **K-Nearest Voting & Tie-Breaking** | 20% | Extracts the top $K$ neighbors, performs majority vote correctly, and handles tie-breaking via shortest distance. |
| **Code Modularity & Readability** | 10% | Uses clean helper functions, meaningful variable names, and clear comments. |

---

# Project 3: Implementation of the Hangman Game *(Optional / Bonus)*

### 1. Project Overview
Your task is to build a complete game engine for the classic Hangman game in C. Hangman is a word-guessing puzzle where a player tries to uncover a hidden word one letter at a time within a limited number of mistakes.

*Reference: You can review the background and rules of the classic game on the [Wikipedia Hangman Page](https://en.wikipedia.org/wiki/Hangman_(game)).*

### 2. Dataset & File Handling (`words.txt`)
A data file named `words.txt` will be provided on Canvas. It contains 500 English words separated by white spaces.
* **Loading Data:** Your program must read `words.txt` at startup and load all 500 words into an array of strings (e.g., a 2D `char` array or dynamic memory equivalent).
* **Random Selection:** For each round, the program must pick a word at random from the array.
* **No Repetition:** Once a word is used in a round, it should not be repeated in subsequent rounds until all words have been exhausted (or keep track of used indices).

### 3. Game Mechanics & Rules
1. **The Setup:** The program displays a series of blank dashes matching the length of the secret word (e.g., `_ _ _ _ _ _`) along with an initial counter of **7 attempts remaining**.
2. **Guessing Letters:** The user enters a letter (case-insensitive).
   * **Correct Guess:** If the letter is in the word, all corresponding dashes are replaced by that letter. The attempt counter remains unchanged.
   * **Incorrect Guess:** If the letter is not in the word, the attempt counter decreases by one.
3. **Win or Loss Conditions:**
   * **Win (`Done`):** The player uncovers all letters before running out of attempts.
   * **Loss (`Failed`):** The attempt counter reaches zero. The program reveals the secret word to the user.
4. **Scoring & Continuation:** After each round, the program displays a running score (total correct guesses vs. total words attempted) and asks the user if they want to continue playing or exit.

### 4. Sample Program Interaction
```text
=== Welcome to the Hangman Game! ===
Successfully loaded 500 words from 'words.txt'.

Round 1
Word: _ _ _ _ _ _
Attempts remaining: 7
Enter a letter: p
Good job! 'p' is in the word.

Word: P _ _ _ _ _
Attempts remaining: 7
Enter a letter: e
Sorry! 'e' is not in the word.

Word: P _ _ _ _ _
Attempts remaining: 6
Enter a letter: t
Good job! 't' is in the word.

Word: P _ T _ _ _
Attempts remaining: 6
Enter a letter: y
Good job! 'y' is in the word.

Word: P Y T _ _ _
Attempts remaining: 6
Enter a letter: h
Good job! 'h' is in the word.

Word: P Y T H _ _
Attempts remaining: 6
Enter a letter: o
Good job! 'o' is in the word.

Word: P Y T H O _
Attempts remaining: 6
Enter a letter: n
Good job! 'n' is in the word.

Word: P Y T H O N
Attempts remaining: 6

Done! You guessed the word correctly!
Score summary: 1 correct guesses out of 1 words attempted (100%)
Would you like to continue playing? (y/n): y

Round 2
Word: _ _ _ _ _
Attempts remaining: 7
Enter a letter: z
Sorry! 'z' is not in the word.

Word: _ _ _ _ _
Attempts remaining: 6
Enter a letter: p
Good job! 'p' is in the word.

Word: _ P P _ _
Attempts remaining: 6
Enter a letter: i
Sorry! 'i' is not in the word.

Word: _ P P _ _
Attempts remaining: 5
Enter a letter: t
Sorry! 't' is not in the word.
[Game continues until win or loss]
```

### 5. Edge Cases & Implementation Notes
* **Case Insensitivity:** The program should treat uppercase and lowercase inputs identically (e.g., guessing `A` or `a` matches both).
* **Repeated Guesses:** If a user guesses a letter they have already chosen, let them know gracefully without penalizing an extra attempt.
* **Non-Alpha Inputs:** If the user enters a symbol, number, or multiple characters, prompt them to enter a single valid alphabetical letter.
* **Memory & Buffers:** Ensure your strings are null-terminated correctly and that `fgets` or `fscanf` handles reading from `words.txt` safely without buffer overflows.

### 6. Grading & Rubric

| Criteria | Weight | Expectations |
| :--- | :---: | :--- |
| **File I/O & Word Loading** | 20% | Successfully opens `words.txt`, parses all 500 words into memory, and manages random selection without repeating recent words. |
| **Game Loop & State Display** | 25% | Accurately renders blank dashes, updates correct letters in place, and tracks the 7-attempt countdown correctly. |
| **User Input & Validation** | 20% | Handles case-insensitivity, validates single-letter inputs, and gracefully manages repeated guesses. |
| **Multi-Round Logic & Scoring** | 15% | Maintains live game statistics (correct words vs. total attempted) and loops or exits cleanly based on user prompt. |
| **Code Structure & Modularity** | 20% | Uses clean helper functions, meaningful variable names, proper memory management, and clear comments. |