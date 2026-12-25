# DTU Roadrunners · EcoCar rear lights

[![Automated checks](https://github.com/DoubelKiller/ecocar-electronics/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/DoubelKiller/ecocar-electronics/actions/workflows/ci.yml) · [Engineering portfolio](https://github.com/DoubelKiller)

**Eduard Lych · Electrical Engineering Project · DTU 34720 · Group 1 · Spring 2025**

A running light stays on for much of a race. A brake light needs to stand out immediately. Our team used the same lower red strip for both jobs. It runs at **30% duty** during normal driving. Braking switches it to full power and brings on two more red strips.

![Red and amber LED rows fitted to the carbon-fibre tail of the EcoCar in the workshop](assets/ecocar.jpg)

*The panel on the EcoCar in the workshop. The bottom red row doubles as the running light. The two middle amber rows are split into left and right banks. The top two red rows come on under braking. The paper illustrates the lower row dimmed to distinguish its role.*

[Controller layout](assets/pcb-layout.png) · [Firmware excerpt](firmware/loop.inc) · [Run the desktop check](#replay-the-visible-code)

## My role and the verification scope

I worked on the rear-light prototype in a three-person team. We documented the circuit, firmware and bench work jointly. The [board layout](assets/pcb-layout.png) and [current measurement](#how-much-current-did-dimming-save) come from that work. The [desktop tests](verify.cpp) added for this portfolio check the red outputs and hazard timer in the surviving firmware excerpt. CAN communication remained unresolved.

## Why the panel and controller are separate

The available surface was a triangle just **270 mm wide and 125 mm high**, with at most **50 mm** of room behind the car. A single enclosure containing all the electronics and LEDs would have made it hard to reach the board through the carbon-fibre body. We put the light panel against the body and ran a detachable harness to a separate controller box inside.

![Team poster showing the light panel, diffuser, printed frame, populated PCB and controller cover](assets/components.jpg)

*The physical parts from our project poster. The red callout shows the LED carrier, diffuser and outer frame. The yellow callout shows the assembled controller and its cover.*

| <img src="assets/assembly.png" width="430" alt="Exploded view of the outer frame, diffuser and ribbed carrier"> | <img src="assets/enclosure.png" width="350" alt="CAD model of the controller cover with connector and programming openings"> |
| --- | --- |
| **Light panel.** Black PLA walls separate the red and amber rows. The diffuser spreads the light within each opening. | **Controller.** The cover leaves the connectors and programming port accessible. The harness can be unplugged when servicing the panel. |

The strips slide into [tapered channels](assets/section.png) that grip them by friction. This lets a technician pull a failed strip out sideways and insert a replacement without scraping adhesive off the carrier.

## Four switches for five rows

The early project plan called for a separate DC converter and addressable LEDs. The final design used single-colour 12 V strips. Every LED within a given channel follows the same command, so the controller can switch the whole channel together. The strip supply comes directly from the 12 V rail.

| <img src="assets/pcb-layout.png" width="410" alt="Routed PCB with four output stages at the top and the CAN interface at the lower left"> | <img src="assets/pcb-model.png" width="385" alt="Board model showing the connectors, four switches and the Nano Every footprint"> |
| --- | --- |
| **Copper layout.** Four outputs along the top edge connect to the lamp harness. The CAN circuit sits at the lower left. | **Board model.** The 60 × 70 mm PCB provides space for the Nano Every in the middle and mounting holes at the corners. |

Each [output stage](assets/driver.png) uses an IRLZ44N MOSFET to switch the strip’s connection to ground. A 220 Ω resistor sits in the gate path and a 10 kΩ resistor pulls the control signal low when undriven. The microcontroller sets the timing while the MOSFET carries the lamp current.

| Channel | Running only | Braking | Indicator behaviour |
| --- | --- | --- | --- |
| Lower red row | 30% duty | 100% | Independent of turn requests |
| Two upper red rows together | Off | 100% | Independent of turn requests |
| Left amber bank | Off | Off unless requested | Flashes on a left request |
| Right amber bank | Off | Off unless requested | Flashes on a right request |

When both indicator requests are active, both amber banks flash together at about 1 Hz. The program checks elapsed time with `millis()`, so it can process a brake request while a flash is in progress.

## From breadboard to board test

| <img src="assets/breadboard.jpg" width="330" alt="Arduino Uno, jumper leads and individual LEDs on the bench"> | <img src="assets/strip-test.jpg" width="485" alt="Illuminated LED reel connected to the prototype MOSFET stage"> |
| --- | --- |
| **First test.** Individual LEDs on an Arduino Uno made each command visible. A jumper to ground simulated an active vehicle signal. | **Load test.** The next bench setup controlled an actual strip through a MOSFET. The board in the photo drives the transistor gate, while the strip draws its current from a separate supply path. |

We then repeated the lighting checks on the Nano Every PCB with the actual strips. We used four active-low inputs for running lights, braking, left and right. This let us verify the lamp behaviour while work on the vehicle network continued.

### How much current did dimming save?

The paper records **162 mA measured at full duty for two red strips**. For the same load, assuming negligible off-state current and unchanged on-state current, the average scales with the fraction of time the switch is on.

| Quantity | Calculation | Result |
| --- | --- | --- |
| Estimated average current at 30% duty | 162 mA × 0.30 | **48.6 mA** |
| Estimated current reduction | 162 mA − 48.6 mA | **113.4 mA** |
| Estimated energy saved over one hour at 12 V | 12 V × 0.1134 A × 1 h | **1.36 Wh** |

The installed running mode lights only the bottom row. The two-strip calculation illustrates the effect of dimming a fixed load. A power budget for the complete unit would also need the actual strip lengths, controller draw and time spent braking or indicating.

### Replay the visible code

The [original screenshot](assets/firmware.png) from the course presentation preserves lines 44–77 of the Arduino sketch. The brake branch writes full duty to both red outputs even when the running light is off. The [transcription](firmware/loop.inc) ends inside the hazard branch, exactly where the slide ends. The new [desktop test](verify.cpp) closes the two open scopes and supplies simulated pins and time. It uses symbolic brightness values and a 500 ms interval for testing. The original constants and the rest of the sketch are absent from the slide.

With Make and a C++17 compiler, run `make check` at the repository root to reproduce the [automated checks](.github/workflows/ci.yml). The equivalent manual commands are below.

```sh
c++ -std=c++17 -Wall -Wextra -pedantic verify.cpp -o /tmp/ecocar-check
/tmp/ecocar-check
```

All **96 cases passed** for the red outputs and the visible hazard timer. The test combines 16 input patterns, two initial flash states and three times immediately before, at and after the chosen threshold. It cannot verify the missing amber output writes or the vehicle network.

## What remained open

The board includes an MCP251863 CAN controller and transceiver. We did not establish communication between two prototype boards or with the car’s Teensy 3.6 controllers. A useful next test would confirm a frame exchange between two bench nodes before bringing in the vehicle’s message definitions. Vehicle integration and environmental qualification remain open.

## Team and sources

Eduard Lych, Kåre G. and Magnus L. developed the prototype together. The project paper describes the work at team level. The desktop checks and one-hour energy estimate were added for this portfolio.

The workshop view and mechanical drawings come from the team’s *Økobil Baglyssystem*, figures 2, 3 and 5–7. Sections IV and V describe implementation, current and integration. The bench photos, code and board images come from slides 4–6 of the progress presentation. The assembled hardware montage comes from the final project poster.
