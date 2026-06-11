#include <iostream>
#include <opencv2/opencv.hpp>
#include <windows.h>
#include <locale>
#include <codecvt>
#include <vector>
using namespace cv;
using namespace std;

int main() {
	Mat canvas(600, 800, CV_8UC3, Scalar(0, 0, 0));
	imshow("Image", canvas);
	waitKey(0);

	line(canvas, cv::Point(0, 0), Point(799, 599), Scalar(255, 0, 0), 3);
	imshow("Image", canvas);
	waitKey(0);

	rectangle(canvas, Point(100, 100), Point(300, 250), Scalar(0, 255, 0), 2);
	imshow("Image", canvas);
	waitKey(0);

	circle(canvas, Point(400, 300), 100, Scalar(0, 0, 255), -1);
	imshow("Image", canvas);
	waitKey(0);

	ellipse(canvas, Point(600, 300), Size(150, 70), 30, 0, 360, Scalar(0, 255, 255), 2);
	imshow("Image", canvas);
	waitKey(0);
	
	vector<Point> pts = { Point(500,100), Point(600,150), Point(650,250),
						 Point(550,300), Point(450,200) };
	polylines(canvas, pts, true, Scalar(255, 255, 0), 2);
	imshow("Image", canvas);
	waitKey(0);
	Mat background = canvas.clone();
	putText(canvas, "Brunov A.A. Group 22-PM-1",
		Point(280, 580),
		FONT_HERSHEY_TRIPLEX, 
		1.0, 
		Scalar(255, 255, 255), 
		2);
	imshow("Image", canvas);
	waitKey(0);
	cv::imwrite("figura.jpg", canvas);
	

	for (int i = 20; i < 281; i+=5) {
		for (int j = 40; j < 581; j += 5) {
			background.copyTo(canvas);
			putText(canvas, "Brunov A.A. Group 22-PM-1",
			Point(i, j),
			FONT_HERSHEY_TRIPLEX, 
			1.0, 
			Scalar(255, 255, 255), 
			2);
			imshow("Image", canvas);
			if (waitKey(30) == 27) { 
				return 0;
			}
			}
			
	}
	waitKey(0);
}
