# team16 · Cable Car Station

This folder belongs to your team alone. Do not change anything outside
`teams/team16/`; CI rejects a pull request that does.

## Members

| Name | Student ID | GitHub login |
|---|---|---|
|Fateme Tirandaz |40231058|fatemetz |
|Fatemeh Sadat Moujani |40131049 |Fatemeh-Mj |

## Place

- Plot: TR-3
- Place from `city/places.json`: 
 {
      "id": "cable-car",
      "district": "transport",
      "plot": "TR-3",
      "lots": 1,
      "title": "تله‌کابین",
      "title_en": "Cable Car Station"
    }
- The idea in one paragraph:
The plot represents a cable car station built on a flat recreational area. The design includes two main stations connected by an aerial cable car system, with supporting towers, cabins, access elevators, and station facilities. The lower station serves as the main entrance and boarding area, while the upper station represents the destination. Supporting structures and surrounding paths connect the different facilities and help establish a coherent environment.

![alt text](<Screenshot 2026-12-03 at 7.35.40 PM.png>) ![alt text](<Screenshot 2026-12-03 at 8.05.00 PM.png>) ![alt text](<Screenshot 2026-12-03 at 8.06.35 PM.png>)


## Phases

| Phase | What we built | Status |
|---|---|---|
| 1 |Static components | |In progress
| 2 | | |Not started
| 3 | | |Not started

## Keys

| Key | What it does |
|---|---|
| | |

## Sources and licences

List every image or file you did not make yourselves, with its address and licence.

## Minimum Requirements Verification

The following table summarizes the Phase 1 minimum requirements, the corresponding implementation areas, and their verification status based on the available source code.

| No. | Requirement                                                                                                                                                                                                                     | Implementation / Code Location                                                                                                                                                                                                                                                                                                               |
| --- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 1   | **Plot Design and Completeness:** At least three relevant main structures, each with at least eight components. At least one structure must be multi-storey or taller than 8 meters.                                            | Station structures: `src/stations/Station.cpp` — `Station::draw()`, `drawPlatform()`, `drawColumns()`, `drawWalls()`, `drawRoof()`, `drawSupportStructure()`, and `drawElevators()`.                                                                                  |
| 2   | **Landmark Object:** At least one object with five or more components and a height of at least 4 meters, visible from the street.                                                                                               | Cable car station: `src/stations/Station.cpp` — `Station::draw()` , implemented through drawPlatform(), drawColumns(), drawWalls(), drawRoof(), drawSupportStructure(), and drawElevators().                                                                                                                                                                                                                                       |
| 3   | **Basic Transformations:** Use translation, rotation, and scaling in multiple parts. Apply non-uniform scaling to at least three components and include at least one rotation around an axis other than Y.                      | `teams/team16/src/cable_car/Tower.cpp` — `Tower::drawBeam()`: Uses `glTranslatef` to position beams at their midpoints, `glRotatef` around the Y and Z axes to align them with their directions and slopes, and `glScalef(length, width, depth)` to apply non-uniform scaling. This function is reused for the tower legs, diagonal bracing, cross-members, and top structure.                                                                                                                                                                  |
| 4   | **Rotation Around a Point:** At least two components must rotate around points other than their own centers, using the transformation sequence T(p) · R · T(-p).                                                                |                                                                                                                                                                                                                                                                     |
| 5   | **Reusable Custom Geometry:** At least three custom geometries, each instantiated at least five times, with placement controlled by data or rules and different transformations.                                                | - `teams/team16/src/stations/Station.cpp` — `drawBox()`: Used to create repeated box-shaped components throughout the station structure.
- `teams/team16/src/cable_car/Tower.cpp` — `drawUnitCube()`: Used as the base geometry for constructing tower beams.
- `teams/team16/src/cable_car/Tower.cpp` — `drawBeam()`: Reused in `drawLegs()`, `drawBracing()`, `drawCrossMembers()`, and `drawTopStructure()` to construct the tower's structural components.                                                                                                                         |
| 6   | **Hand-Built Shapes:** At least two custom shapes must be used in the plot, built vertex by vertex and closed. At least one must have ten or more faces.                                                                        |                                                                                                                                       |
| 7   | **Hierarchical Structure:** At least one structure must have three nested coordinate levels and at least twelve components at the deepest level. Moving a parent must move its descendants.                                     | 

