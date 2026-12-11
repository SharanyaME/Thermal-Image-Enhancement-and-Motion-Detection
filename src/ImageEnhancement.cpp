
#include "ImageEnhancement.hpp"

namespace ImageEnhancement
{
    // Convert input image to grayscale
    cv::Mat convertToGrayscale(const cv::Mat& input)
    {
        if (input.empty())
        {
            return cv::Mat();
        }

        if (input.channels() == 1)
        {
            return input.clone();
        }

        cv::Mat gray;
        cv::cvtColor(input, gray, cv::COLOR_BGR2GRAY);

        return gray;
    }

    // Apply histogram equalization
    cv::Mat applyHistogramEqualization(const cv::Mat& input)
    {
        if (input.empty())
        {
            return cv::Mat();
        }

        cv::Mat gray = convertToGrayscale(input);
        cv::Mat equalized;

        cv::equalizeHist(gray, equalized);

        return equalized;
    }

    // Apply CLAHE
    cv::Mat applyCLAHE(const cv::Mat& input)
    {
        if (input.empty())
        {
            return cv::Mat();
        }

        cv::Mat gray = convertToGrayscale(input);
        cv::Mat enhanced;

        cv::Ptr<cv::CLAHE> clahe = cv::createCLAHE(
            2.0,
            cv::Size(8, 8)
        );

        clahe->apply(gray, enhanced);

        return enhanced;
    }
}
