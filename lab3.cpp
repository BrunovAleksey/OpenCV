#include <iostream>
#include <opencv2/opencv.hpp>
#include <windows.h>
#include <locale>
#include <codecvt>
#include <vector>
using namespace cv;
using namespace std;

int main() {
	Mat hsv;
	Mat img = cv::imread("C:/cv/cv_test1/markers.jpg");
	cvtColor(img, hsv, COLOR_BGR2HSV);

	Mat mask1, mask2, mask3, mask;

	inRange(hsv, Scalar(40, 40, 40), Scalar(80, 255, 255), mask3);

	imshow("Green Objects", mask3);
	cv::waitKey(0);

	Mat result;
	img.copyTo(result, mask3);
	imshow("Green Objects", result);
	cv::waitKey(0);
}
