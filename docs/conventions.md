

## Matrix Conventions

### Storage

- All $3 \times 3$ matrices (`Mat3`) are stored in row-major order.
- Element access: `m(row, col) -> data_[row * 3 + col]`.
- Rotation matrices represent active rotations.