- `teams/team16/src/stations/Station.cpp` — `Station::drawElevators()`: Implements the hierarchical structure of the elevator system using nested coordinate transformations. The station acts as the parent, each elevator assembly is a child, and its subgroups—including the elevator shaft, cabin, bridge, and doors—are organized under it.

- `teams/team16/src/stations/Station.cpp` — `Station::draw()`: Draws the station components and invokes the elevator assemblies as part of the station structure.

- `teams/team16/src/stations/Station.cpp` — `Station::draw()`: Creates and draws the cable car terminal as a child of the station, so the terminal inherits the station's position.

- `teams/team16/src/cable_car/Terminal.cpp` — `Terminal::draw(float stationX, float stationZ)`: Applies the station's parent transformation followed by the terminal's local transformation, and draws the terminal components. |
|                                                                                                         |


## Geometric Transformation Sequence in the Cable Car Tower

To demonstrate the use of geometric transformations in the project, the `Tower::drawBeam()` function from `teams/team16/src/cable_car/Tower.cpp` is selected. This function transforms a unit cube into a rectangular metal beam using translation, rotation, and scaling, and positions it between two specified points in the tower structure.

### 1. Selecting an Example from the Code

In the `Tower::drawLegs()` function, one of the inclined tower legs is drawn using the following function call:

```cpp
drawBeam(
    1.35f, 0.15f, 1.0f,
    0.75f, 13.2f, 0.65f,
    0.35f, 0.35f
);
```

The first three coordinates represent the starting point of the beam, while the next three coordinates represent its endpoint. The last two parameters specify the beam's width and depth, respectively.

### 2. Calculating the Geometric Parameters

First, the coordinate differences between the two endpoints are calculated:

\[
\begin{aligned}
dx &= x_2-x_1=0.75-1.35=-0.6\\
dy &= y_2-y_1=13.2-0.15=13.05\\
dz &= z_2-z_1=0.65-1.0=-0.35
\end{aligned}
\]

The beam length is calculated using the Euclidean distance formula in three-dimensional space:

\[
L=\sqrt{dx^2+dy^2+dz^2}
\]

\[
L=\sqrt{(-0.6)^2+(13.05)^2+(-0.35)^2}
\]

\[
\boxed{L\approx13.0685}
\]

Next, the horizontal length of the beam is calculated:

\[
H=\sqrt{dx^2+dz^2}
\]

\[
H=\sqrt{(-0.6)^2+(-0.35)^2}
\]

\[
H\approx0.6946
\]

The rotation angle around the Y-axis is calculated as follows:

\[
\theta=\operatorname{atan2}(-dz,dx)
\]

\[
\boxed{\theta\approx149.7436^\circ}
\]

The rotation angle around the Z-axis is calculated using:

\[
\phi=\operatorname{atan2}(dy,H)
\]

\[
\boxed{\phi\approx86.9531^\circ}
\]

Finally, the beam's center is calculated as the midpoint between its two endpoints:

\[
C_x=\frac{x_1+x_2}{2}+x_t=1.05+x_t
\]

\[
C_y=\frac{y_1+y_2}{2}=6.675
\]

\[
C_z=\frac{z_1+z_2}{2}+z_t=0.825+z_t
\]

Here, \(x_t\) and \(z_t\) represent the tower's position coordinates, obtained from the class member variables `x_` and `z_`.

### 3. Representing the Transformation Sequence as Matrix Multiplication

In the `Tower::drawBeam()` function, the transformations are applied using the following OpenGL calls:

