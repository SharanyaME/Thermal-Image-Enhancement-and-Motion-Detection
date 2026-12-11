
#include <iostream>
#include <opencv2/opencv.hpp>


int main()
{
    std::cout << "Thermal Image Enhancement Project" << std::endl;

    // Load thermal image
    cv::Mat image = cv::imread("Thermal_input.ppm");

    if (image.empty())
    {
        std::cerr << "Error: Could not load Thermal_input.ppm"
                  << std::endl;
        return 1;
    }

    std::cout << "Image loaded successfully!" << std::endl;
    std::cout << "Image size: " << image.cols
              << " x " << image.rows << std::endl;

    // Convert image to grayscale if required
    cv::Mat gray;

    if (image.channels() == 3)
    {
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    }
    else if (image.channels() == 4)
    {
        cv::cvtColor(image, gray, cv::COLOR_BGRA2GRAY);
    }
    else
    {
        gray = image.clone();
    }

    // Method 1: Histogram Equalization
    cv::Mat enhanced;

    cv::equalizeHist(gray, enhanced);

    cv::imwrite("thermal_enhanced.png", enhanced);

    std::cout << "Histogram equalization completed!"
              << std::endl;

    // Method 2: CLAHE Enhancement
    cv::Mat claheEnhanced;

    cv::Ptr<cv::CLAHE> clahe =
        cv::createCLAHE(2.0, cv::Size(8, 8));

    clahe->apply(gray, claheEnhanced);

    cv::imwrite("thermal_clahe.png", claheEnhanced);

    std::cout << "CLAHE enhancement completed!"
              << std::endl;

    // Sobel Edge Detection
    cv::Mat gradX, gradY, edges;

    cv::Sobel(enhanced, gradX, CV_32F, 1, 0);
    cv::Sobel(enhanced, gradY, CV_32F, 0, 1);

    cv::Mat absX, absY;

    cv::convertScaleAbs(gradX, absX);
    cv::convertScaleAbs(gradY, absY);

    cv::addWeighted(absX, 0.5, absY, 0.5, 0, edges);

    cv::imwrite("thermal_edges.png", edges);

    // Canny Edge Detection
    cv::Mat cannyEdges;

    cv::Canny(enhanced, cannyEdges, 100, 200);

    cv::imwrite("thermal_canny.png", cannyEdges);

    // Save original image
    cv::imwrite("thermal_original.png", image);

    std::cout << "Sobel edge detection completed!" << std::endl;
    std::cout << "Canny edge detection completed!" << std::endl;

    std::cout << "All image processing operations completed!"
              << std::endl;

    return 0;
}

