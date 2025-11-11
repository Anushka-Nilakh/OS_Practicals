parent process - parent.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// Bubble sort function
void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    int n, i;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d integers:\n", n);
    for (i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    // Sort the array BEFORE forking
    bubbleSort(arr, n);

    printf("\nParent Process (PID: %d)\n", getpid());
    printf("Sorted array (Bubble Sort): ");
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } 
    else if (pid == 0) {
        // Child process - prepare arguments for execve
        char *args[n + 2];  // +2 for program name and NULL terminator
        args[0] = "./child";  // program name

        // Convert sorted integers to strings
        for (i = 0; i < n; i++) {
            char *num = malloc(10);
            sprintf(num, "%d", arr[i]);
            args[i + 1] = num;
        }
        args[n + 1] = NULL;

        // Execute child program
        execve("./child", args, NULL);
        perror("execve failed");
        exit(1);
    } 
    else {
        // Parent process waits for child to finish
        wait(NULL);
        printf("\nParent process completed.\n");
    }

    return 0;
}




child process- child.c
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("No array elements received!\n");
        return 1;
    }

    printf("\nChild Process (Reverse Display):\n");

    for (int i = argc - 1; i >= 1; i--) {
        printf("%s ", argv[i]);
    }
    printf("\n");

    return 0;
}

To run -
gcc parent.c -o parent
gcc child.c -o child
./parent
