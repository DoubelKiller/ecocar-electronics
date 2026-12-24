// New desktop checks for the archived fragment. No device I/O or CAN messages.
// Names overlap the Arduino sketch only so that its visible code can run unchanged.
#include <array>
#include <iostream>

constexpr int LOW = 0;
enum Input { brakeInputPin, leftInputPin, rightInputPin, tailLightInputPin };
enum Channel { outputTailBrakeLight, outputBrakeOnlyLight };
std::array<int, 4> inputs;
std::array<int, 2> outputs;
unsigned long now, previousMillisHazard;
bool hazardBlinkState;

// Deliberately artificial tokens. The slide does not show the actual definitions.
constexpr int maxBrightness = 100;
constexpr int tailLightDimmed = 30;
constexpr unsigned long blinkInterval = 500;
unsigned long millis() { return now; }
int digitalRead(Input pin) { return inputs.at(pin); }
void analogWrite(Channel pin, int value) { outputs.at(pin) = value; }

#include "firmware/loop.inc"
  } // Close the two scopes cut off by the screenshot.
}

int main() {
  int checks = 0;
  // Bit 0 requests braking, bits 1 and 2 select the indicators, bit 3 requests running lights.
  // Rows below are ordered by running and brake requests, independent of the indicators.
  const std::array<std::array<int, 2>, 4> red = {{
    {{0, 0}}, {{100, 100}}, {{30, 0}}, {{100, 100}}
  }};
  for (int requests = 0; requests < 16; ++requests) {
    for (int k = 0; k < 4; ++k)
      inputs[k] = (requests & (1 << k)) ? LOW : 1;
    const int row = ((requests & 8) >> 2) | (requests & 1);
    for (int phase = 0; phase <= 1; ++phase) {
      for (unsigned long elapsed : {499ul, 500ul, 501ul}) {
        outputs.fill(-1);
        previousMillisHazard = 1000;
        now = 1000 + elapsed;
        hazardBlinkState = phase;
        loop();
        const bool toggle = ((requests & 6) == 6) && elapsed >= blinkInterval;
        if (outputs != red[row] || hazardBlinkState != (bool(phase) != toggle)
            || previousMillisHazard != (toggle ? now : 1000ul)) {
          std::cerr << "Mismatch with requests=" << requests
                    << " phase=" << phase << " elapsed=" << elapsed << '\n';
          return 1;
        }
        ++checks;
      }
    }
  }
  std::cout << checks << " cases passed for red outputs and the visible hazard timer.\n";
}
