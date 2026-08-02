# Queue Software

A full-stack queueing theory calculator built with React, Node.js/Express.js, and a compiled C++ calculation engine.

## Overview

Queue Software provides a web-based interface for calculating performance metrics for classical queueing models. The React frontend collects model parameters from the user and communicates with a Node.js/Express.js backend through the `/api/calculate` endpoint.

The backend acts as an orchestration layer. It validates and forwards calculation requests to the compiled C++ core engine, which performs the queueing calculations and returns the computed metrics to the backend. The backend then returns the result to the frontend for presentation.

The project follows a three-layer architecture:

```text
User
  |
  v
React Frontend
  |
  | POST /api/calculate
  v
Node.js + Express.js Backend
  |
  | invokes
  v
C++ Core Engine
  |
  v
Calculated Queueing Metrics
```

## System Design

### UML Use Case Diagram

![UML Use Case Diagram](./docs/case.png)

## Features

- Interactive queueing theory calculator interface.
- Support for six classical queueing models:
  - M/M/1
  - M/M/S
  - M/G/1
  - M/G/S
  - G/G/1
  - G/G/S
- Input validation and system stability checks.
- Calculation of key queueing performance metrics.
- Separation between presentation, API orchestration, and numerical computation.
- Native C++ computation for the core mathematical engine.

## Queueing Models

| Model | Description |
|---|---|
| M/M/1 | Single server with Poisson arrivals and exponential service |
| M/M/S | Multiple servers with Poisson arrivals and exponential service |
| M/G/1 | Single server with Poisson arrivals and general service time |
| M/G/S | Multiple servers with Poisson arrivals and general service time |
| G/G/1 | Single server with general arrivals and general service |
| G/G/S | Multiple servers with general arrivals and general service |

## Calculated Metrics

The engine calculates the following queueing performance measures where applicable:

- `λ` — Arrival rate
- `μ` — Service rate
- `ρ` — System utilization
- `Lq` — Average number of customers waiting in the queue
- `L` — Average number of customers in the system
- `Wq` — Average waiting time in the queue
- `W` — Average time spent in the system
- `P0` — Probability that the system is empty

The exact calculations depend on the selected queueing model.

## Technology Stack

### Frontend

- React
- JavaScript
- Tailwind CSS
- npm

The frontend provides the calculator interface, accepts user input, sends calculation requests, and displays the returned results.

### Backend

- Node.js
- Express.js
- REST API

The backend exposes:

```text
POST /api/calculate
```

It receives calculation parameters, invokes the C++ engine, and returns the computed result as a JSON response.

### Core Engine

- C++
- g++ / MinGW or GCC
- Native executable

The C++ engine contains the queueing theory calculation logic. It is invoked internally by the backend and is not directly exposed to the frontend.

## Project Structure

The project is organized as a monorepo containing the frontend, backend, and C++ engine.

```text
queue-software/
│
├── frontend/
│   ├── package.json
│   └── ...
│
├── backend/
│   ├── server.js
│   ├── package.json
│   ├── engine.exe
│   └── ...
│
├── core-engine/
│   ├── main.cpp
│   └── ...
│
├── package.json
└── README.md
```

The exact repository contents may vary as the project evolves.

## System Workflow

1. The user opens the React calculator.
2. The user selects a queueing model.
3. The user enters the required parameters such as arrival rate, service rate, variance, or number of servers.
4. The frontend sends the calculation request to `POST /api/calculate`.
5. The Express.js backend receives the request.
6. The backend invokes the compiled C++ core engine.
7. The C++ engine performs the selected queueing calculation.
8. The engine returns the calculated metrics to the backend.
9. The backend returns the result to the React frontend.
10. The frontend displays the calculated queueing metrics.

## Installation

### Prerequisites

Install the following before running the project:

- Node.js LTS, version 18 or newer
- npm
- A C++ compiler such as g++/MinGW-w64 on Windows or GCC on Linux/macOS
- Git

