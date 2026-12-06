#include <stdio.h>
#include <string.h>

// Hardware details structure
struct Part {
    char name[30];
    char socket[15];   // CPU/Mobo socket or Monitor resolution
    char ramType[10];  // DDR4 / DDR5
    int watt;
    int price;
};

// Sales Representatives (Team Members in Order)
char salesmen[3][30] = {
    "Md Yeasir Arafat Oyone",
    "Mehedi Hasan",
    "Syed Ammar Haider"
};

// Simple Hardware Lists
struct Part cpu[7] = {
    {"Ryzen 3",  "AM4",     "None", 65,  10000},
    {"Ryzen 5",  "AM5",     "None", 65,  20000},
    {"Ryzen 7",  "AM5",     "None", 105, 32000},
    {"Intel i3", "LGA1700", "None", 60,  12000},
    {"Intel i5", "LGA1700", "None", 65,  18000},
    {"Intel i7", "LGA1700", "None", 125, 35000},
    {"Intel i9", "LGA1700", "None", 150, 55000}
};

struct Part mobo[5] = {
    {"B550", "AM4",     "DDR4", 0, 12000},
    {"B650", "AM5",     "DDR5", 0, 18000},
    {"H610", "LGA1700", "DDR4", 0, 10000},
    {"B760", "LGA1700", "DDR5", 0, 16000},
    {"Z790", "LGA1700", "DDR5", 0, 28000}
};

struct Part ram[2] = {
    {"DDR4 (16GB)", "None", "DDR4", 0, 5000},
    {"DDR5 (16GB)", "None", "DDR5", 0, 7500}
};

struct Part gpu[4] = {
    {"Nvidia RTX GPU", "None", "None", 250, 35000},
    {"AMD RX GPU",     "None", "None", 200, 28000},
    {"Intel Arc GPU",  "None", "None", 225, 25000},
    {"No GPU",         "None", "None", 0,   0}
};

struct Part psu[3] = {
    {"450W PSU", "None", "None", 450, 3500},
    {"500W PSU", "None", "None", 500, 4500},
    {"650W PSU", "None", "None", 650, 6500}
};

struct Part monitor[3] = {
    {"1080p Full HD Monitor", "1080p", "None", 30, 14000},
    {"1440p 2K Monitor",      "1440p", "None", 40, 26000},
    {"4K UHD Monitor",        "4K",    "None", 50, 42000}
};

// Store selected index (-1 means not selected yet)
int selSalesman = 0;
int selCpu = -1, selMobo = -1, selRam = -1;
int selGpu = -1, selPsu = -1, selMon = -1;

// ================= MEMBER 1 START: Salesman, Menu & Part Selection =================
void selectSalesman() {
    int i, ch;
    printf("==========================================\n");
    printf("          WELCOME TO NETWORK BUG\n");
    printf("      CUSTOM PC BUILDER & CHECKER\n");
    printf("==========================================\n");
    printf("Select your Sales Representative:\n\n");

    for (i = 0; i < 3; i++) {
        printf("  %d. %s\n", i + 1, salesmen[i]);
    }

  printf("\nEnter choice (1-3): ");
    while (scanf("%d", &ch) != 1 || ch < 1 || ch > 3) {
        while (getchar() != '\n'); // Clear wrong input
        printf("Invalid choice! Enter 1 to 3: ");
    }
    selSalesman = ch - 1;
    printf("\n>> Hello! %s will assist you today.\n", salesmen[selSalesman]);
}

void showMenu() {
    printf("\n==========================================\n");
    printf("               NETWORK BUG\n");
    printf("      CUSTOM PC BUILDER & CHECKER\n");
    printf("==========================================\n");
    printf("Sales Rep  : %s\n", salesmen[selSalesman]);
    printf("------------------------------------------\n");

    printf("1. CPU         : ");
    if (selCpu == -1) printf("[Not Selected]\n");
    else printf("%s (%d Tk)\n", cpu[selCpu].name, cpu[selCpu].price);

    printf("2. Motherboard : ");
    if (selMobo == -1) printf("[Not Selected]\n");
    else printf("%s (%d Tk)\n", mobo[selMobo].name, mobo[selMobo].price);

    printf("3. RAM         : ");
    if (selRam == -1) printf("[Not Selected]\n");
    else printf("%s (%d Tk)\n", ram[selRam].name, ram[selRam].price);

    printf("4. GPU         : ");
    if (selGpu == -1) printf("[Not Selected]\n");
    else printf("%s (%d Tk)\n", gpu[selGpu].name, gpu[selGpu].price);

    printf("5. PSU         : ");
    if (selPsu == -1) printf("[Not Selected]\n");
    else printf("%s (%d Tk)\n", psu[selPsu].name, psu[selPsu].price);

    printf("6. Monitor     : ");
    if (selMon == -1) printf("[Not Selected]\n");
    else printf("%s (%d Tk)\n", monitor[selMon].name, monitor[selMon].price);

    printf("------------------------------------------\n");
    printf("7. Check Compatibility\n");
    printf("8. View Total Bill & Save Quotation\n");
    printf("0. Exit\n");
    printf("==========================================\n");
}

