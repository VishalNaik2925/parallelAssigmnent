# Parallel Prime Computer

A web application that demonstrates the performance difference between serial and parallel computation for prime number generation using OpenMP.

## Features

- **Interactive Web Interface**: React-based frontend with intuitive controls
- **Dual Computation Modes**: Compare serial vs parallel prime computation
- **Real-time Performance Metrics**: Display computation time and prime count
- **Visual Comparison**: Bar chart showing performance differences
- **Educational Content**: Explanations of serial vs parallel computation
- **Fallback Simulation**: Works even when backend is unavailable

## Architecture

- **Frontend**: React with Recharts for visualization
- **Backend**: C with OpenMP for high-performance computation
- **Communication**: HTTP REST API with JSON responses
- **Cross-platform**: Supports Windows and Unix-like systems

## Prerequisites

### For the Backend (C/OpenMP)

**Windows:**
- GCC compiler with OpenMP support (MinGW-w64 recommended)
- Windows SDK (for winsock2.h)

**Linux/macOS:**
- GCC with OpenMP support
- Standard development tools (make, etc.)

### For the Frontend (React)

- Node.js (version 14 or higher)
- npm or yarn package manager

## Installation & Setup

### 1. Install Frontend Dependencies

```bash
npm install
```

### 2. Build the Backend

**On Windows:**
```bash
cd backend
make -f Makefile.windows build
```

**On Linux/macOS:**
```bash
cd backend
make build
```

### 3. Run the Application

**Option 1: Run both frontend and backend together**
```bash
npm run dev
```

**Option 2: Run separately**

Terminal 1 (Backend):
```bash
cd backend
make run  # or make -f Makefile.windows run on Windows
```

Terminal 2 (Frontend):
```bash
npm start
```

## Usage

1. **Open your browser** and navigate to `http://localhost:3000`
2. **Enter an upper limit** (e.g., 100,000) in the input field
3. **Select computation mode**:
   - **Serial**: Sequential processing using one CPU core
   - **Parallel**: Multi-threaded processing using OpenMP
4. **Click "Run Computation"** to test the selected mode
5. **Click "Compare Both Modes"** to run both and see the performance difference
6. **View results** including:
   - Number of primes found
   - Computation time in seconds
   - Bar chart comparison (when both modes are run)

## API Endpoints

The backend provides the following HTTP endpoints:

- `POST /compute` - Compute primes with specified limit and mode
  ```json
  {
    "limit": 100000,
    "mode": "serial" // or "parallel"
  }
  ```
  
  Response:
  ```json
  {
    "count": 9592,
    "time": 0.123456
  }
  ```

## Algorithm Details

The prime number detection uses an optimized algorithm:

1. **Efficiency Optimizations**:
   - Only checks divisors up to √n
   - Skips even numbers after 2 and 3
   - Tests only divisors of the form 6k±1

2. **Parallel Implementation**:
   - Uses OpenMP `#pragma omp parallel for reduction(+:count)`
   - Automatically distributes work across available CPU cores
   - Thread-safe counting using reduction clause

## Performance Characteristics

- **Serial computation**: Linear scaling with dataset size
- **Parallel computation**: Scales with number of CPU cores
- **Best performance gains**: Seen with larger datasets (>10,000 numbers)
- **Overhead considerations**: Thread management cost vs. computation savings

## Troubleshooting

### Backend Issues

**"fopenmp not found" error:**
- Install GCC with OpenMP support
- On Ubuntu: `sudo apt-get install gcc-multilib libomp-dev`
- On Windows: Use MinGW-w64 with OpenMP

**"winsock2.h not found" (Windows):**
- Install Windows SDK
- Or use Visual Studio Build Tools

**Port 8080 already in use:**
- Change the PORT constant in `backend/src/server.c`
- Or kill the process using port 8080

### Frontend Issues

**"Cannot connect to backend":**
- The frontend will automatically fall back to simulation mode
- Check that the backend is running on port 8080
- Verify no firewall is blocking the connection

**Dependencies installation fails:**
- Clear npm cache: `npm cache clean --force`
- Delete `node_modules` and `package-lock.json`, then run `npm install` again

## Development

### Project Structure

```
parallel/
├── public/
│   └── index.html
├── src/
│   ├── App.js          # Main React component
│   ├── index.js        # React entry point
│   └── index.css       # Styling
├── backend/
│   ├── src/
│   │   ├── prime_computer.c    # Core computation functions
│   │   ├── server.c            # Unix HTTP server
│   │   └── server_windows.c    # Windows HTTP server
│   ├── include/
│   │   └── prime_computer.h    # Header file
│   ├── Makefile               # Unix build configuration
│   └── Makefile.windows       # Windows build configuration
├── package.json
└── README.md
```

### Adding Features

1. **Modify computation logic**: Edit `backend/src/prime_computer.c`
2. **Update API endpoints**: Modify server files in `backend/src/`
3. **Enhance frontend**: Update `src/App.js` and `src/index.css`
4. **Add new visualizations**: Extend the Recharts implementation

## License

This project is open source and available under the MIT License.

## Contributing

Contributions are welcome! Please feel free to submit issues and pull requests.

## Acknowledgments

- OpenMP for parallel computing capabilities
- React and Recharts for the frontend framework
- Prime number theorem for mathematical insights
