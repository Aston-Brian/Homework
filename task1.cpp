#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {
    
    Mat img = imread("../images/task1_image.jpg");
    if (img.empty()) {
        cout << "无法读取图像，请检查路径！" << endl;
        return -1;
    }

    Mat hsv;
    cvtColor(img, hsv, COLOR_BGR2HSV);

    Mat mask_blue;
    inRange(hsv, Scalar(100, 100, 100), Scalar(130, 255, 255), mask_blue);

    
    Mat mask_red1, mask_red2, mask_red;
    inRange(hsv, Scalar(0, 100, 100), Scalar(10, 255, 255), mask_red1);
    inRange(hsv, Scalar(160, 100, 100), Scalar(180, 255, 255), mask_red2);
    bitwise_or(mask_red1, mask_red2, mask_red); 

    
    vector<vector<Point>> contours_blue, contours_red;
    findContours(mask_blue, contours_blue, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    findContours(mask_red, contours_red, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    
    for (size_t i = 0; i < contours_blue.size(); i++) {
        if (contourArea(contours_blue[i]) > 200) { 
            Rect rect = boundingRect(contours_blue[i]);
            rectangle(img, rect, Scalar(0, 255, 255), 2); 
        }
    }

    
    for (size_t i = 0; i < contours_red.size(); i++) {
        if (contourArea(contours_red[i]) > 200) {
            Rect rect = boundingRect(contours_red[i]);
            rectangle(img, rect, Scalar(0, 255, 0), 2); 
        }
    }

    imshow("Task 1 Result", img);
    imwrite("result_task1.jpg", img);
    waitKey(0);

    return 0;
}