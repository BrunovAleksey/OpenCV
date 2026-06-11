#include <iostream>
#include <opencv2/opencv.hpp>
#include <windows.h>
#include <locale>
#include <codecvt>
#include <vector>
#include <fstream>
#include <complex>
#include <omp.h>
using namespace cv;
using namespace std;

int main()
{
    cv::VideoCapture cap("video.mkv");

    if (!cap.isOpened()) {
        std::cerr << "Ошибка открытия видео\n";
        return -1;
    }

   


   
}
