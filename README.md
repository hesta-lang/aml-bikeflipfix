# BikeFlipFix — Air Control

An AML plugin for GTA San Andreas Android that restores and extends mid-air pitch control for motorcycles and BMX bicycles.

## Target

- GTA San Andreas Android 2.00 (32-bit / ARMv7)
- AML Core 1.3.0+
- Android NDK, C++17

## Controls

The plugin reads the game's vertical steering axis. The default input sign is inverted to match the requested layout:

- Brake / reverse input: pitch the bike forward.
- Accelerate input: pitch the bike backward, allowing backflips.
- Holding an input continuously applies proportional pitch rotation.
- Releasing the input smoothly reduces the mod-applied pitch angular velocity.
- Opposite input can be used to counter-rotate and correct the landing angle.

The exact mapping of the Android touch buttons to the game's vertical pad axis must be verified in-game. Use `PitchInputSign=1` if the direction is reversed on your installation.

## Physics behavior

- Works only while the player is riding a bike or BMX and no wheels are in contact with the ground.
- Uses three configurable airtime phases.
- Smooths pitch speed changes.
- Preserves the vehicle's other local angular-velocity components instead of overwriting the complete world-space turn-speed vector.
- Restores normal player status when the vehicle touches the ground.

This is continuous angular-velocity control, not a scripted animation. Backflips and frontflips depend on jump airtime, available angular speed, and the vehicle's existing physics.

## Configuration

The AML config file is generated as `BikeFlipFix.ini`:

```ini
[Preferences]
MaxRotationSpeed=0.002
Phase1Multiplier=1.0
Phase2Multiplier=0.3
Phase3Multiplier=0.5
RotationTransitionTime=0.18
PitchInputSign=-1.0
InputDeadzone=0.06
```

- `MaxRotationSpeed`: maximum pitch angular velocity before phase scaling.
- `Phase1Multiplier`, `Phase2Multiplier`, `Phase3Multiplier`: strength during early, middle, and late airtime.
- `RotationTransitionTime`: smoothing time in seconds.
- `PitchInputSign`: set to `-1` by default; use `1` to invert the direction.
- `InputDeadzone`: normalized input deadzone from 0 to 0.95.

## Build status

The source targets ARMv7. A successful CI build and in-game validation are still required before treating this revision as release-ready.

## Credits and license

Based on DeviceBlack's BikeFlipFix and retains the original MIT license and attribution. See [LICENSE](LICENSE).