```cpp
glTranslatef(centerX, centerY, centerZ);

glRotatef(yaw, 0.0f, 1.0f, 0.0f);
glRotatef(pitch, 0.0f, 0.0f, 1.0f);

glScalef(length, width, depth);
```

Therefore, the final transformation matrix is:

\[
\boxed{M=T\,R_y(\theta)\,R_z(\phi)\,S}
\]

The individual matrices are defined as follows.

**A. Scaling Matrix**

\[
S=
\begin{bmatrix}
L&0&0&0\\
0&w&0&0\\
0&0&d&0\\
0&0&0&1
\end{bmatrix}
\]

Substituting the selected beam's dimensions:

\[
S=
\begin{bmatrix}
13.0685&0&0&0\\
0&0.35&0&0\\
0&0&0.35&0\\
0&0&0&1
\end{bmatrix}
\]

This matrix transforms the unit cube into a rectangular beam with a length of \(13.0685\), a width of \(0.35\), and a depth of \(0.35\).

**B. Rotation Matrix Around the Z-axis**

\[
R_z(\phi)=
\begin{bmatrix}
\cos\phi&-\sin\phi&0&0\\
\sin\phi&\cos\phi&0&0\\
0&0&1&0\\
0&0&0&1
\end{bmatrix}
\]

For this example:

\[
\phi\approx86.9531^\circ
\]

This rotation inclines the beam in the XY plane by the calculated angle.

**C. Rotation Matrix Around the Y-axis**

\[
R_y(\theta)=
\begin{bmatrix}
\cos\theta&0&\sin\theta&0\\
0&1&0&0\\
-\sin\theta&0&\cos\theta&0\\
0&0&0&1
\end{bmatrix}
\]

For this example:

\[
\theta\approx149.7436^\circ
\]

This rotation adjusts the beam's horizontal orientation according to the differences between the X and Z coordinates of its endpoints.

**D. Translation Matrix**

\[
T=
\begin{bmatrix}
1&0&0&C_x\\
0&1&0&C_y\\
0&0&1&C_z\\
0&0&0&1
\end{bmatrix}
\]

Substituting the calculated center coordinates:

\[
T=
\begin{bmatrix}
1&0&0&x_t+1.05\\
0&1&0&6.675\\
0&0&1&z_t+0.825\\
0&0&0&1
\end{bmatrix}
\]

This matrix moves the beam to its calculated center within the tower structure after its dimensions and orientation have been adjusted.

### 4. Explanation of the Transformation Order

The final transformation matrix is:

\[
M=T\,R_y(\theta)\,R_z(\phi)\,S
\]

In classic OpenGL, each new transformation matrix is post-multiplied onto the current matrix. Consequently, when transformations are applied to a vertex, their effective order is from right to left:

1. First, the scaling matrix \(S\) changes the dimensions of the unit cube to match the beam's dimensions.
2. Next, the rotation matrix \(R_z(\phi)\) rotates the beam around the Z-axis.
3. Then, the rotation matrix \(R_y(\theta)\) adjusts the beam's horizontal orientation.
4. Finally, the translation matrix \(T\) moves the beam to its calculated center.

Therefore, the order in which the OpenGL transformation functions are written in the code is not the same as the order in which they affect a vertex.

### 5. Conclusion

In this example, a unit cube is transformed into an inclined tower leg using a composite transformation sequence, without requiring the geometric vertices to be redefined. Translation, rotation around the Y- and Z-axes, and non-uniform scaling make it possible to position and orient the beam as required.

The same `drawBeam()` function is also used to create the tower's main legs, diagonal bracing, horizontal cross members, and upper structural components. Thus, a single reusable geometric primitive is used to construct different parts of the tower through different transformations.


## Manual Calculation of a Vertex Coordinate

This section demonstrates how an individual vertex of the unit cube used in `Tower::drawBeam()` is transformed into its final position in the 3D scene. One of the inclined legs of the first tower is selected as the example.

### 1. Selecting the Vertex and Beam

The selected beam is defined in `Tower::drawLegs()` using the following function call:

