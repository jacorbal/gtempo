GTempo
------

A simple, lightweight GTK 3 countdown timer application with a minimal,
keyboard-friendly UI.  GTempo lets you set hours, minutes and seconds,
start/pause/reset the countdown, and run an optional shell command when
the timer reaches zero.

![GTempo screenshot](tmp/sshot.png)

## Key features

  - Clean GTK-based interface with separate fields for hours, minutes
    and seconds.
  - `Start`, `Pause/Resume`, `Reset`, `Help` and `Quit` controls.
  - Keyboard accelerators (`Alt+S` start, `Alt+P` pause, `Alt+R` reset,
    `Alt+H` help, `Alt+Q` quit) and Enter shortcuts on primary actions
  - Optional command field to execute a shell command when time expires
  - Input validation with configurable strict or permissive policy.
  - Small, dependency-light single-purpose tool suitable for desktops.

## Getting started

  1. Build: compile with a C compiler and GTK development libraries
     installed.
  2. Run: launch the resulting executable to open the GTempo window.
  3. Use: enter a duration, press `Start`, optionally `Pause/Resume` or
     `Reset`; when the timer ends an optional command will be executed.

## Usage notes

  - Entries accept integer values; invalid input handling depends on the
    configured validation policy, by default, validating input.
  - The UI is intentionally non-resizable to preserve a compact layout
  - The app uses a per-second timeout to update the display and handle
    completion.

## License

  - ISC License
  - Copyright (c) 2025, J. A. Corbal
  - Read [`LICENSE`](LICENSE) for more details
