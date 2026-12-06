# Alpha

Alpha is a C++ research simulator I developed around 2016 to explore physical field equations in an interactive 3D view. I used Alpha to produce the numerical simulation figures in my paper [*Classical World Theory*](https://www.researchgate.net/publication/295883107_Classical_World_Theory) (CWT). I first made the source code publicly available in 2026.

![Animated preview of the Alpha simulation](docs/images/Simulation.gif)

## About Alpha

Classical world theory is a proposed geometric framework that brings gravitation, electromagnetism, and dark energy into a common field equation. The paper develops a numerical formulation based on the BSSN formulation of numerical relativity and uses Alpha to explore initial solutions. [*Classical World Theory*, Section 4](https://www.researchgate.net/publication/295883107_Classical_World_Theory)

Alpha uses OpenGL for visualization and OpenCL for GPU computation. You can move through field slices, view vector fields, and render scalar fields as volumes. The source also contains configurations for other models, including Maxwell, Einstein–Maxwell, and Klein–Gordon equations.

The model is selected at build time through `CARRIER` and `EQUATION` in [`src/Alpha.h`](src/Alpha.h). The current source selects the complex world equation (`_C_012`). For the published classical simulation settings, see [Sections 4.7.2–4.7.3 of *Classical World Theory*](https://www.researchgate.net/publication/295883107_Classical_World_Theory).

## Simulation images from the Classical World Theory paper

![Six snapshots of electric and magnetic fields on a central grid slice at timesteps 0, 100, 200, 300, 400, and 450](docs/images/cwt-field-evolution.png)

**Figure 3.** Electric (blue) and magnetic (yellow, barely visible) fields on the central (x,z) slice of a Cartesian grid. The six panels track the evolution of the model in Section 4.7.3. [*Classical World Theory*, p. 163](https://www.researchgate.net/publication/295883107_Classical_World_Theory)

![Side-by-side volume renderings of the BSSN metric component for Einstein–Maxwell theory and electrogravitation](docs/images/cwt-gravity-comparison.png)

**Figure 2.** Volume renderings of the same BSSN metric component at timestep 100 for Einstein–Maxwell theory (left) and electrogravitation (right), using the same visualization settings. [*Classical World Theory*, p. 161](https://www.researchgate.net/publication/295883107_Classical_World_Theory)

## Installation

The build below targets Debian and Ubuntu. Running the simulation requires a graphical session with OpenGL/GLX and a GPU driver with an OpenCL runtime that supports OpenGL sharing. The default model uses double precision, so the GPU also needs OpenCL double-precision support.

Install the build dependencies.

```sh
sudo apt install g++ freeglut3-dev libglew-dev libglu1-mesa-dev ocl-icd-opencl-dev
```

Clone the repository and build from its root.

```sh
git clone https://github.com/rbirkl/Alpha.git
cd Alpha
g++ -O2 -fopenmp src/Alpha.c++ -o Alpha -lGLEW -lglut -lGLU -lGL -lOpenCL
./Alpha --help
```

## Usage

Start Alpha in a window with `./Alpha -w`. Use `./Alpha` for fullscreen, or `./Alpha -w 1280 720` to specify a window size. Press **F1** in the simulation window for the controls available in your build.

![Alpha displaying scalar fields and switching between field views](docs/images/Fields.gif)

| Control | Action |
| --- | --- |
| **F1** | Toggle the help overlay |
| **F2** | Toggle the information overlay |
| **Space** | Pause or resume time integration |
| **Enter** | Toggle visualization |
| **←** / **→** | Switch to the previous or next field |
| **↑** / **↓** | Toggle field factors or show information about the current field, respectively |
| **G** | Toggle the grid |
| **S** | Toggle the volume shader |
| **O** / **F** | Return to the original view or switch to the front view, respectively |
| **Left / right mouse drag** | Rotate or translate the view, respectively |
| **Middle mouse drag** | Move through field slices |
| **Esc** | Exit Alpha |

Field controls depend on the selected model. Press **Enter** to restore the visualization if you’ve turned it off and want to see the help overlay again.

## License

Alpha is released under the [MIT License](LICENSE).

## Liability

Alpha is provided “as is,” without warranty of any kind. The author is not liable for damages arising from the use of Alpha.

## Citation

Cite the paper when discussing the CWT formulation or reproducing its figures. Cite the software when referring to Alpha in your research.

- Birkl, Reiner. [*Classical World Theory*](https://www.researchgate.net/publication/295883107_Classical_World_Theory). February 2016.
- Birkl, Reiner. [*Alpha*](https://github.com/rbirkl/Alpha) [computer software].

```bibtex
@misc{birkl_2016_CWT,
  author = {Birkl, Reiner},
  title  = {Classical World Theory},
  year   = {2016},
  month  = feb,
  url    = {https://www.researchgate.net/publication/295883107_Classical_World_Theory}
}

@misc{birkl_alpha,
  author       = {Birkl, Reiner},
  title        = {Alpha},
  howpublished = {Computer software},
  url          = {https://github.com/rbirkl/Alpha}
}
```