```cpp
drawBeam(
    1.35f, 0.15f, 1.0f,
    0.75f, 13.2f, 0.65f,
    0.35f, 0.35f
);
```

The `drawUnitCube()` function defines the cube in its local coordinate system, where each coordinate ranges from \(-0.5\) to \(0.5\).

The selected vertex is:

\[
v=
\begin{bmatrix}
0.5\\
0.5\\
0.5\\
1
\end{bmatrix}
\]

The transformation parameters calculated from the selected beam are:

\[
L\approx13.0685
\]

\[
\theta\approx149.7436^\circ
\]

\[
\phi\approx86.9531^\circ
\]

The beam width and depth are both \(0.35\).

### 2. Applying the Scaling Transformation

The scaling matrix is:

\[
S=
\begin{bmatrix}
13.0685&0&0&0\\
0&0.35&0&0\\
0&0&0.35&0\\
0&0&0&1
\end{bmatrix}
\]

Applying the scaling transformation:

\[
v_1=S\,v
\]

\[
v_1=
\begin{bmatrix}
13.0685&0&0&0\\
0&0.35&0&0\\
0&0&0.35&0\\
0&0&0&1
\end{bmatrix}
\begin{bmatrix}
0.5\\
0.5\\
0.5\\
1
\end{bmatrix}
\]

Therefore:

\[
\boxed{
v_1=
\begin{bmatrix}
6.53425\\
0.175\\
0.175\\
1
\end{bmatrix}
}
\]

### 3. Applying the Rotation Around the Z-axis

The rotation matrix around the Z-axis is:

\[
R_z(\phi)=
\begin{bmatrix}
\cos\phi&-\sin\phi&0&0\\
\sin\phi&\cos\phi&0&0\\
0&0&1&0\\
0&0&0&1
\end{bmatrix}
\]

For \(\phi\approx86.9531^\circ\):

\[
R_z(\phi)\approx
\begin{bmatrix}
0.05315&-0.99859&0&0\\
0.99859&0.05315&0&0\\
0&0&1&0\\
0&0&0&1
\end{bmatrix}
\]

The transformed vertex is:

\[
v_2=R_z(\phi)\,v_1
\]

\[
\boxed{
v_2\approx
\begin{bmatrix}
0.1726\\
6.5343\\
0.175\\
1
\end{bmatrix}
}
\]

### 4. Applying the Rotation Around the Y-axis

The rotation matrix around the Y-axis is:

\[
R_y(\theta)=
\begin{bmatrix}
\cos\theta&0&\sin\theta&0\\
0&1&0&0\\
-\sin\theta&0&\cos\theta&0\\
0&0&0&1
\end{bmatrix}
\]

For \(\theta\approx149.7436^\circ\):

\[
R_y(\theta)\approx
\begin{bmatrix}
-0.86378&0&0.50387&0\\
0&1&0&0\\
-0.50387&0&-0.86378&0\\
0&0&0&1
\end{bmatrix}
\]

Applying this rotation:

\[
v_3=R_y(\theta)\,v_2
\]

\[
\boxed{
v_3\approx
\begin{bmatrix}
-0.0609\\
6.5343\\
-0.2381\\
1
\end{bmatrix}
}
\]

### 5. Applying the Translation Transformation

The towers are instantiated in `MyZone.cpp` as follows:

```cpp
Tower tower1(0.0f, 4.0f);
Tower tower2(0.0f, -16.0f);
```

For this calculation, the first tower is selected. Therefore:

\[
x_t=0,\qquad z_t=4
\]

The center of the selected beam is:

\[
C_x=\frac{1.35+0.75}{2}+0=1.05
\]

\[
C_y=\frac{0.15+13.2}{2}=6.675
\]

\[
C_z=\frac{1.0+0.65}{2}+4=4.825
\]

The translation matrix is:

\[
T=
\begin{bmatrix}
1&0&0&1.05\\
0&1&0&6.675\\
0&0&1&4.825\\
0&0&0&1
\end{bmatrix}
\]

