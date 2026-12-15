# MRS-4 Rev. B – Firmware V1.0

## Software flowchart

```mermaid
flowchart TD
    A[Power ON] --> B[Initialize hardware]
    B --> C[Startup LED test]
    C --> D[Main loop]

    D --> E{Game running?}

    E -->|No| F[Select operating mode]
    F --> G{START pressed?}
    G -->|No| D
    G -->|Yes| H{Selected mode}

    H -->|MODE 1| I[Reset score and buffers]
    I --> J[Enable Timer1]
    J --> D

    H -->|MODE 2| K[Binary counter 0-15]
    H -->|MODE 3| L[Accelerating LED sequence]

    K --> M[Return to MODE 1]
    L --> M
    M --> D

    E -->|Yes| N{New sequence element?}
    N -->|Yes| O[Generate and display random LED]
    N -->|No| P{Buffered player input?}
    O --> P

    P -->|Yes| Q{Correct input?}
    Q -->|Yes| R[Increase score]
    R --> S[Update TM1637 display]
    S --> T{Score 100?}

    Q -->|No| U[Stop game]
    T -->|Yes| U
    T -->|No| V{Final sequence timeout?}
    P -->|No| V

    V -->|Yes| U
    V -->|No| D

    U --> W[Disable timer interrupt]
    W --> X[Clear LEDs and report score]
    X --> D

    Y[Timer1 ISR] --> Z[Advance sequence index]
    Z --> AA[Accelerate every 10 elements]

    AB[PCINT2 ISR] --> AC[Button debounce 30 ms]
    AC --> AD[Record button event or player input]
```

## Implementation

- Timer1 CTC interrupt-based timing
- PCINT2 interrupt-driven button handling
- Modular display and LED control
- Maximum score: 100 points
- Automatic final sequence timeout
- Three operating modes
- Standalone operation

The diagram presents a simplified overview of
the firmware architecture and game logic.

Alvajarvi Engineering / R&D 2026
