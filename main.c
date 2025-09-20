#include <stdio.h>
#include <string.h>

#define MAX 100

struct Student {
    int rollNo;
    char name[50];
    int marks;
};


void display(struct Student stu[], int n) {
    if (n == 0) {
        printf("\nNo records available!\n");
        return;
    }
    printf("\n%-8s %-20s %-6s\n", "RollNo", "Name", "Marks");
    printf("---------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-8d %-20s %-6d\n", stu[i].rollNo, stu[i].name, stu[i].marks);
    }
}

void insert(struct Student stu[], int *n) {
    if (*n >= MAX) {
        printf("\nRecord full. Cannot insert!\n");
        return;
    }
    printf("\nEnter Roll No: ");
    scanf("%d", &stu[*n].rollNo);
    getchar();
    printf("Enter Name: ");
    fgets(stu[*n].name, sizeof(stu[*n].name), stdin);
    stu[*n].name[strcspn(stu[*n].name, "\n")] = '\0';
    printf("Enter Marks: ");
    scanf("%d", &stu[*n].marks);
    (*n)++;
    printf("\nStudent inserted successfully!\n");
}

void delete(struct Student stu[], int *n, int roll) {
    int found = 0;
    for (int i = 0; i < *n; i++) {
        if (stu[i].rollNo == roll) {
            found = 1;
            for (int j = i; j < *n - 1; j++) {
                stu[j] = stu[j + 1];
            }
            (*n)--;
            printf("\nStudent with Roll No %d deleted!\n", roll);
            break;
        }
    }
    if (!found) printf("\nRecord not found!\n");
}

void update(struct Student stu[], int n, int roll) {
    for (int i = 0; i < n; i++) {
        if (stu[i].rollNo == roll) {
            getchar();
            printf("\nEnter new Name: ");
            fgets(stu[i].name, sizeof(stu[i].name), stdin);
            stu[i].name[strcspn(stu[i].name, "\n")] = '\0';
            printf("Enter new Marks: ");
            scanf("%d", &stu[i].marks);
            printf("\nRecord updated!\n");
            return;
        }
    }
    printf("\nRecord not found!\n");
}


void linearSearch(struct Student stu[], int n, int roll) {
    for (int i = 0; i < n; i++) {
        if (stu[i].rollNo == roll) {
            printf("\nFound: RollNo=%d, Name=%s, Marks=%d\n",
                   stu[i].rollNo, stu[i].name, stu[i].marks);
            return;
        }
    }
    printf("\nNot found!\n");
}

int binarySearch(struct Student stu[], int n, int roll) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (stu[mid].rollNo == roll) return mid;
        else if (stu[mid].rollNo < roll) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int interpolationSearch(struct Student stu[], int n, int roll) {
    int low = 0, high = n - 1;
    while (low <= high && roll >= stu[low].rollNo && roll <= stu[high].rollNo) {
        if (low == high) {
            if (stu[low].rollNo == roll) return low;
            return -1;
        }
        int pos = low + (((double)(high - low) / 
                         (stu[high].rollNo - stu[low].rollNo)) * 
                         (roll - stu[low].rollNo));
        if (stu[pos].rollNo == roll) return pos;
        if (stu[pos].rollNo < roll) low = pos + 1;
        else high = pos - 1;
    }
    return -1;
}


void bubbleSort(struct Student stu[], int n) {
    struct Student temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (stu[j].marks > stu[j + 1].marks) {
                temp = stu[j];
                stu[j] = stu[j + 1];
                stu[j + 1] = temp;
            }
        }
    }
}


void selectionSort(struct Student stu[], int n) {
    int min;
    struct Student temp;
    for (int i = 0; i < n - 1; i++) {
        min = i;
        for (int j = i + 1; j < n; j++) {
            if (stu[j].rollNo < stu[min].rollNo) min = j;
        }
        temp = stu[min];
        stu[min] = stu[i];
        stu[i] = temp;
    }
}

void insertionSort(struct Student stu[], int n) {
    struct Student key;
    for (int i = 1; i < n; i++) {
        key = stu[i];
        int j = i - 1;
        while (j >= 0 && stu[j].marks > key.marks) {
            stu[j + 1] = stu[j];
            j--;
        }
        stu[j + 1] = key;
    }
}

void quickSort(struct Student stu[], int low, int high) {
    if (low < high) {
        int i = low, j = high;
        struct Student pivot = stu[low], temp;
        while (i < j) {
            while (i < j && stu[j].rollNo >= pivot.rollNo) j--;
            if (i < j) stu[i++] = stu[j];
            while (i < j && stu[i].rollNo <= pivot.rollNo) i++;
            if (i < j) stu[j--] = stu[i];
        }
        stu[i] = pivot;
        quickSort(stu, low, i - 1);
        quickSort(stu, i + 1, high);
    }
}

