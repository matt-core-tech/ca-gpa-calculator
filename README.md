# Continuous Assessment (CA) & GPA Calculator

[![Language](https://img.shields.io/badge/Language-C%2B%2B11-blue.svg)](https://isocpp.org/)
[![CI](https://github.com/matt-core-tech/ca-gpa-calculator/actions/workflows/ci.yml/badge.svg)](https://github.com/matt-core-tech/ca-gpa-calculator/actions/workflows/ci.yml)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)]()

An interactive C++ console application engineered to compute course-level Continuous Assessment (CA) scores, aggregate final course percentages, and determine cumulative Grade Point Averages (GPA) under the **4.33 academic grading scale** used at Northrise University.

---

## Overview

University courses evaluate academic progress through two primary pillars:
1. **Continuous Assessment (CA):** Work completed throughout the semester (individual assignments, mid-semester examinations, group projects, team presentations, or discussion forums).
2. **Final Examination:** Summative assessment administered at the conclusion of the semester.

This system provides a structured, interactive console workflow allowing students to input their course assessment marks, view a detailed score breakdown, and calculate their cumulative GPA alongside an academic performance classification remark.

---

## Assessment Structures & Calculation Logic

The calculator supports two distinct assessment tracks:

### Track 1: Courses with Mid-Semester Examination

For courses featuring a formal mid-semester test, CA components contribute a total of **50 marks** ($50\%$):

| Assessment Component | Individual Weight | Max Contribution |
| :--- | :---: | :---: |
| **Assignment 1** | $10\%$ | $10.0$ marks |
| **Mid-Semester Examination** | $30\%$ | $30.0$ marks |
| **Team Assignment** | $5\%$ | $5.0$ marks |
| **Team Presentation** | $5\%$ | $5.0$ marks |
| **Total CA** | **$50\%$** | **$50.0$ marks** |

$$\text{CA Score} = (\text{Assignment 1} \times 0.10) + (\text{Mid-Semester} \times 0.30) + (\text{Team Assignment} \times 0.05) + (\text{Team Presentation} \times 0.05)$$

The Final Examination contributes the remaining **$50\%$**:

$$\text{Final Score} = \text{CA Score} + (\text{Final Exam} \times 0.50)$$

> [!NOTE]
> **Resolution of Calculation Defect:**  
> The original recovered code contained an accidental double-weighting bug where the pre-weighted 50-mark CA score was multiplied by $0.5$ a second time (`(caScore * 0.5) + (finalExam * 0.5)`), effectively capping the maximum possible final score at $75\%$ and preventing students with perfect marks from ever reaching a GPA of $4.0$ or $4.33$. The publication version fixes this formulation so that the full $0\% - 100\%$ range and top GPA bracket are reachable.

---

### Track 2: Courses without Mid-Semester Examination

For courses evaluated primarily through continuous coursework, CA components contribute **35 marks** ($35\%$):

| Assessment Component | Individual Weight | Max Contribution |
| :--- | :---: | :---: |
| **Assignment 1** | $10\%$ | $10.0$ marks |
| **Assignment 2** | $10\%$ | $10.0$ marks |
| **Assignment 3** | $10\%$ | $10.0$ marks |
| **Discussion Forum Question** | $5\%$ | $5.0$ marks |
| **Total CA** | **$35\%$** | **$35.0$ marks** |

$$\text{CA Score} = (\text{Assignment 1} \times 0.10) + (\text{Assignment 2} \times 0.10) + (\text{Assignment 3} \times 0.10) + (\text{Discussion} \times 0.05)$$

$$\text{Final Score} = \text{CA Score} + (\text{Final Exam} \times 0.65)$$

> [!IMPORTANT]
> **Assessment Weighting Disclosure:**  
> In the non-mid-semester track, the final examination multiplier of $0.65$ ($65\%$) is an engineering assumption based on the remaining unallocated assessment weight ($35\% \text{ CA} + 65\% \text{ Final Exam} = 100\%$). It is not presented as an officially established Northrise University policy rule, but as the mathematical complement to the 35% coursework component.

---

## Grading Scale & GPA Determination

The program implements the **Northrise University 4.33 GPA scale**:

| Final Average Score Range | Grade Point | Academic Classification Remark |
| :---: | :---: | :--- |
| **85% – 100%** | **4.33** | *"Excellent! You have achieved the highest GPA."* |
| **80% – 84.99%** | **4.00** | *"Good job! Keep up the good work."* |
| **75% – 79.99%** | **3.67** | *"Good job! Keep up the good work."* |
| **70% – 74.99%** | **3.33** | *"Good job! Keep up the good work."* |
| **65% – 69.99%** | **3.00** | *"Good job! Keep up the good work."* |
| **60% – 64.99%** | **2.67** | *"You passed, but there's room for improvement."* |
| **55% – 59.99%** | **2.33** | *"You passed, but there's room for improvement."* |
| **50% – 54.99%** | **2.00** | *"You passed, but there's room for improvement."* |
| **0% – 49.99%** | **0.00** | *"Unfortunately, your overall GPA is low. Better luck next time."* |

### Cumulative Averaging Method

The program preserves the original academic averaging model:
1. Calculates the unweighted arithmetic mean of final course percentage scores across all enrolled courses:
   $$\text{Overall Score} = \frac{\sum_{i=1}^{N} \text{Final Score}_i}{N}$$
2. Maps the resulting cumulative percentage $\text{Overall Score}$ directly to the 4.33 GPA scale.

---

## Technical Enhancements & Portability

1. **Standard ISO C++ Memory Management:** Replaced the non-standard C99 variable-length array (`Course courses[numberOfCourses]`) with `std::vector<Course> courses(numberOfCourses)`. This eliminates MSVC compilation failures (`C2057` / `C2466`) and enables clean builds across all compliant C++11 toolchains.
2. **Robust Input Stream Validation:** Replaced basic `cin.ignore()` calls with `cin.ignore(numeric_limits<streamsize>::max(), '\n')`, preventing buffer corruption during mixed numeric and `getline()` string operations.
3. **Range & Type Enforcement:** Reusable helper functions (`readScore`, `readPositiveInt`, `readBoolean`, `readString`) reject negative scores, values $> 100$, non-numeric input, and empty strings with clear prompts.
4. **Division-by-Zero Protection:** Enforces course count $N \ge 1$, eliminating floating-point exceptions.
5. **Stream Termination (EOF) Handling:** Gracefully handles stream termination (e.g. piped inputs or `Ctrl+D` / `Ctrl+Z`), exiting cleanly without infinite retry loops.

---

## Compilation & Execution

Written in standard C++11 with no external library dependencies.

### Windows (GCC / MinGW)

```bash
g++ -std=c++11 -O2 -Wall -Wextra main.cpp -o ca_calculator.exe
.\ca_calculator.exe
```

### Windows (MSVC - Developer Command Prompt)

```cmd
cl /EHsc /std:c++14 /W4 main.cpp /Fe:ca_calculator.exe
ca_calculator.exe
```

### Linux / macOS

```bash
g++ -std=c++11 -O2 -Wall -Wextra main.cpp -o ca_calculator
./ca_calculator
```

---

## Automated Verification & CI

The repository includes:
1. **Python Specification Unit Tests (`tests/test_calculator.py`):**
   ```bash
   python -m unittest discover -s tests -v
   ```
2. **GitHub Actions Hosted CI Workflow (`.github/workflows/ci.yml`):**
   - Compiles native binaries on both Ubuntu (GCC) and Windows (MSVC).
   - Validates live execution, scoring accuracy, GPA threshold mappings, invalid score recoveries, and EOF handling.

---

## Limitations

- **Equal Course Weighting:** All courses are weighted equally; credit hour / unit weighting is not currently supported.
- **Fixed Assessment Breakdown:** Assessment components and percentage splits follow a predefined curriculum model and are not dynamically configurable at runtime.

---

## Author

**Mathews Chishimba**  
GitHub: [@matt-core-tech](https://github.com/matt-core-tech)