int selectPart(struct Part list[], int count, const char title[], int mode) {
    int i, ch;
    printf("\n--- Select %s ---\n", title);
    for (i = 0; i < count; i++) {
        if (mode == 1) {
            printf("%d. %s (%s) - %d Tk\n", i + 1, list[i].name, list[i].socket, list[i].price);
        } else if (mode == 2) {
            printf("%d. %s (%s, %s) - %d Tk\n", i + 1, list[i].name, list[i].socket, list[i].ramType, list[i].price);
        } else {
            printf("%d. %s - %d Tk\n", i + 1, list[i].name, list[i].price);
        }
    }

  printf("Enter choice (1-%d): ", count);
    while (scanf("%d", &ch) != 1 || ch < 1 || ch > count) {
        while (getchar() != '\n'); // Clear wrong input
        printf("Invalid choice! Enter 1 to %d: ", count);
    }
    return ch - 1;
}
// ================= MEMBER 1 END =================

// ================= MEMBER 2 START =================
    // Member 2 (Mehedi // ================= MEMBER 2 START: Compatibility Checker =================
    void checkCompatibility() {
    // 0. Check if all 6 parts are selected
    if (selCpu == -1 || selMobo == -1 || selRam == -1 ||
        selGpu == -1 || selPsu == -1 || selMon == -1) {
        printf("\n[!] Please select all 6 parts first!\n");
        return;
    }

    // Store selected parts in simple variable names
    struct Part myCpu  = cpu[selCpu];
    struct Part myMobo = mobo[selMobo];
    struct Part myRam  = ram[selRam];
    struct Part myGpu  = gpu[selGpu];
    struct Part myPsu  = psu[selPsu];
    struct Part myMon  = monitor[selMon];

    int issues = 0;
    int needWatt = myCpu.watt + myGpu.watt + 150;

    printf("\n========= COMPATIBILITY REPORT =========\n");

    // 1. CPU & Motherboard socket check
    if (strcmp(myCpu.socket, myMobo.socket) == 0) {
        printf("[OK] CPU & Motherboard match (%s)\n", myCpu.socket);
    } else {
        printf("[MISMATCH] CPU (%s) & Motherboard (%s) do not match!\n", myCpu.socket, myMobo.socket);
        issues++;
    }

    // 2. RAM & Motherboard type check
    if (strcmp(myRam.ramType, myMobo.ramType) == 0) {
        printf("[OK] RAM & Motherboard match (%s)\n", myRam.ramType);
    } else {
        printf("[MISMATCH] RAM (%s) & Motherboard (%s) do not match!\n", myRam.ramType, myMobo.ramType);
        issues++;
    }

    // 3. Power Supply check
    if (myPsu.watt >= needWatt) {
        printf("[OK] PSU is enough (Need: %dW, Selected: %dW)\n", needWatt, myPsu.watt);
    } else {
        printf("[MISMATCH] Low PSU! Need %dW, Selected %dW.\n", needWatt, myPsu.watt);
        issues++;
    }

    // 4. Monitor & GPU check
    if (strcmp(myGpu.name, "No GPU") == 0 && strcmp(myMon.socket, "1080p") != 0) {
        printf("[MISMATCH] %s needs a dedicated GPU!\n", myMon.name);
        issues++;
    } else {
        printf("[OK] Monitor (%s) is compatible.\n", myMon.socket);
    }

    // Final Result
    printf("----------------------------------------\n");
    if (issues == 0) {
        printf("Status: Perfect Build! No issues found.\n");
    } else {
        printf("Status: %d issue(s) found! Please change parts.\n", issues);
    }
}
// ================= MEMBER 2 END =================Hasan) will add compatibility checker code here
}
// ================= MEMBER 2 END =================

