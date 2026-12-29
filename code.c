#include <stdio.h>
#define MAX 100
#define SLOTS 10

/* returns the position of key in list, or -1 */
int find(int list[], int n, int key)
{
    int i;
    for (i = 0; i < n; i++)
        if (list[i] == key)
            return i;
    return -1;
}

int main()
{
    int doctor[MAX], patient[MAX];
    int slot[MAX][SLOTS] = {0};
    int d = 0, p = 0;
    int choice, id, pid, s, di;
    int wards, beds, patients, total, avail, vacant;

    while (1)
    {
        printf("\n--- HOSPITAL MANAGEMENT ---");
        printf("\n1. Add Doctor\n2. Register Patient");
        printf("\n3. Book Appointment\n4. Cancel Appointment");
        printf("\n5. Bed Status\n6. Exit");
        printf("\nEnter choice: ");

        if (scanf("%d", &choice) != 1)
            return 0;

        switch (choice)
        {
            case 1:
                printf("Enter Doctor ID: ");
                scanf("%d", &id);

                if (d < MAX && id > 0 && find(doctor, d, id) == -1)
                {
                    doctor[d++] = id;
                    printf("Doctor added successfully!\n");
                }
                else
                    printf("Cannot add doctor!\n");
                break;

            case 2:
                printf("Enter Patient ID: ");
                scanf("%d", &pid);

                if (p < MAX && pid > 0 && find(patient, p, pid) == -1)
                {
                    patient[p++] = pid;
                    printf("Patient registered!\n");
                }
                else
                    printf("Cannot register patient!\n");
                break;

            case 3:
            case 4:
                printf("Enter Doctor ID: ");
                scanf("%d", &id);

                printf("Enter Patient ID: ");
                scanf("%d", &pid);

                printf("Enter Slot (1-10): ");
                scanf("%d", &s);

                di = find(doctor, d, id);

                if (di == -1 || find(patient, p, pid) == -1 || s < 1 || s > SLOTS)
                    printf("Invalid details!\n");

                else if (choice == 3 && slot[di][s - 1] == 0)
                {
                    slot[di][s - 1] = pid;
                    printf("Appointment booked successfully!\n");
                }

                else if (choice == 3)
                    printf("Slot already booked!\n");

                else if (slot[di][s - 1] == pid)
                {
                    slot[di][s - 1] = 0;
                    printf("Appointment cancelled!\n");
                }

                else
                    printf("No such appointment!\n");
                break;

            case 5:
                printf("Enter wards, beds per ward, admitted patients: ");
                scanf("%d %d %d", &wards, &beds, &patients);

                if (wards > 0 && beds > 0 && patients >= 0 &&
                    patients <= wards * beds)
                {
                    total = wards * beds;
                    avail = wards * beds;
                    vacant = avail - patients;

                    printf("Total beds = %d, Vacant = %d\n", total, vacant);
                }
                else
                    printf("Invalid bed details!\n");
                break;

            case 6:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
