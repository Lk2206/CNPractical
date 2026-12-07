
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

const int HALF_WIDTH = 4;

enum Level {
    LOW = -1,
    ZERO = 0,
    HIGH = 1
};

void drawWaveform(const string& title,
                  const vector<int>& signal,
                  const string& bits) {

    cout << "\n" << title << "\n";

    const int rows = 5;
    const int width = signal.size() * HALF_WIDTH + 1;

    vector<string> canvas(rows, string(width, ' '));

    auto rowForLevel = [](int level) {
        if (level == HIGH) return 0;
        if (level == ZERO) return 2;
        return 4;
    };

    auto horizontalChar = [](int level) {
        if (level == HIGH) return '-';
        if (level == ZERO) return '.';
        return '_';
    };

    // Draw horizontal signal levels
    for (size_t i = 0; i < signal.size(); i++) {

        int y = rowForLevel(signal[i]);
        int xStart = i * HALF_WIDTH;

        for (int x = xStart;
             x < xStart + HALF_WIDTH; x++) {

            canvas[y][x] = horizontalChar(signal[i]);
        }
    }

    // Draw vertical transitions
    for (size_t i = 1; i < signal.size(); i++) {

        if (signal[i] == signal[i - 1])
            continue;

        int x = i * HALF_WIDTH;

        int y1 = rowForLevel(signal[i - 1]);
        int y2 = rowForLevel(signal[i]);

        int top = min(y1, y2);
        int bottom = max(y1, y2);

        for (int y = top; y <= bottom; y++) {
            canvas[y][x] = '|';
        }
    }

    // Display binary bits
    cout << "Bits:       ";

    for (char bit : bits) {
        cout << bit;

        for (int i = 1; i < HALF_WIDTH * 2; i++)
            cout << ' ';
    }

    cout << "\n";

    // Display clock
    cout << "Clock:      ";

    for (size_t i = 0; i < signal.size(); i++) {
        cout << (i % 2 == 0 ? "----" : "____");
    }

    cout << "\n";

    // Display waveform
    cout << "Signal:\n";
    cout << " HIGH       " << canvas[0] << "\n";
    cout << "            " << canvas[1] << "\n";
    cout << " ZERO       " << canvas[2] << "\n";
    cout << "            " << canvas[3] << "\n";
    cout << " LOW        " << canvas[4] << "\n";

    // Display bit boundaries
    cout << "            ";

    for (size_t i = 0; i < bits.size(); i++) {
        cout << '|';

        for (int j = 1; j < HALF_WIDTH * 2; j++)
            cout << '-';
    }

    cout << "|\n";
}

// 1. Unipolar NRZ
vector<int> encodeUnipolarNRZ(const string& bits) {

    vector<int> signal;

    for (char bit : bits) {

        int level = (bit == '1') ? HIGH : ZERO;

        signal.push_back(level);
        signal.push_back(level);
    }

    return signal;
}

// 2. Polar NRZ-L
vector<int> encodePolarNRZL(const string& bits) {

    vector<int> signal;

    for (char bit : bits) {

        int level = (bit == '1') ? HIGH : LOW;

        signal.push_back(level);
        signal.push_back(level);
    }

    return signal;
}

// 3. NRZ-I
vector<int> encodeNRZI(const string& bits) {

    vector<int> signal;

    int currentLevel = LOW;

    for (char bit : bits) {

        if (bit == '1') {
            currentLevel =
                (currentLevel == HIGH) ? LOW : HIGH;
        }

        signal.push_back(currentLevel);
        signal.push_back(currentLevel);
    }

    return signal;
}

// 4. Bipolar AMI
vector<int> encodeAMI(const string& bits) {

    vector<int> signal;

    int lastPulse = LOW;

    for (char bit : bits) {

        int level = ZERO;

        if (bit == '1') {

            lastPulse =
                (lastPulse == HIGH) ? LOW : HIGH;

            level = lastPulse;
        }

        signal.push_back(level);
        signal.push_back(level);
    }

    return signal;
}

// 5. Manchester
vector<int> encodeManchester(const string& bits) {

    vector<int> signal;

    for (char bit : bits) {

        if (bit == '0') {
            signal.push_back(LOW);
            signal.push_back(HIGH);
        }
        else {
            signal.push_back(HIGH);
            signal.push_back(LOW);
        }
    }

    return signal;
}

// 6. Differential Manchester
vector<int> encodeDifferentialManchester(
    const string& bits) {

    vector<int> signal;

    int currentLevel = HIGH;

    for (char bit : bits) {

        // 0 = transition at beginning
        if (bit == '0') {
            currentLevel =
                (currentLevel == HIGH) ? LOW : HIGH;
        }

        // First half
        signal.push_back(currentLevel);

        // Mandatory middle transition
        currentLevel =
            (currentLevel == HIGH) ? LOW : HIGH;

        // Second half
        signal.push_back(currentLevel);
    }

    return signal;
}

int main() {

    string bits;

    cout << "DIGITAL LINE ENCODING\n";

    cout << "Enter binary sequence: ";
    cin >> bits;

    if (bits.empty()) {
        cout << "Invalid input";
        return 1;
    }

    for (char bit : bits) {

        if (bit != '0' && bit != '1') {
            cout << "Enter only binary digits.";
            return 1;
        }
    }

    cout << "\nLegend:\n";
    cout << "- = HIGH\n";
    cout << "_ = LOW\n";
    cout << ". = ZERO\n";
    cout << "| = Transition\n";

    drawWaveform(
        "1. UNIPOLAR NRZ",
        encodeUnipolarNRZ(bits), bits);

    drawWaveform(
        "2. POLAR NRZ-L",
        encodePolarNRZL(bits), bits);

    drawWaveform(
        "3. NRZ-I",
        encodeNRZI(bits), bits);

    drawWaveform(
        "4. BIPOLAR AMI",
        encodeAMI(bits), bits);

    drawWaveform(
        "5. MANCHESTER",
        encodeManchester(bits), bits);

    drawWaveform(
        "6. DIFFERENTIAL MANCHESTER",
        encodeDifferentialManchester(bits), bits);

    return 0;
}