#include <iostream>
#include <opencv2/opencv.hpp>
#include <windows.h>
#include <locale>
#include <codecvt>

int main() {

    cv::Mat img = cv::imread("C:/cv/cv_test1/cat2.jpg");

    if (img.empty()) {
        std::cout << "error";
        return -1;
    }

    cv::imshow("Image", img);
    cv::waitKey(0);

    cv::Mat resized;
    cv::resize(img, resized, cv::Size(), 0.5, 0.5);
    cv::imshow("Image", resized);
    cv::waitKey(0);

    cv::Mat gray;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);
    cv::imshow("Gray", gray);
    cv::waitKey(0);

    cv::GaussianBlur(img, img, cv::Size(5, 5), 0);
    cv::imshow("Image", img);
    cv::waitKey(0);

    cv::Canny(gray, img, 50, 150);
    cv::imshow("Image", img);
    cv::waitKey(0);
    cv::imwrite("gray.jpg", gray);
    cv::imwrite("pogranichnick.jpg", img);

    cv::Mat rotated;
    cv::Point2f center(img.cols / 2.0f, img.rows / 2.0f);
    cv::Mat M = cv::getRotationMatrix2D(center, 45, 1.0);
    cv::warpAffine(img, rotated, M, img.size());
    cv::imshow("Image", rotated);
    cv::waitKey(0);

    
    return 0;
}
