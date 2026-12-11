
#include <gtest/gtest.h>
#include <opencv2/opencv.hpp>

// Test 1: Verify that an OpenCV image can be created
TEST(ThermalImageTests, ImageCreation)
{
    cv::Mat image(480, 640, CV_8UC1);

    EXPECT_FALSE(image.empty());
    EXPECT_EQ(image.rows, 480);
    EXPECT_EQ(image.cols, 640);
}

// Test 2: Verify grayscale image type
TEST(ThermalImageTests, GrayscaleImageType)
{
    cv::Mat image(100, 100, CV_8UC1);

    EXPECT_EQ(image.type(), CV_8UC1);
}


#include "ImageEnhancement.hpp"

// Test 3: Grayscale conversion
TEST(ImageEnhancementTests, ConvertsColorImageToGrayscale)
{
    cv::Mat colorImage(100, 100, CV_8UC3,
                       cv::Scalar(100, 150, 200));

    cv::Mat gray =
        ImageEnhancement::convertToGrayscale(colorImage);

    EXPECT_FALSE(gray.empty());
    EXPECT_EQ(gray.channels(), 1);
}

// Test 4: Histogram equalization
TEST(ImageEnhancementTests, HistogramEqualizationWorks)
{
    cv::Mat input(100, 100, CV_8UC1,
                  cv::Scalar(100));

    cv::Mat output =
        ImageEnhancement::applyHistogramEqualization(input);

    EXPECT_FALSE(output.empty());
    EXPECT_EQ(output.type(), CV_8UC1);
    EXPECT_EQ(output.size(), input.size());
}

// Test 5: CLAHE enhancement
TEST(ImageEnhancementTests, CLAHEWorks)
{
    cv::Mat input(100, 100, CV_8UC1,
                  cv::Scalar(100));

    cv::Mat output =
        ImageEnhancement::applyCLAHE(input);

    EXPECT_FALSE(output.empty());
    EXPECT_EQ(output.type(), CV_8UC1);
    EXPECT_EQ(output.size(), input.size());
}

// Test 6: Empty image handling
TEST(ImageEnhancementTests, HandlesEmptyImage)
{
    cv::Mat input;

    cv::Mat output =
        ImageEnhancement::applyHistogramEqualization(input);

    EXPECT_TRUE(output.empty());
}


TEST(ImageEnhancementTests, HistogramEqualizationImprovesContrast)
{
    cv::Mat input(100, 100, CV_8UC1,
                  cv::Scalar(100));

    // Add a darker region to create a low-contrast image
    input(cv::Rect(0, 0, 50, 100)).setTo(90);

    cv::Mat output =
        ImageEnhancement::applyHistogramEqualization(input);

    double minValue, maxValue;

    cv::minMaxLoc(output, &minValue, &maxValue);

    EXPECT_GT(maxValue - minValue, 0);
}


TEST(ImageEnhancementTests, CLAHEPreservesImageProperties)
{
    cv::Mat input(100, 100, CV_8UC1,
                  cv::Scalar(100));

    input(cv::Rect(0, 0, 50, 100)).setTo(90);

    cv::Mat output =
        ImageEnhancement::applyCLAHE(input);

    EXPECT_FALSE(output.empty());
    EXPECT_EQ(output.size(), input.size());
    EXPECT_EQ(output.type(), input.type());
}

