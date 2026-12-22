# PDE
This repo contains a lightweight PDE solver framework (1D examples) implemented in C++.
First milestone: Crank–Nicolson 1D heat equation solver with Thomas tridiagonal solver and manufactured-solution verification.

## Build
To compile native build
```bash
make
```

To compile the native build and run tests
```bash
make test
```

To compile the web build
```bash
make web
```
Builds and runs convergence check against an exact solution
```bash
make verify
```
