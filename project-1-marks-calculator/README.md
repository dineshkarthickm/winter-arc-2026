# Project 1 - Student Marks Calculator (C)

## About the project

This is a beginner-level C program that reads marks for five subjects and displays:

- Total marks out of 500
- Average mark
- A sample grade

It also checks that each mark is between 0 and 100.

## What I learned

- Taking input using `scanf()`
- Displaying output using `printf()`
- Adding values
- Calculating an average
- Using `if-else` conditions
- Checking whether input is valid

## Grade rule

The program currently uses this **sample grade scale**:

| Average | Sample grade |
|---|---|
| 90 to 100 | A |
| 80 to below 90 | B |
| 70 to below 80 | C |
| 60 to below 70 | D |
| 50 to below 60 | E |
| Below 50 | F |

**Important:** These are example limits, not confirmed college rules. Before submitting, replace them with the official grading rules given by your college.

## How to compile and run

You need a C compiler such as GCC.

Compile:

```bash
gcc marks_calculator.c -o marks_calculator
```

Run on Linux / macOS:

```bash
./marks_calculator
```

On Windows:

```bash
marks_calculator.exe
```

## Example

Input marks:

```text
80
75
90
85
70
```

Output:

```text
Total Marks = 400 / 500
Average = 80.00
Sample Grade = B
```

## Project level

First-year beginner C programming project. The program uses only basic input, output, arithmetic, and conditional statements.
