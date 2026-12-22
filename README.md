# Blood Bank and Donor Management System

A menu-driven C program that keeps donor details and blood stock records.

**C Programming, Assignment No. 2 (Mini Project)**
Department of Computer Science, KPR Institute of Engineering and Technology, Coimbatore

| S. No. | Name | Register Number |
|---|---|---|
| 1 | Prince Gupta | 26CS464 |
| 2 | Prince Shah | 26CS465 |

**Submitted to:** Dr. Priyadharshini M
**Submission date:** 23 December 2026

> The stock values are sample data for academic use. This program is not intended for real medical or blood bank use.

## Features

| Option | Action | Function |
|---|---|---|
| 1 | Register a donor | `registerDonor()` |
| 2 | Display donors | `displayDonors()` |
| 3 | Search donors by blood group | `searchDonor()` |
| 4 | Record a donation (adds 1 unit) | `recordDonation()` |
| 5 | Check blood availability | `checkAvailability()` |
| 6 | Handle an emergency request | `emergencyRequest()` |
| 7 | Exit | |

## Requirements

- Windows
- Dev-C++ with GCC, or any standard C compiler

## How to Run

Save the source code from the project report as `blood_bank.c`.

In Dev-C++, open the file and press **F11** (Compile & Run).

From a command line:

```bash
gcc blood_bank.c -o blood_bank
blood_bank        # Windows
./blood_bank      # Linux / macOS
```

## Initial Blood Stock

| A+ | A- | B+ | B- | AB+ | AB- | O+ | O- |
|---|---|---|---|---|---|---|---|
| 5 | 3 | 5 | 2 | 3 | 2 | 6 | 4 |

Total: 30 units

## Output Files

| File | Contents |
|---|---|
| `donors.txt` | Registered donor details |
| `donations.txt` | Donation history |
| `requests.txt` | Emergency blood requests, including those that could not be met |

New records are appended to these files.

## C Concepts Used

- **Arrays:** `donors[100]` and `stock[8]`
- **Structures:** `Donor`, `BloodUnit`, `BloodRequest`
- **Union:** card number or other ID
- **Pointers:** passing records to functions
- **File handling:** `fopen()`, `fprintf()`, `fclose()`
- **Storage classes:** `static`, `register`, `auto`, `extern`
- **Strings:** `strcmp()` to match blood groups
- **Control statements:** `if`, `switch`, `for`, `do-while`

## Sample Run

```text
Enter your choice: 6
Enter patient name: Ramesh
Enter required blood group: A+
Enter required units: 2

Blood available!
Emergency request completed.
Remaining stock: 3 units
```

## Limitations

- Donor records and stock are not reloaded from the files, so they reset on each run.
- Blood groups must be typed in capitals (for example, `AB+`).
- Donor age is not checked for eligibility, and duplicate donor IDs are allowed.
- Typing a letter where a number is expected can make the menu loop endlessly.

## References

- E. Balagurusamy, *Programming in ANSI C*, McGraw Hill Education.
- B. W. Kernighan and D. M. Ritchie, *The C Programming Language*, 2nd Edition, Prentice Hall.
- C Programming class notes and laboratory materials.