// ================= MEMBER 3 START: Bill & File Save =================
void showBillAndSave() {
    if (selCpu == -1 || selMobo == -1 || selRam == -1 ||
        selGpu == -1 || selPsu == -1 || selMon == -1) {
        printf("\n[!] Please select all 6 parts first!\n");
        return;
    }

    char userName[50];
    int budget, save;
    int total = cpu[selCpu].price + mobo[selMobo].price + ram[selRam].price
                + gpu[selGpu].price + psu[selPsu].price + monitor[selMon].price;

    printf("\nEnter your name: ");
    scanf(" %[^\n]", userName);
    printf("Enter your budget (Tk): ");
    scanf("%d", &budget);

    printf("\n=========================================\n");
    printf("               NETWORK BUG\n");
    printf("             FINAL PC BILL\n");
    printf("=========================================\n");
    printf("Customer    : %s\n", userName);
    printf("Served By   : %s\n", salesmen[selSalesman]);
    printf("-----------------------------------------\n");
    printf("CPU         : %s (%d Tk)\n", cpu[selCpu].name, cpu[selCpu].price);
    printf("Motherboard : %s (%d Tk)\n", mobo[selMobo].name, mobo[selMobo].price);
    printf("RAM         : %s (%d Tk)\n", ram[selRam].name, ram[selRam].price);
    printf("GPU         : %s (%d Tk)\n", gpu[selGpu].name, gpu[selGpu].price);
    printf("PSU         : %s (%d Tk)\n", psu[selPsu].name, psu[selPsu].price);
    printf("Monitor     : %s (%d Tk)\n", monitor[selMon].name, monitor[selMon].price);
    printf("-----------------------------------------\n");
    printf("Total Cost  : %d Tk\n", total);
    printf("Your Budget : %d Tk\n", budget);

    if (total <= budget) {
        printf("Status      : Within Budget (Saved %d Tk)\n", budget - total);
    } else {
        printf("Status      : Over Budget by %d Tk!\n", total - budget);
    }

    printf("\nSave bill to file? (1 = Yes, 0 = No): ");
    scanf("%d", &save);

    if (save == 1) {
        FILE *fp = fopen("pc_build.txt", "w");
        if (fp == NULL) {
            printf("Error: Could not create file!\n");
            return;
        }
        fprintf(fp, "=========================================\n");
        fprintf(fp, "               NETWORK BUG\n");
        fprintf(fp, "        CUSTOM PC BUILD QUOTATION\n");
        fprintf(fp, "=========================================\n");
        fprintf(fp, "Customer    : %s\n", userName);
        fprintf(fp, "Served By   : %s\n", salesmen[selSalesman]);
        fprintf(fp, "-----------------------------------------\n");
        fprintf(fp, "CPU         : %s (%d Tk)\n", cpu[selCpu].name, cpu[selCpu].price);
        fprintf(fp, "Motherboard : %s (%d Tk)\n", mobo[selMobo].name, mobo[selMobo].price);
        fprintf(fp, "RAM         : %s (%d Tk)\n", ram[selRam].name, ram[selRam].price);
        fprintf(fp, "GPU         : %s (%d Tk)\n", gpu[selGpu].name, gpu[selGpu].price);
        fprintf(fp, "PSU         : %s (%d Tk)\n", psu[selPsu].name, psu[selPsu].price);
        fprintf(fp, "Monitor     : %s (%d Tk)\n", monitor[selMon].name, monitor[selMon].price);
        fprintf(fp, "-----------------------------------------\n");
        fprintf(fp, "Total Cost  : %d Tk\n", total);
        fprintf(fp, "Your Budget : %d Tk\n", budget);
        fclose(fp);
        printf("Saved to 'pc_build.txt' successfully!\n");
    }
}

// ================= MEMBER 3 END =================

// ================= MAIN FUNCTION =================
int main() {
    int choice;

    // Step 1: Customer selects a Sales Representative
    selectSalesman();

    // Step 2: Main PC Builder Menu
    while (1) {
        showMenu();
        printf("Enter your choice: ");
    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n'); // Clear wrong input
        printf("\nInvalid choice! Please enter a number.\n");
        continue;
    }
        switch (choice) {
            case 1:
                selCpu = selectPart(cpu, 7, "CPU", 1);
                break;
            case 2:
                selMobo = selectPart(mobo, 5, "Motherboard", 2);
                break;
            case 3:
                selRam = selectPart(ram, 2, "RAM", 0);
                break;
            case 4:
                selGpu = selectPart(gpu, 4, "GPU", 0);
                break;
            case 5:
                selPsu = selectPart(psu, 3, "PSU", 0);
                break;
            case 6:
                selMon = selectPart(monitor, 3, "Monitor", 0);
                break;
            case 7:
                checkCompatibility();
                break;
            case 8:
                showBillAndSave();
                break;
            case 0:
                printf("\nThank you for visiting Network Bug! (Assisted by %s)\n", salesmen[selSalesman]);
                return 0;
            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }
}
