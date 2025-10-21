#include <stdio.h> // Standard I/O library for printf and scanf

int main(void) {
    int score; // Variable to store user input for NFL score

    // Infinite loop to repeatedly ask user for scores
    while (1) {
        printf("Enter the NFL score (Enter 1 to stop): ");

        // Read an integer from the user
        int result = scanf("%d", &score);

        // Clear input buffer to remove any leftover characters
        while(getchar() != '\n');

        // If scanf did not read exactly one number, input is invalid
        if (result != 1) {
            printf("Invalid input. Please enter a number.\n\n");
            continue; // Go back to the start of the loop
        }

        // If the user enters 1, we stop the program
        if (score == 1) break;

        // Reject negative scores or zero, because NFL scores cannot be negative or 0. If it was 1 loop was already broken
        if (score < 2) {
            printf("Invalid score. Score must be at least 2.\n\n");
            continue;
        }

        // Print header for the combinations
        printf("Possible combinations of scoring plays if a team's score is %d:\n", score);

        // Five nested loops to try every combination of scoring plays
        // td2 = number of touchdowns with 2-point conversion (8 points each)
        for (int td2 = 0; td2 * 8 <= score; td2++) {
            // td1 = number of touchdowns with 1-point field goal (7 points each)
            for (int td1 = 0; td1 * 7 + td2 * 8 <= score; td1++) {
                // td = number of regular touchdowns (6 points each)
                for (int td = 0; td * 6 + td1 * 7 + td2 * 8 <= score; td++) {
                    // fg = number of field goals (3 points each)
                    for (int fg = 0; fg * 3 + td * 6 + td1 * 7 + td2 * 8 <= score; fg++) {
                        // safety = number of safeties (2 points each)
                        for (int safety = 0; safety * 2 + fg * 3 + td * 6 + td1 * 7 + td2 * 8 <= score; safety++) {
                            // Calculate the total score for this combination
                            int total = td2 * 8 + td1 * 7 + td * 6 + fg * 3 + safety * 2;

                            // If the total matches the user input, print the combination
                            if (total == score) {
                                printf("%d TD + 2pt, %d TD + FG, %d TD, %d 3pt FG, %d Safety\n",
                                       td2, td1, td, fg, safety);
                            }
                        }
                    }
                }
            }
        }
        printf("\n"); // Add a blank line for readability
    }

    return 0; // Program finished successfully
}