### 1. Clone the Repository

```bash
git clone <repo-url>
cd queue-software
```

Replace `<repo-url>` with the repository URL.

### 2. Install Backend Dependencies

```bash
cd backend
npm install
```

### 3. Build the C++ Core Engine

Move to the engine directory:

```bash
cd ../core-engine
```

Compile the C++ source:

```bash
g++ main.cpp -o engine.exe
```

This creates the native executable used by the backend.

### 4. Link the Engine to the Backend

Copy the generated executable into the backend directory:

```text
core-engine/engine.exe
        |
        v
backend/engine.exe
```

The backend must be able to access the executable when processing calculation requests.

### 5. Start the Backend

```bash
cd ../backend
node server.js
```

The Express server should now expose the calculation API.

### 6. Start the Frontend

Open another terminal:

```bash
cd frontend
npm install
npm start
```

The React application will start using the frontend development configuration.

## API

### Calculate Queueing Metrics

**Endpoint**

```text
POST /api/calculate
```

**Purpose**

Submits queueing parameters to the backend and returns calculated performance metrics.

The backend delegates the actual calculation to the C++ engine.

The precise request and response field names should be kept synchronized with the current backend implementation.

## Input Validation

Queueing systems require stability conditions. For example, a single-server system generally requires utilization below 1.

The application should validate inputs before passing them to the native engine. Invalid or unstable configurations should be rejected rather than forwarded to the calculation process.

Input validation is particularly important because the backend invokes a native executable.

## Architecture

The system uses a three-tier architecture:

### Presentation Layer

The React frontend handles:

- User interaction
- Model selection
- Parameter input
- API requests
- Result presentation

### Application Layer

The Node.js/Express.js backend handles:

- HTTP requests
- API routing
- Input processing
- Communication with the C++ engine
- Returning JSON results

### Computation Layer

The C++ core engine handles:

- Queueing theory formulas
- Stability calculations
- Performance metric calculations
- Native numerical computation

This separation allows the three layers to be maintained or replaced independently.

## Security Considerations

The following practices should be applied when deploying the application:

- Validate and sanitize all input received by `/api/calculate`.
- Never expose the C++ executable directly to the public network.
- Invoke the engine only through the backend.
- Use HTTPS in production.
- Apply rate limiting to the calculation endpoint when publicly deployed.
- Keep Node.js dependencies updated and audited.
- Do not commit secrets or unnecessary compiled artifacts to source control.

## Deployment

The React frontend can be deployed independently as a static application.

The backend requires an environment capable of running a persistent Node.js process and executing the compiled native engine.

Because the current engine is compiled as a Windows `.exe`, deployment to Linux-based infrastructure requires compiling the C++ source for the target operating system.

## Performance Considerations

The C++ engine provides native computation, but starting a separate executable for every request introduces process overhead.

For higher traffic, possible improvements include:

- Running the calculation engine as a persistent process.
- Using a socket-based calculation service.
- Creating a native Node.js addon using N-API.
- Load testing the backend under concurrent requests.
- Providing platform-specific builds of the C++ engine.

## Documentation

The project documentation covers:

- Project overview
- Architecture
- Data flow
- Repository structure
- API reference
- Installation
- Deployment
- Security
- Scalability
- Queueing theory models

## Queueing Theory References in the Engine

The C++ engine implements six models:

```text
M/M/1
M/M/S
M/G/1
M/G/S
G/G/1
G/G/S
```

The G/G/1 implementation uses Kingman's approximation, while the G/G/S implementation uses the Allen-Cunneen approximation as described in the project documentation.

## License

This repository is documented as a public project. Add the project's applicable license here if a specific open-source license has been selected.

## Project Status

The project is a full-stack queueing calculator consisting of a React frontend, Express.js backend, and compiled C++ calculation engine.

For development and maintenance, keep the API contract, frontend parameters, backend invocation logic, and C++ engine inputs/outputs synchronized.
