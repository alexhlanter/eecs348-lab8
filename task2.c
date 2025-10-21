#include <stdio.h>  // Standard I/O library for printf and scanf
#include <ctype.h>  // For toupper() to handle both lowercase and uppercase letters

// Function to convert any temperature to Celsius, will make input temp into celsius based on input scale
double toCelsius(double temp, char scale) {
    switch (scale) { //Use switch to select return based on case
        case 'C': return temp;              // Already Celsius
        case 'F': return (temp - 32) * 5 / 9; // Fahrenheit to Celsius
        case 'K': return temp - 273.15;    // Kelvin to Celsius
        default: return 0.0;                // Should never happen
    }
}

// Function to convert a Celsius temperature to target scale, change celsius from modified input into output
double fromCelsius(double tempC, char target) {
    switch (target) { //Use switch to select return based on case
        case 'C': return tempC;             // Celsius to Celsius
        case 'F': return tempC * 9 / 5 + 32; // Celsius to Fahrenheit
        case 'K': return tempC + 273.15;    // Celsius to Kelvin
        default: return 0.0;                 // Should never happen
    }
}

// Function to categorize temperature (in Celsius) into ranges
const char* getCategory(double tempC) {
    if (tempC < 0) return "Freezing";
    else if (tempC < 10) return "Cold";
    else if (tempC < 25) return "Comfortable";
    else if (tempC < 35) return "Hot";
    else return "Extreme Heat";
}

// Function to provide a weather advisory based on the category (identified with first letter)
const char* getAdvisory(const char* category) {
    if (category[0] == 'F') return "Stay warm! Wear a jacket.";
    if (category[0] == 'C') return "Wear something cozy.";
    if (category[0] == 'H') return "Drink lots of water!";
    if (category[0] == 'E') return "Stay indoors, avoid heat!";
    return "Enjoy the weather!";
}

int main(void) {
    double temp; // Variable to store input temperature
    char from, to; // Variables for original and target scale

    while (1) {
        // Prompt user for temperature value
        printf("Enter the temperature value: ");
        int result = scanf("%lf", &temp); // Read as double
        while (getchar() != '\n');        // Clear input buffer

        if (result != 1) {
            printf("Invalid temperature. Please enter a numeric value.\n\n");
            continue; // Retry
        }

        // Prompt for original scale
        printf("Enter the original scale (C, F, or K): ");
        if (scanf(" %c", &from) != 1) {  // Read a single char
            while (getchar() != '\n');
            printf("Invalid input. Please enter C, F, or K.\n\n");
            continue;
        }
        while (getchar() != '\n');

        from = toupper(from); // Convert to uppercase for simplicity

        if (from != 'C' && from != 'F' && from != 'K') {
            printf("Invalid scale. Please enter C, F, or K.\n\n");
            continue;
        }

        // Prompt for target scale
        printf("Enter the scale to convert to (C, F, or K): ");
        if (scanf(" %c", &to) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Please enter C, F, or K.\n\n");
            continue;
        }
        while (getchar() != '\n');

        to = toupper(to); // Convert to uppercase

        if (to != 'C' && to != 'F' && to != 'K') {
            printf("Invalid target scale. Please enter C, F, or K.\n\n");
            continue;
        }

        // Perform conversion
        double tempC = toCelsius(temp, from);     // Convert input to Celsius
        double converted = fromCelsius(tempC, to); // Convert Celsius to target
        const char* category = getCategory(tempC); // Get category based on Celsius
        const char* advisory = getAdvisory(category); // Get advisory

        // Display results
        printf("Converted temperature: %.2f %c\n", converted, to);
        printf("Temperature category: %s\n", category);
        printf("Weather advisory: %s\n\n", advisory);

        break; // Exit after successful conversion
    }

    return 0; // Program finished successfully
}
