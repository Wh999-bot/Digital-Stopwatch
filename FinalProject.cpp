#include "pico/stdlib.h"
#include <cstdint>
#include <cstdio>

// Display settings
constexpr bool DIGIT_ON = false;
constexpr bool DIGIT_OFF = true;
constexpr uint COLON_PIN = 12;

// =====================================
// CLASS 1: Stopwatch
// =====================================

class Stopwatch {
private:
    uint64_t startTime = 0;
    uint64_t savedTime = 0;
    bool running = false;

public:
    void start() {
        if (!running) {
            startTime = time_us_64();
            running = true;
        }
    }

    void stop() {
        if (running) {
            savedTime += time_us_64() - startTime;
            running = false;
        }
    }

    void reset() {
        savedTime = 0;
        running = false;
    }

    bool isRunning() const {
        return running;
    }

    uint64_t getTime() const {
        uint64_t elapsed = savedTime;

        if (running) {
            elapsed += time_us_64() - startTime;
        }

        return elapsed / 1000;
    }
};

// =====================================
// CLASS 2: Button
// =====================================

class Button {
private:
    uint pin;
    bool lastReading = false;
    bool stableState = false;
    uint64_t lastChange = 0;

public:
    explicit Button(uint gpio) : pin(gpio) {
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_IN);
        gpio_pull_up(pin);
    }

    bool pressed() {
        bool current = (gpio_get(pin) == 0);
        uint64_t now = time_us_64();

        if (current != lastReading) {
            lastReading = current;
            lastChange = now;
        }

        // Debounce for 30 milliseconds
        if (now - lastChange >= 30000 &&
            current != stableState) {

            stableState = current;

            if (stableState) {
                return true;
            }
        }

        return false;
    }
};

// =====================================
// CLASS 3: SevenSegmentDisplay
// =====================================

class SevenSegmentDisplay {
private:
    const uint segmentPins[8] = {
        0, 1, 2, 3, 4, 5, 6, 7
    };

    const uint digitPins[4] = {
        8, 9, 10, 11
    };

    uint currentDigit = 0;

    // Common-cathode digit patterns
    const uint8_t numbers[10] = {
        0x3F, 0x06, 0x5B, 0x4F, 0x66,
        0x6D, 0x7D, 0x07, 0x7F, 0x6F
    };

public:
    SevenSegmentDisplay() {

        // Initialize segment pins
        for (int i = 0; i < 8; i++) {
            gpio_init(segmentPins[i]);
            gpio_set_dir(segmentPins[i], GPIO_OUT);
            gpio_put(segmentPins[i], false);
        }

        // Initialize digit pins
        for (int i = 0; i < 4; i++) {
            gpio_init(digitPins[i]);
            gpio_put(digitPins[i], DIGIT_OFF);
            gpio_set_dir(digitPins[i], GPIO_OUT);
        }

        // Initialize colon
        gpio_init(COLON_PIN);
        gpio_set_dir(COLON_PIN, GPIO_OUT);
        gpio_put(COLON_PIN, false);
    }

    void displayTime(uint64_t milliseconds) {

        uint64_t totalSeconds = milliseconds / 1000;

        uint minutes = (totalSeconds / 60) % 100;
        uint seconds = totalSeconds % 60;

        uint digits[4] = {
            minutes / 10,
            minutes % 10,
            seconds / 10,
            seconds % 10
        };

        // Turn off all digits
        for (int i = 0; i < 4; i++) {
            gpio_put(digitPins[i], DIGIT_OFF);
        }

        // Select the correct number pattern
        uint8_t pattern = numbers[digits[currentDigit]];

        for (int i = 0; i < 8; i++) {
            gpio_put(segmentPins[i], (pattern >> i) & 1);
        }

        // Blink colon every 500 milliseconds
        gpio_put(COLON_PIN,
                 (currentDigit == 1) &&
                 ((milliseconds / 500) % 2 == 0));

        // Activate the current digit
        gpio_put(digitPins[currentDigit], DIGIT_ON);

        currentDigit = (currentDigit + 1) % 4;

        sleep_us(1000);
    }
};

// =====================================
// MAIN PROGRAM
// =====================================

int main() {

    stdio_init_all();
    sleep_ms(2000);

    Stopwatch stopwatch;

    Button startButton(14);  // Green button
    Button stopButton(15);   // Red button

    SevenSegmentDisplay display;

    printf("Digital Stopwatch Ready!\n");
    printf("Green = Start/Resume\n");
    printf("Red = Stop/Reset\n\n");

    uint64_t lastPrintedSecond = UINT64_MAX;

    while (true) {

        // Green button: Start or resume
        if (startButton.pressed()) {

            if (!stopwatch.isRunning()) {
                stopwatch.start();
                printf("[START]\n");
            }
        }

        // Red button: Stop or reset
        if (stopButton.pressed()) {

            if (stopwatch.isRunning()) {
                stopwatch.stop();
                printf("[STOP]\n");
            }

            else {
                stopwatch.reset();
                lastPrintedSecond = UINT64_MAX;
                printf("[RESET]\n");
            }
        }

        // Get elapsed time
        uint64_t ms = stopwatch.getTime();

        // Update seven-segment display
        display.displayTime(ms);

        // Print elapsed time once every second
        uint64_t totalSeconds = ms / 1000;

        if (totalSeconds != lastPrintedSecond) {

            lastPrintedSecond = totalSeconds;

            printf("%02lu:%02lu\n",
                   (unsigned long)((totalSeconds / 60) % 100),
                   (unsigned long)(totalSeconds % 60));
        }
    }
}