void merge(struct Student stu[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    struct Student L[n1], R[n2];
    for (int i = 0; i < n1; i++) L[i] = stu[l + i];
    for (int j = 0; j < n2; j++) R[j] = stu[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i].marks <= R[j].marks) stu[k++] = L[i++];
        else stu[k++] = R[j++];
    }
    while (i < n1) stu[k++] = L[i++];
    while (j < n2) stu[k++] = R[j++];
}

void mergeSort(struct Student stu[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(stu, l, m);
        mergeSort(stu, m + 1, r);
        merge(stu, l, m, r);
    }
}


void filter(struct Student stu[], int n, int threshold) {
    int found = 0;
    printf("\nStudents scoring above %d:\n", threshold);
    for (int i = 0; i < n; i++) {
        if (stu[i].marks > threshold) {
            printf("RollNo=%d, Name=%s, Marks=%d\n",
                   stu[i].rollNo, stu[i].name, stu[i].marks);
            found = 1;
        }
    }
    if (!found) printf("No students found!\n");
}


int main() {
    struct Student stu[MAX];
    int n, choice, roll, threshold, pos;
    char dummy;

    printf("Enter number of students (max %d): ", MAX);
    scanf("%d", &n);
    getchar();

    for (int i = 0; i < n; i++) {
        printf("\nStudent %d:\n", i + 1);
        printf("Roll No: ");
        scanf("%d", &stu[i].rollNo);
        getchar();
        printf("Name: ");
        fgets(stu[i].name, sizeof(stu[i].name), stdin);
        stu[i].name[strcspn(stu[i].name, "\n")] = '\0';
        printf("Marks: ");
        scanf("%d", &stu[i].marks);
    }

    do {
        printf("\n===== Student Record Management =====\n");
        printf("1. Display Students\n");
        printf("2. Insert Student\n");
        printf("3. Delete Student\n");
        printf("4. Update Student\n");
        printf("5. Linear Search by Roll No\n");
        printf("6. Binary Search by Roll No\n");
        printf("7. Interpolation Search by Roll No\n");
        printf("8. Bubble Sort (Marks)\n");
        printf("9. Selection Sort (Roll No)\n");
        printf("10. Insertion Sort (Marks)\n");
        printf("11. Quick Sort (Roll No)\n");
        printf("12. Merge Sort (Marks)\n");
        printf("13. Filter (Above Threshold)\n");
        printf("14. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: display(stu, n); break;
            case 2: insert(stu, &n); break;
            case 3:
                printf("Enter Roll No to delete: ");
                scanf("%d", &roll);
                delete(stu, &n, roll);
                break;
            case 4:
                printf("Enter Roll No to update: ");
                scanf("%d", &roll);
                update(stu, n, roll);
                break;
            case 5:
                printf("Enter Roll No to search: ");
                scanf("%d", &roll);
                linearSearch(stu, n, roll);
                break;
            case 6:
                selectionSort(stu, n); // ensure sorted
                printf("Enter Roll No to search: ");
                scanf("%d", &roll);
                pos = binarySearch(stu, n, roll);
                if (pos != -1) printf("\nFound: %s (%d marks)\n", stu[pos].name, stu[pos].marks);
                else printf("\nNot found!\n");
                break;
            case 7:
                selectionSort(stu, n); // ensure sorted
                printf("Enter Roll No to search: ");
                scanf("%d", &roll);
                pos = interpolationSearch(stu, n, roll);
                if (pos != -1) printf("\nFound: %s (%d marks)\n", stu[pos].name, stu[pos].marks);
                else printf("\nNot found!\n");
                break;
            case 8: bubbleSort(stu, n); printf("\nSorted by Marks (Bubble)\n"); display(stu, n); break;
            case 9: selectionSort(stu, n); printf("\nSorted by Roll No (Selection)\n"); display(stu, n); break;
            case 10: insertionSort(stu, n); printf("\nSorted by Marks (Insertion)\n"); display(stu, n); break;
            case 11: quickSort(stu, 0, n - 1); printf("\nSorted by Roll No (Quick)\n"); display(stu, n); break;
            case 12: mergeSort(stu, 0, n - 1); printf("\nSorted by Marks (Merge)\n"); display(stu, n); break;
            case 13:
                printf("Enter threshold marks: ");
                scanf("%d", &threshold);
                filter(stu, n, threshold);
                break;
            case 14: printf("\nExiting...\n"); break;
            default: printf("\nInvalid choice!\n");
        }
    } while (choice != 14);

    return 0;
}

