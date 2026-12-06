# Network Bug - Custom PC Builder & Checker

This is our C programming lab project. It is a simple console program for a custom PC shop called Network Bug. A user can select a salesman, choose 6 PC parts, check if the parts are compatible with each other, calculate the total bill, and save the quotation in a text file.

## What the program does

- Lets the user choose a sales representative at the start.
- Shows a main menu to pick 6 parts: CPU, Motherboard, RAM, GPU, PSU, and Monitor.
- Checks hardware compatibility once all 6 parts are selected:
  - Matches CPU and Motherboard socket (AM4, AM5, LGA1700)
  - Matches RAM and Motherboard type (DDR4 or DDR5)
  - Checks if the PSU has enough wattage (CPU watt + GPU watt + 150W extra)
  - Warns if a 1440p or 4K monitor is selected without a dedicated GPU
- Calculates the total price and checks if it is within the user's budget.
- Saves the final quotation to a file named `pc_build.txt`.
- Handles invalid inputs (like typing letters instead of numbers) so the menu does not get stuck in a loop.

## Team Members

- **Md Yeasir Arafat Oyone** - Hardware struct and part lists, salesman selection, main menu, part selection, and input handling
- **Mehedi Hasan** - Compatibility checker function (`checkCompatibility`)
- **Syed Ammar Haider** - Bill calculation, budget check, and saving to file (`showBillAndSave`)

## How to Run

We built and tested this project using **Code::Blocks** (with the MinGW compiler).

1. Download `main.c` from this repository.
2. Open `main.c` in Code::Blocks.
3. Press **F9** (Build and Run) to compile and run the program.

*(When you choose to save the bill, `pc_build.txt` will be created automatically in the same folder as `main.c`.)*

## Screenshots
### 1. Salesman Selection & Main Menu
<img width="602" height="745" alt="Screenshot 2026-12-06 110514" src="https://github.com/user-attachments/assets/ad87478b-9bd3-4897-a70e-4c1e334f1003" />

### 2. Compatibility Check (Mismatch Found)
<img width="580" height="527" alt="Screenshot 2026-12-06 110829" src="https://github.com/user-attachments/assets/d070ba6a-8037-49d3-ac0d-e32ac703473b" />


### 3. Compatibility Check (Perfect Build)
<img width="462" height="523" alt="Screenshot 2026-12-06 110737" src="https://github.com/user-attachments/assets/f5da779b-95e0-402b-9804-b884d3fae778" />


### 4. Final Bill & Budget Status
<img width="632" height="819" alt="Screenshot 2026-12-06 110941" src="https://github.com/user-attachments/assets/3b2616e4-6da2-4b18-bf99-84aff4bb2ce5" />

### 5. Saved Quotation (`pc_build.txt`)
<img width="548" height="635" alt="Screenshot 2026-12-06 111234" src="https://github.com/user-attachments/assets/658496ec-089d-4f23-90b7-fbf9eff38580" />

