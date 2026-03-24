## Monopoly 3D - C++ Server

### Prerequisites

- A compiler supporting **C++17** (GCC, Clang, MSVC...)
- **CMake** (version 3.10 minimum)

> *No external library installation is required. Asio, WebSocket++, and nlohmann/json are already included as Header-Only within the project.*

### Build Instructions

From the root of the project, run the following commands to generate the executable:

```bash
mkdir build && cd build
cmake ../server
make
```

### Running the Server

Once the build is complete, launch the server using:

```bash
./MonopolyServer
```

### Tests

```bash
make MonopolyTests
```

### Clean

```bash
cd ..
rm -rf build
```