The final vertex coordinate is:

\[
v_{\text{final}}=T\,v_3
\]

\[
v_{\text{final}}\approx
\begin{bmatrix}
1&0&0&1.05\\
0&1&0&6.675\\
0&0&1&4.825\\
0&0&0&1
\end{bmatrix}
\begin{bmatrix}
-0.0609\\
6.5343\\
-0.2381\\
1
\end{bmatrix}
\]

Thus:

\[
\boxed{
v_{\text{final}}\approx
\begin{bmatrix}
0.9891\\
13.2093\\
4.5869\\
1
\end{bmatrix}
}
\]

### 6. Final Result

The selected vertex initially has local coordinates \((0.5,0.5,0.5)\). After applying scaling, rotation around the Z-axis, rotation around the Y-axis, and translation, its final position in the world coordinate system is approximately:

\[
\boxed{(0.9891,\ 13.2093,\ 4.5869)}
\]

This calculation illustrates how a vertex of the original unit cube is transformed into its final position as part of the first tower's inclined leg.


## Hierarchical Structure

The cable car station is organized using a hierarchical structure with three coordinate-system levels. The station acts as the parent object, while the terminal and elevator assemblies are its child objects.

```text
Station
│
├── Station Structure
│   ├── Platform
│   ├── Columns
│   ├── Walls
│   ├── Roof
│   └── Support Structure
│
├── Terminal
│   ├── Support Frame
│   ├── Straight Tracks
│   ├── Turn Track
│   └── Bullwheel
│
└── Elevator Assemblies
    ├── Elevator 1
    │   ├── Bridge
    │   ├── Shaft
    │   ├── Cabin
    │   └── Doors
    │
    └── Elevator 2
        ├── Bridge
        ├── Shaft
        ├── Cabin
        └── Doors
```

The station defines the parent coordinate system. The terminal and elevator assemblies are positioned relative to the station, while their components are defined in their respective local coordinate systems. Therefore, transformations applied to the station affect all its child objects, whereas transformations applied to an individual child affect only that assembly and its components.


### Fateme Tirandaz — Individual Contribution

Responsible for the design and implementation of the cable car system, including:

- Modeling the lower and upper stations, including their structural components and elevator assemblies.
- Implementing the cable car terminals and their supporting structures.
- Designing and implementing the cable car towers, including inclined legs, diagonal bracing, and horizontal cross members.
- Implementing the cable system and cable car cabins.
- Applying geometric transformations, including translation, rotation, and scaling, to position and construct the components.
- Organizing station components using hierarchical transformations and reusable geometry.

### Fatemeh Sadat Moujani — Individual Contribution

### Transformation-Order Experiment

To demonstrate the effect of transformation order, an experiment was performed on a beam in the cable car tower.

In the original implementation, the beam is positioned first and then rotated and scaled:

```cpp
glTranslatef(centerX, centerY, centerZ);
glRotatef(yaw, 0.0f, 1.0f, 0.0f);
glRotatef(pitch, 0.0f, 0.0f, 1.0f);
glScalef(length, width, depth);
```

For the experiment, the translation and the first rotation were swapped:

```cpp
glRotatef(yaw, 0.0f, 1.0f, 0.0f);
glTranslatef(centerX, centerY, centerZ);
glRotatef(pitch, 0.0f, 0.0f, 1.0f);
glScalef(length, width, depth);
```

**Observation:** In the original order, the beam is translated to its intended position and then rotated around its local placement. After swapping the operations, the translation is also affected by the rotation. As a result, the beam moves to a different position in the scene.

This experiment demonstrates that geometric transformations are not commutative: changing their order can change the final position and orientation of an object.

**Figures:**
- Figure X. Beam rendered using the original transformation order.
![alt text](<Screenshot 2026-12-03 at 10.33.34 PM.png>)

- Figure Y. Beam rendered after swapping translation and rotation.
![alt text](<Screenshot 2026-12-03 at 10.33.01 PM.png>)

