# `stateforge`

Library for embodied systems development.

## Documentation (v1)

The first iteration includes Inertial Orientation Visualizer.

**Goal**: When user rotates the board in a hand, the on-screen 3D object matches the board's
orientation in real time.

### `core`

This module implements:
- Geometry engine: quaternions, rotation matrices, transformations.


### `estimation`

This module implements:
- Propagation (rotation update).
- Integration of angular velocity for propagation.

### `telemetry`

This module implements:
- Protocol and codec (shared by PC and firmware).

### `simulation`

This module implements:
- Simulation of IMU data.

### `firmware/arduino`

This module implements:
- IMU driver.
- Telemetry streaming.
- Main loop.

### `apps`

###### `apps/pc_viewer`

This module implements:
- Visualization.
- Serial reader.

###### `apps/sim_runner`

This module implements:
- IMU simulation and streaming telemetry to viewer.

##### `tests`

This module implements tests for:
- Geometry invariants.
- Transformations consistency.

## Development

The project is managed via `cmake`.

### Workflow

The standard `cmake` pattern:

```bash
mkdir build
cd build
cmake ..         # configuration & generation of build files
cmake --build .  # compilation & linking of targets
```

## Tests

Tests are managed with `Catch2` framework. The design is executable-per-module.

Building scheme:




