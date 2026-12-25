# MyMessenger

A client-server messaging application written in C++.

MyMessenger is a personal project focused on exploring network programming, C++ application architecture, and communication between a native C++ backend and a frontend.

The project was designed and implemented independently, with an emphasis on class design, modularity, and separation of responsibilities.

## Key Features

- Client-server communication over TCP
- Custom message protocol with JSON serialization
- Separate client and server components
- Command-based message processing
- Thread-safe message handling
- Frontend integration

## Architecture

The application follows a modular monolithic architecture.

The codebase is organized into separate client-side and server-side components. Communication logic, command processing, configuration, and logging are encapsulated in dedicated classes and modules.

The architecture was initially designed before implementation and refined during development as the project evolved.

## Technical Stack

- **Language:** C++
- **Networking:** TCP / Windows Sockets
- **Serialization:** JSON
- **Build system:** CMake

## Project Goals

The main goals of this project were:

- Gain practical experience with network programming in C++.
- Explore client-server communication.
- Design a maintainable class structure.
- Apply object-oriented design principles and design patterns.
- Integrate a C++ application with a frontend.

## Project Status

Completed. No active development is planned.