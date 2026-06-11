#include <iostream>
#include <opencv2/opencv.hpp>
#include <windows.h>
#include <locale>
#include <codecvt>
#include <vector>
using namespace cv;
using namespace std;

bool check_angle(const auto& c, cv::Mat result) {
	std::vector<cv::Point> approx;
	const auto& contour = c;
	cv::approxPolyDP(contour, approx,
		0.02 * cv::arcLength(contour, true),
		true);

	if (approx.size() < 10) {
		//rectangle
		if (approx.size() == 4) {
			cv::drawContours(result, std::vector<std::vector<cv::Point>>{approx},
				-1, cv::Scalar(255, 0, 0), 2);

			cv::Moments m = cv::moments(contour);
			cout << "Coords: " << approx << endl;

			cv::Point2f center(m.m10 / m.m00, m.m01 / m.m00);

			cv::putText(result,
				"rectangle",
				Point(center.x - 40, center.y),
				FONT_HERSHEY_TRIPLEX,
				0.5,
				Scalar(255, 0, 0),
				1);

			float peri = cv::arcLength(contour, true);

			std::stringstream str;
			str << "Perimetr: " << peri;
			std::string text = str.str();
			cout << text << endl;

			cv::putText(result,
				text,
				Point(center.x - 60, center.y + 30),
				FONT_HERSHEY_TRIPLEX,
				0.5,
				Scalar(255, 0, 0),
				1);

			return true;
		}

		//triangle
		if (approx.size() == 3) {
			cv::drawContours(result, std::vector<std::vector<cv::Point>>{approx},
				-1, cv::Scalar(0, 255, 255), 2);

			cv::Moments m = cv::moments(contour);

			cv::Point2f center(m.m10 / m.m00, m.m01 / m.m00);

			cv::putText(result,
				"triangle",
				Point(center.x - 40, center.y),
				FONT_HERSHEY_TRIPLEX,
				0.5,
				Scalar(255, 0, 0),
				1);

			float peri = cv::arcLength(contour, true);

			std::stringstream str;
			str << "Perimetr: " << peri;
			std::string text = str.str();

			cv::putText(result,
				text,
				Point(center.x - 60, center.y + 30),
				FONT_HERSHEY_TRIPLEX,
				0.5,
				Scalar(255, 0, 0),
				1);

			return true;
		}

		//triangle
		if (approx.size() == 5) {
			cv::drawContours(result, std::vector<std::vector<cv::Point>>{approx},
				-1, cv::Scalar(0, 0, 255), 2);

			cv::Moments m = cv::moments(contour);

			cv::Point2f center(m.m10 / m.m00, m.m01 / m.m00);

			cv::putText(result,
				"fiveangle",
				Point(center.x - 40, center.y),
				FONT_HERSHEY_TRIPLEX,
				0.5,
				Scalar(255, 0, 0),
				1);

			float peri = cv::arcLength(contour, true);

			std::stringstream str;
			str << "Perimetr: " << peri;
			std::string text = str.str();

			cv::putText(result,
				text,
				Point(center.x - 60, center.y + 30),
				FONT_HERSHEY_TRIPLEX,
				0.5,
				Scalar(255, 0, 0),
				1);

			return true;
		}

		//triangle
		if (approx.size() == 6) {
			cv::drawContours(result, std::vector<std::vector<cv::Point>>{approx},
				-1, cv::Scalar(255, 255, 0), 2);
			cv::Moments m = cv::moments(contour);

			cv::Point2f center(m.m10 / m.m00, m.m01 / m.m00);

			cv::putText(result,
				"sixangle",
				Point(center.x - 40, center.y),
				FONT_HERSHEY_TRIPLEX,
				0.5,
				Scalar(255, 0, 0),
				1);

			float peri = cv::arcLength(contour, true);

			std::stringstream str;
			str << "Perimetr: " << peri;
			std::string text = str.str();

			cv::putText(result,
				text,
				Point(center.x - 60, center.y + 30),
				FONT_HERSHEY_TRIPLEX,
				0.5,
				Scalar(255, 0, 0),
				1);

			return true;
		}
	}
	else return false;

}

bool check_circle(const auto& contour, cv::Mat result, double area) {
	double peri = cv::arcLength(contour, true);
	double circularity = 4 * CV_PI * area / (peri * peri);

	if (circularity > 0.85) {

		cv::Moments m = cv::moments(contour);

		cv::Point2f center(m.m10 / m.m00, m.m01 / m.m00);

		std::vector<double> radii;
		for (const auto& point : contour) {
			radii.push_back(cv::norm(center - cv::Point2f(point)));
		}

		double max_rad = 0;
		for (double r : radii) {
			if (r > max_rad) {
				max_rad = r;
			}
		}

		double min_rad = max_rad;
		for (double r : radii) {
			if (r < min_rad) {
				min_rad = r;
			}
		}

		cout << "Max radius: " << max_rad << endl;
		cout << "Min radius: " << min_rad << endl;

		cv::drawContours(result, std::vector<std::vector<cv::Point>>{contour},
			-1, cv::Scalar(0, 255, 0), 2);

		if ((max_rad - min_rad) < 10) {
			std::stringstream str;
			str << "perimetr: " << peri;
			std::string text = str.str();
			cout << text << endl;

			cv::putText(result,
				"krug",
				Point(center.x - 40, center.y),
				FONT_HERSHEY_TRIPLEX,
				0.5,
				Scalar(255, 0, 0),
				1);

			cv::putText(result,
				text,
				Point(center.x - 60, center.y + 30),
				FONT_HERSHEY_TRIPLEX,
				0.5,
				Scalar(255, 0, 0),
				1);
			return true;
		}
		else {
			std::stringstream str;
			str << "perimetr: " << peri;
			std::string text = str.str();
			cout << text << endl;

			cv::putText(result,
				"oval",
				Point(center.x - 40, center.y),
				FONT_HERSHEY_TRIPLEX,
				0.5,
				Scalar(255, 0, 0),
				1);

			cv::putText(result,
				text,
				Point(center.x - 60, center.y + 30),
				FONT_HERSHEY_TRIPLEX,
				0.5,
				Scalar(255, 0, 0),
				1);
			return true;
		}

		
	}
	else return false;
}

int main() {
	cv::Mat edges;
	Mat canvas(600, 800, CV_8UC3, Scalar(0, 0, 0));
	
	Mat img = cv::imread("C:/cv/cv_test1/figures.jpg");
	cv::Canny(img, edges, 50, 150);

	imshow("Границы Кэнни", edges);
	cv::waitKey(0);

	std::vector<std::vector<cv::Point>> contours;
	cv::findContours(edges, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

	cv::Mat result = img.clone();


	for (const auto& c : contours) {
		
		double area = cv::contourArea(c);
		if (area > 2000) {
			if (check_circle(c, result, area) == false) {
				check_angle(c, result);
			}
		}
		
		
	}
	
	cv::imshow("Detected Shapes", result);
	cv::waitKey(0);

	return 0;


}
