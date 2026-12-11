
#ifndef IMAGE_ENHANCEMENT_HPP
#define IMAGE_ENHANCEMENT_HPP

#include <opencv2/opencv.hpp>

namespace ImageEnhancement
{
    cv::Mat convertToGrayscale(const cv::Mat& input);

    cv::Mat applyHistogramEqualization(const cv::Mat& input);

    cv::Mat applyCLAHE(const cv::Mat& input);
}

#endif
