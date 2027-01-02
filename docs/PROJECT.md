# SCT5_0 project document

What the product is, what has been decided and why, and what is still to do.
For folder layout and build commands, see the [README](../README.md).

Last updated: 2027-01-02

## 1. The product

- A slot car lap timer for 1 to 6 lanes.
- Runs full-screen on a Raspberry Pi 3B or later, with no desktop behind it.
- To be sold as a **ready-made device**.
- **No touchscreen support.** A USB keyboard and mouse are mandatory.
- Minimum screen size: 800x600. (800 wide was specified; 600 high is a working assumption.)

## 2. Current state

| Area | State |
|---|---|
| Landing screen | Working: Settings, Timing and Exit buttons |
| Lap timing logic | Working, tested on its own |
| Timing screen, 1 to 6 scaling lanes | Working |
| 80 px strip for options on the timing screen | Working. Holds only the Close button |
| Lane colour bar and coloured digits | Working. Lighter digit shades may be revisited |
| Best lap time, and blocks sized to their digits | Working. Layout will be developed further |
| Sideways captions in the blocks | Written; not yet confirmed on screen |
| Settings dialog | Opens, but OK and Cancel do nothing and there are no settings |
| Triggers | Keyboard only, for testing and demos |

## 3. How it behaves

### Lap timing

- The first trigger starts a lane's first lap. Each later one completes a lap and starts the next.
- Closing the timing screen clears all laps and times, including the best lap.
- Last and best lap times have 5 digits:

| Shown | Meaning |
|---|---|
| `-----` | No lap completed yet |
| `0.001` to `60.000` | Lap time in seconds |
| `99.999` | Longer than 60 seconds |

### Triggers

- Keys 1 to 6 trigger lanes 1 to 6. Keys for lanes that aren't showing do nothing.
- Holding a key down counts once.
- The keyboard is for demos only, so its accuracy doesn't matter.

### Timing screen

- The number of lanes is `laneCount` in `mainLanding.cpp` (currently 2), until it moves to Settings.
- Lanes share the height equally, with lane 1 at the top. Everything scales to fit.
- Each lane shows three blocks: laps, last lap time and best lap time (70% of the height of the others).
  Blocks are only as wide as their digits. The space to the right is left blank for now.
- Captions (LAPS, LAST, BEST) run up the inside of each block's left border, starting at the bottom.
  They use width rather than height, which suits many lanes best. `Forms::verticalLabel` draws them.
- The bottom strip (`bottomBar`) is 80 px high on every screen size.
- Each lane has a colour bar on the left and digits in the same colour, lightened where needed to be readable.
- Default colours, from lane 1 (the lists are in `Core/laneColours.cpp`):

| Lanes | Colours |
|---|---|
| 2 | White, red |
| 4 | Red, white, blue, yellow |
| 6 | Red, white, green, orange, blue, yellow |

  1, 3 and 5 lanes use the start of the next list up. Other common choices: yellow, blue for 2 lanes;
  yellow, blue, white, red for 4.

## 4. Decisions

| Decision | Why |
|---|---|
| Stay on Qt6, not our own framework | Licensing was the only reason to change, and the conditions look manageable |
| Timing logic in `Core/`, without Qt | Can be tested alone, and doesn't depend on the trigger or the screens |
| Lap times never use the date clock | The date can jump when it is corrected |
| Panels will choose what to show from the space they have, not the number of lanes | Six lanes on a large monitor can then show more than six on a small one |
| Spare space goes to bigger digits first, then history | The screen is likely to be read from across the track |
| Lanes are identified mostly by colour | Matches how slot car tracks mark their lanes |
| Namespaces match the folders under `src/` | Easy to find the code from its name, and the other way round |
| Each header starts with a short flowerbox, kept up to date | Quick description of each class |

## 5. Planned

Roughly in order. Nothing here is started.

1. **Lap history and other statistics.** Show as many recent laps as fit.
   Panel levels: compact (one row), medium (some laps), full (as much history as fits).
2. **Panels that slide as positions change.**
   - A container positions the panels itself and animates them.
   - Panels need a solid background.
   - Rank by laps completed, then by who got there first. Reorder only when a car crosses the line.
   - Try it early on the Pi 3B: a two-lane swap redraws most of the screen.
