# Parallel Prime Computer - Complete Project Structure

## 📁 Project Overview
```
parallel/
├── 🎨 Frontend (React)
│   ├── public/
│   │   └── index.html
│   ├── src/
│   │   ├── App.js          # Main React component
│   │   ├── index.js        # React entry point
│   │   └── index.css       # Styling & animations
│   ├── package.json        # Dependencies & scripts
│   └── demo-config.json    # Configuration file
│
├── ⚙️ Backend (C/OpenMP)
│   ├── src/
│   │   ├── prime_computer.c    # Core computation engine
│   │   ├── server.c            # Unix HTTP server
│   │   └── server_windows.c    # Windows HTTP server
│   ├── include/
│   │   └── prime_computer.h    # Header definitions
│   ├── Makefile               # Unix build system
│   ├── Makefile.windows       # Windows build system
│   └── build.bat              # Windows build script
│
├── 🚀 Deployment Scripts
│   ├── start.bat              # Windows startup script
│   ├── start.sh               # Unix startup script
│   └── README.md              # Documentation
│
└── 📊 Build Output
    └── backend/build/          # Compiled binaries
```

## 🔄 Data Flow Architecture
```
User Interface (React) 
    ↕ HTTP/JSON API
Backend Server (C)
    ↕ OpenMP Threads
Prime Computation Engine
    ↕ System Resources
CPU Cores & Memory
```
