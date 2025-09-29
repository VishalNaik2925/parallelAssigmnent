#!/bin/bash

echo "Starting Parallel Prime Computer..."

echo ""
echo "Installing frontend dependencies..."
npm install

echo ""
echo "Building backend..."
cd backend
make build
if [ $? -ne 0 ]; then
    echo "Backend build failed. Make sure you have GCC with OpenMP support installed."
    echo "You can still run the frontend with simulation mode."
    cd ..
else
    echo ""
    echo "Starting backend server..."
    make run &
    BACKEND_PID=$!
    cd ..
    
    # Wait a moment for the server to start
    sleep 2
fi

echo ""
echo "Starting React frontend..."
echo "The application will open in your browser at http://localhost:3000"
npm start

# Clean up background process if it exists
if [ ! -z "$BACKEND_PID" ]; then
    kill $BACKEND_PID 2>/dev/null
fi
