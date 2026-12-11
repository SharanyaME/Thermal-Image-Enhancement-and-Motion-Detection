# Thermal Image Enhancement and Motion Detection

A C++ computer vision project developed using OpenCV to enhance low-contrast thermal images and detect moving objects in video frames. The project also includes Google Test for unit testing and CMake for build management.

## Project Overview

Thermal images can have low contrast, making it difficult to identify important objects and details. This project implements image enhancement techniques and motion detection algorithms to improve image visibility and identify moving regions.

## Features

### 1. Thermal Image Enhancement
- Grayscale image conversion.
- Histogram Equalization to improve overall image contrast.
- CLAHE (Contrast Limited Adaptive Histogram Equalization) to enhance local contrast.
- Sobel edge detection.
- Canny edge detection.

### 2. Motion Detection
- Video frame processing using OpenCV.
- Frame differencing to identify changes between consecutive frames.
- Thresholding to highlight moving regions.
- Morphological operations to reduce noise.
- Contour detection and bounding rectangles to identify moving objects.
- Performance evaluation using processing latency and FPS.

### 3. Unit Testing
- Google Test integration.
- Tests for image creation and grayscale conversion.
- Tests for histogram equalization and CLAHE.
- Empty image handling.
- Image dimensions and type validation.
- Contrast improvement verification.

## Technologies Used

- **Programming Language:** C++
- **Computer Vision:** OpenCV
- **Unit Testing:** Google Test
- **Build System:** CMake
- **Build Tool:** Ninja
- **Version Control:** Git and GitHub

## Project Structure

ThermalImage/
│
├── data/
│   └── thermal_video.mp4
│
├── include/
│   └── ImageEnhancement.hpp
│
├── src/
│   ├── main.cpp
│   ├── ImageEnhancement.cpp
│   └── MotionDetection.cpp
│
├── tests/
│   └── ThermalImageTests.cpp
│
├── Thermal_input.ppm
├── CMakeLists.txt
├── .gitignore
└── README.md

## Build and Run

### Prerequisites
- C++17 compatible compiler (GCC).
- OpenCV.
- CMake.
- Ninja.
- Google Test.

### Step 1: Clone the repository

git clone https://github.com/SharanyaME/Thermal-Image-Enhancement-and-Motion-Detection.git


### Step 2: Navigate to the project

cd Thermal-Image-Enhancement-and-Motion-Detection

### Step 3: Configure the project

cmake -S . -B build -G Ninja

### Step 4: Build the applications

cmake --build build

### Step 5: Run image enhancement

./build/ThermalImage.exe

### Step 6: Run motion detection

./build/MotionDetection.exe


Press the **Esc** key to close the motion detection window.

## Run Unit Tests

Execute the Google Test application:

./build/ThermalImageTests.exe


Alternatively, run tests through CTest:

ctest --test-dir build --output-on-failure


The current test suite contains **8 passing test cases**.

## Performance Evaluation

The motion detection module measures:
- **Processing Latency:** Time taken to process a video frame, measured in milliseconds.
- **FPS (Frames Per Second):** Number of frames processed per second.

These measurements help evaluate the application's processing performance.

## Future Improvements

- Improve motion detection accuracy.
- Add more comprehensive unit and integration tests.
- Optimize image-processing performance.
- Explore real-time thermal camera input.

