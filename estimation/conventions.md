
This file fixes conventions, used throughout the library.

### Notations

Mappings from frame $F_1$ to frame $F_2$ will have a subscript $(\cdot)_{21}$.

### Frames

##### World Frame

$F_W$ is fixed, and gravity is constant in this frame.

##### Body Frame

$F_B$ describes the IMU. Gyroscope and accelerometer measurements are expressed
in this frame.

### Rotation

##### States

Quaternions and rotation matrices.

Mapping will be stored as $(\cdot)_{WB}$, i.e. body $\mapsto$ world. It corresponds to
active rotation.

##### Vector Rotation

Vector rotation will be calculated as:

$$v_W = q_{WB} \otimes v_B \otimes q_{WB}^{-1}$$

### Angular Velocity

Gyroscope measures $w_B^{WB}$, expressed in body frame, rad/s.

### Dynamics

Rotation matrix ODE:

$$\dot{C}_{21} = -w_2^{21^\times}C_{21}$$

Here, $w_{21}$ is angular velocity of frame $1$ with respect to frame $2$.
Notation $w_2^{21}$ implies that it is coordinates of $w_{21}$ in frame $2$.
$(\cdot)^\times$ notation means cross-product matrix.

Quaternion ODE:

$$\dot{q}_{21} = \frac{1}{2}q_{21}\otimes [0, w_1]$$

where $[0, w_1]$ is quaternion with zero scalar part.

##### Discrete Update

Quaternion dynamics will be used for update:

$$q_{WB}^{k+1} = q_{WB}^k\otimes q(w_B \Delta t)$$

### Notes

- Quaternions are normalized after each update.
- No translation is computed, therefore, instead of poses
only orientation is used.


