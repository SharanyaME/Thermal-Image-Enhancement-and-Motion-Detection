#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/geometry/2d.hpp>
#include <chrono>
#include <vector>

int main()
{
    std::cout << "Thermal Motion Detection Project"
              << std::endl;

    // Open thermal video
    cv::VideoCapture cap("data/thermal_video.mp4");

    if (!cap.isOpened())
    {
        std::cerr << "Error: Could not open thermal_video.mp4"
                  << std::endl;
        return 1;
    }

    std::cout << "Video opened successfully!" << std::endl;

    cv::Mat frame, gray, previousGray, difference, thresholdImage;

    double totalLatency = 0.0;
    int frameCount = 0;

    while (cap.read(frame))
    {
        auto start = std::chrono::high_resolution_clock::now();

        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

        if (!previousGray.empty())
        {
            cv::absdiff(previousGray, gray, difference);

            cv::threshold(difference, thresholdImage,
                          25, 255, cv::THRESH_BINARY);

            cv::Mat kernel = cv::getStructuringElement(
                cv::MORPH_RECT, cv::Size(3, 3));

            cv::morphologyEx(thresholdImage, thresholdImage,
                             cv::MORPH_OPEN, kernel);

            std::vector<std::vector<cv::Point>> contours;

            cv::findContours(thresholdImage, contours,
                             cv::RETR_EXTERNAL,
                             cv::CHAIN_APPROX_SIMPLE);

            for (const auto& contour : contours)
            {
                if (cv::contourArea(contour) > 500)
                {
                    cv::Rect box = cv::boundingRect(contour);

                    cv::rectangle(frame, box,
                                  cv::Scalar(0, 255, 0), 2);
                }
            }
        }

        previousGray = gray.clone();

        auto end = std::chrono::high_resolution_clock::now();

        double latency = std::chrono::duration<double,
            std::milli>(end - start).count();

        totalLatency += latency;
        frameCount++;

        double fps = 1000.0 / latency;

        cv::putText(frame,
                    "FPS: " + std::to_string(fps),
                    cv::Point(20, 30),
                    cv::FONT_HERSHEY_SIMPLEX,
                    0.7, cv::Scalar(0, 255, 0), 2);

        cv::imshow("Thermal Motion Detection", frame);

        if (cv::waitKey(30) == 27)
        {
            break;
        }
    }

    cap.release();
    cv::destroyAllWindows();

    if (frameCount > 0)
    {
        std::cout << "Processed frames: " << frameCount << std::endl;
        std::cout << "Average latency: "
                  << totalLatency / frameCount << " ms"
                  << std::endl;
        std::cout << "Average FPS: "
                  << 1000.0 / (totalLatency / frameCount)
                  << std::endl;
    }

    return 0;
}
