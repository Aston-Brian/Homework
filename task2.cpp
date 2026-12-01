#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {
    Mat img = imread("../images/task2_image.jpg");
    if (img.empty()) {
        cout << "无法读取图像，请检查路径！" << endl;
        return -1;
    }

    Mat hsv;
    cvtColor(img, hsv, COLOR_BGR2HSV);

    Mat mask_red, mask_red2, mask_yellow, mask;
    inRange(hsv, Scalar(0, 150, 150), Scalar(10, 255, 255), mask_red);
    inRange(hsv, Scalar(160, 150, 150), Scalar(180, 255, 255), mask_red2);
    inRange(hsv, Scalar(10, 150, 150), Scalar(30, 255, 255), mask_yellow); 

    bitwise_or(mask_red, mask_red2, mask);
    bitwise_or(mask, mask_yellow, mask);

    Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
    morphologyEx(mask, mask, MORPH_CLOSE, kernel);

    
    vector<vector<Point>> contours;
    findContours(mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    for (size_t i = 0; i < contours.size(); i++) {
        Rect rect = boundingRect(contours[i]);
        double area = contourArea(contours[i]);
        float aspect_ratio = (float)rect.width / rect.height; 

        if (area > 10 && aspect_ratio < 0.8 && rect.height > 15) {
            rectangle(img, rect, Scalar(0, 255, 0), 2);
        }
    }

    imshow("Task 2 Result", img);
    imwrite("result_task2.jpg", img);
    waitKey(0);

    return 0;
}