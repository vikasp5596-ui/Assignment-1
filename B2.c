

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[20];
    int  emp_id;
    enum { FULL_TIME, CONTRACT } type;
    union {
        float salary;
        struct {
            float hourly_rate;
            int   hours_worked;
        } contract_info;
    } pay;
} Employee;

static float compute_pay(const Employee *emp) {
    if (emp->type == FULL_TIME) {
        return emp->pay.salary;
    }
    return emp->pay.contract_info.hourly_rate *
           (float)emp->pay.contract_info.hours_worked;
}

int main(void) {
    int n = 0;
    Employee *employees = NULL;
    double total_salary_bill = 0.0;

    printf("Enter number of employees: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Error: Number of employees must be a positive integer.\n");
        return EXIT_FAILURE;
    }

    employees = (Employee *)malloc((size_t)n * sizeof(Employee));
    if (employees == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        return EXIT_FAILURE;
    }
	int i;
    for ( i = 0; i < n; i++) {
        int type_choice = -1;

        printf("\n--- Enter details for Employee %d ---\n", i + 1);
        printf("Employee ID: ");
        if (scanf("%d", &employees[i].emp_id) != 1 || employees[i].emp_id <= 0) {
            fprintf(stderr, "Error: Invalid employee ID.\n");
            free(employees);
            return EXIT_FAILURE;
        }

        printf("Employee Name (single word, max 19 chars): ");
        if (scanf("%19s", employees[i].name) != 1) {
            fprintf(stderr, "Error: Invalid employee name.\n");
            free(employees);
            return EXIT_FAILURE;
        }

        printf("Employee Type (0 = Full-Time, 1 = Contract): ");
        if (scanf("%d", &type_choice) != 1 || (type_choice != 0 && type_choice != 1)) {
            fprintf(stderr, "Error: Employee type must be 0 (Full-Time) or 1 (Contract).\n");
            free(employees);
            return EXIT_FAILURE;
        }

        if (type_choice == 0) {
            employees[i].type = FULL_TIME;
            printf("Monthly Salary (Rs.): ");
            if (scanf("%f", &employees[i].pay.salary) != 1 || employees[i].pay.salary < 0.0f) {
                fprintf(stderr, "Error: Invalid monthly salary.\n");
                free(employees);
                return EXIT_FAILURE;
            }
        } else {
            employees[i].type = CONTRACT;
            printf("Hourly Rate (Rs.): ");
            if (scanf("%f", &employees[i].pay.contract_info.hourly_rate) != 1 ||
                employees[i].pay.contract_info.hourly_rate < 0.0f) {
                fprintf(stderr, "Error: Invalid hourly rate.\n");
                free(employees);
                return EXIT_FAILURE;
            }
            printf("Hours Worked: ");
            if (scanf("%d", &employees[i].pay.contract_info.hours_worked) != 1 ||
                employees[i].pay.contract_info.hours_worked < 0) {
                fprintf(stderr, "Error: Invalid hours worked.\n");
                free(employees);
                return EXIT_FAILURE;
            }
        }
    }

   
    printf("\n============================================================\n");
    printf("                    EMPLOYEE PAYSLIPS                       \n");
    printf("============================================================\n");

    for ( i = 0; i < n; i++) {
        float net_pay = compute_pay(&employees[i]);
        total_salary_bill += (double)net_pay;

        printf("Payslip #%d\n", i + 1);
        printf("  Employee ID   : %d\n", employees[i].emp_id);
        printf("  Name          : %s\n", employees[i].name);

        if (employees[i].type == FULL_TIME) {
            printf("  Type          : Full-Time\n");
            printf("  Pay Basis     : Fixed Monthly Salary\n");
            printf("  Total Pay     : Rs. %.2f\n", net_pay);
        } else {
            printf("  Type          : Contract\n");
            printf("  Pay Basis     : Rs. %.2f/hr x %d hrs\n",
                   employees[i].pay.contract_info.hourly_rate,
                   employees[i].pay.contract_info.hours_worked);
            printf("  Total Pay     : Rs. %.2f\n", net_pay);
        }
        printf("------------------------------------------------------------\n");
    }

    printf("Total Company Salary Bill (%d employees): Rs. %.2f\n", n, total_salary_bill);
    printf("============================================================\n");

    free(employees);
    employees = NULL;

    return EXIT_SUCCESS;
}