3. **Settings:** working OK and Cancel, and the number of lanes.
4. **Race control:** start, stop and reset. Keep shortcuts off keys 1 to 6 while those are test triggers.
5. **GPIO triggers** (section 6).
6. **Info header** on the timing screen. Aim for 40 px or less, as it takes height from the lanes.
7. **Saved results**, with dates (see the clock option in section 6).
8. **Start-up service** (section 7).

## 6. Hardware

### Lane sensors

- Type not decided: light beam, reed switch or track contact.
- Use the timestamp Linux records when the signal arrives, not the time the app handles it.
- Store microseconds and round only for display.
- Add a minimum lap time, so one car passing can't count twice.
- The sensor must trigger at the same point on the car: at 5 m/s, 1 ms is 5 mm.

### Timing accuracy

- The app currently records whole milliseconds, so a lap can be out by up to 1 ms from rounding.
- The Pi's crystal is typically within some tens of parts per million (at 50 ppm, 0.5 ms in 10 s).
  All lanes share it, so comparisons between them are barely affected.
- Keyboard lap times come out mostly even. Likely cause: the USB keyboard is only read every few
  milliseconds (often 8), not the timer. With GPIO, odd and even should be about equal: check this.

### Optional clock module (DS3231)

- Doesn't improve lap times. It keeps the date right without a network, for dated results.
- If it stays optional, the app must cope without it: ask for the date, or mark results as undated.
- Uses I2C on GPIO 2 and 3, so keep those pins free.
- Some cheap modules charge the battery, which is unsafe with an ordinary CR2032.
- Lithium cells may bring extra shipping and labelling rules.

### Drawing load on the Pi 3B

- Not a concern so far: about 25% of one core at most, while hammering the lane keys (2027-01-02).
  The screen is only redrawn when something changes.
- No optimising until something needs it.
- Measure again when adding anything that moves constantly: sliding panels or a running lap clock.
- With GPIO timestamps, a slow redraw can delay when a lap appears, but not its time.

## 7. Development and the Pi

- Built on Ubuntu. The normal VS Code build (F7 or Ctrl+Shift+B) is **for the Pi**, into `build/`.
  "CMake: build local" is for Ubuntu, into `build-local/`.
- **Deploy to Pi** also stops the Pi's login prompt, because keys typed while debugging over SSH were
  reaching it. It returns on reboot, or with `sudo systemctl start getty@tty1`.
- **Finished device:** start the app as a system service that takes over the console, so there is no
  login prompt behind it. Also deal with Ctrl+Alt+Del and Alt+F2, and never log the console in automatically.
- **Designer:** keep the name `lanesLayout` in `timingScreen.ui`, as the code adds the lanes to it.
  In `runningLaneStats.ui`, change text and style only: the code sets positions and sizes.

## 8. Licensing

Our reading, not legal advice. **Have a lawyer confirm it before selling.**

### While developing

- Link Qt dynamically (as now).
- Check a Qt module's licence before adding it. GPL-only ones to avoid include Virtual Keyboard, Graphs and Quick 3D.
- Don't lock the device in a way that stops owners replacing Qt: no secure boot, encryption or signature checks.

### Before selling

- [ ] Prominent notice that the app uses Qt under LGPLv3
- [ ] LGPLv3 and GPLv3 texts, and the Noto Sans licence (`OFL.txt`)
- [ ] Guide for owners: how to log in, replace Qt and restart the app
- [ ] A unique password for each device, or one set by the owner

For each version shipped:

- [ ] Exact card image saved
- [ ] List of every package and version
- [ ] Matching source archived, including Qt and the kernel
- [ ] Licence notices left on the device (`/usr/share/doc/*/copyright`)
- [ ] Source supplied with the device, or a written offer valid for at least 3 years
      (and for as long as support or spare parts are offered)

Also check: Wi-Fi and Bluetooth firmware licences, Raspberry Pi trademark rules, and electrical and radio compliance.

## 9. Open questions

- Which lane sensor?
- Is the clock module standard or optional?
- Can customers change the lane colours? Clubs vary, so this probably belongs in Settings.
- "Mostly" by colour: what else identifies a lane (number, driver name)?
- Set lane colours through Qt's palette instead of style sheets? Proposed; colours now seen and accepted, so ready to decide.
- Is 800x600 the right minimum?
- What goes in the bottom strip and the header?
- Build and test on Windows through WSL, or keep building only on Ubuntu?
