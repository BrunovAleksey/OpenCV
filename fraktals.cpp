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


int main() {
    
    const int width = 800;
    const int height = 800;
    const int max_iter = 1000;

    setlocale(LC_ALL, "");

    Mat image(height, width, CV_8UC3);

    auto start1 = std::chrono::high_resolution_clock::now();

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            // Масштабирование пикселей в область комплексной плоскости
            std::complex<double> c((double)x / width * 3.0 - 2.1,
                (double)y / height * 2.4 - 1.2);
            std::complex<double> z(0, 0);
            int iter = 0;

            // Основной цикл Мандельброта
            while (std::abs(z) < 2.0 && iter < max_iter) {
                z = z * z + c;
                iter++;
            }


            if (iter == max_iter) {
                image.at<Vec3b>(y, x) = Vec3b(0, 0, 0);
            }
            else {
                int color = (iter % 8) * 32;
                image.at<Vec3b>(y, x) = Vec3b(color, color, color);
            }
        }
        
    }
    auto end1 = std::chrono::high_resolution_clock::now();
    auto duration1 = std::chrono::duration_cast<std::chrono::milliseconds>(end1 - start1);

    std::cout << "Prympy metod: " << " (" << duration1.count() << " ms)" << std::endl;
    namedWindow("Mandelbrot", WINDOW_AUTOSIZE);
    imshow("Mandelbrot", image);
    waitKey(0); 

    omp_set_num_threads(12);
    auto start2 = std::chrono::high_resolution_clock::now();
    #pragma omp parallel for 
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {

            std::complex<double> c((double)x / width * 3.0 - 2.1,
                (double)y / height * 2.4 - 1.2);
            std::complex<double> z(0, 0);
            int iter = 0;


            while (std::abs(z) < 2.0 && iter < max_iter) {
                z = z * z + c;
                iter++;
            }


            if (iter == max_iter) {
                image.at<Vec3b>(y, x) = Vec3b(0, 0, 0);
            }
            else {
                int color = (iter % 8) * 32;
                image.at<Vec3b>(y, x) = Vec3b(color, color, color);
            }
        }

    }
    auto end2 = std::chrono::high_resolution_clock::now();
    
    auto duration2 = std::chrono::duration_cast<std::chrono::milliseconds>(end2 - start2);
    std::cout << "Paralel metod: " << " (" << duration2.count() << " ms)" << std::endl;

    namedWindow("Mandelbrot", WINDOW_AUTOSIZE);
    imshow("Mandelbrot", image);
    waitKey(0);

    return 0;
}

