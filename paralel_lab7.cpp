#include <opencv2/opencv.hpp>
#include <omp.h>

int main() {
    setlocale(LC_ALL, "");
    cv::CascadeClassifier faceCascade;
    cv::CascadeClassifier eyeCascade;
    cv::CascadeClassifier smileCascade;


    if (!faceCascade.load("haarcascade_frontalface_default.xml")) {
        std::cerr << "Ошибка загрузки каскада\n";
        return -1;
    }

    if (!eyeCascade.load("haarcascade_eye.xml")) {
        std::cerr << "Ошибка загрузки каскада глаз\n";
        return -1;
    }

    if (!smileCascade.load("haarcascade_smile.xml")) {
        std::cerr << "Ошибка загрузки каскада улыбки\n";
        return -1;
    }


    cv::VideoCapture cap("ZUA.mp4");
    if (!cap.isOpened()) {
        std::cerr << "Ошибка открытия видео\n";
        return -1;
    }

    double videoFPS = cap.get(cv::CAP_PROP_FPS);
    std::cout << "Видео FPS: " << videoFPS << std::endl;

    int frameCount = 0;
    auto startTime = std::chrono::steady_clock::now();

    cv::Mat frame, gray;
    while (cap.read(frame)) {
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        cv::equalizeHist(gray, gray);

        std::vector<cv::Rect> faces;
        faceCascade.detectMultiScale(gray, faces, 1.3, 7);



        omp_set_num_threads(12);

#pragma ompparallel for
        for (auto& f : faces) {

            cv::rectangle(frame, f, { 0, 255, 0 }, 2);
            cv::Mat faceROI = gray(f);
            cv::Mat faceROI_c = frame(f);

            std::vector<cv::Rect> eyes;
            eyeCascade.detectMultiScale(faceROI, eyes, 1.3, 18);

            for (auto& g : eyes) {
                cv::rectangle(faceROI_c, g, { 255, 0, 0 }, 2);
            }

            std::vector<cv::Rect> smiles;
            smileCascade.detectMultiScale(faceROI, smiles, 1.25, 21);

            for (auto& t : smiles) {
                cv::rectangle(faceROI_c, t, { 0, 0, 255 }, 2);
            }

        }

        frameCount++;
        auto currentTime = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(currentTime - startTime).count();

        if (elapsed >= 1) {
            double realFPS = frameCount / elapsed;

            std::cout << "Real FPS: " << realFPS << " | Video FPS: " << videoFPS << std::endl;

            cv::putText(frame,
                "Real FPS: " + std::to_string(realFPS).substr(0, 5),
                cv::Point(10, 30),
                cv::FONT_HERSHEY_SIMPLEX,
                0.8,
                cv::Scalar(0, 255, 0),
                2);

            cv::putText(frame,
                "Video FPS: " + std::to_string(videoFPS).substr(0, 5),
                cv::Point(10, 60),
                cv::FONT_HERSHEY_SIMPLEX,
                0.8,
                cv::Scalar(255, 255, 0),
                2);

            frameCount = 0;
            startTime = currentTime;
        }

        cv::imshow("Faces", frame);
        double fps = cap.get(cv::CAP_PROP_FPS);
        if (cv::waitKey(1) == 27) break;

    }
    return 0;
}