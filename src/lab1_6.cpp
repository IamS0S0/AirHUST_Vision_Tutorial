#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
using namespace cv;
using namespace std;


/**
 * 固定阈值 + OTSU
 */
Mat threshold_fixed(const Mat& gray) {
    Mat binary;
    threshold(gray, binary, 0, 255, THRESH_BINARY_INV | THRESH_OTSU);
    return binary;
}

/**
 * 自适应阈值（高斯加权）
 */
Mat threshold_adaptive(const Mat& gray) {
    Mat binary;
    adaptiveThreshold(gray, binary, 255, ADAPTIVE_THRESH_GAUSSIAN_C, THRESH_BINARY_INV, 11, 2);
    return binary;
}

/**
 * 颜色阈值：HSV空间中提取蓝色区域（针对蓝底车牌）
 * 这是新添加的函数，用于颜色空间阈值分割
 */
Mat threshold_color(const Mat& src) {
    Mat hsv, binary;
    // 转换为HSV颜色空间
    cvtColor(src, hsv, COLOR_BGR2HSV);
    
    // 定义蓝色的HSV范围（根据实际图片可以微调）
    // 标准蓝色范围：H:100-124, S:43-255, V:46-255
    Scalar lower_blue(100, 43, 46);
Scalar upper_blue(124, 255, 180);  // 降低V上限，排除高亮度淡蓝色
    
    // 应用inRange进行颜色阈值分割
    inRange(hsv, lower_blue, upper_blue, binary);
    
    // 可选形态学操作去除噪点（小核开运算）
    Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
    morphologyEx(binary, binary, MORPH_OPEN, kernel);
    
    return binary;
}

int main() {
    string name;
    cout << "file name in data:" << endl;
    cin >> name;
    string file = string("../data/") + name;
    Mat img = imread(file, 1);
    if (img.empty()) {
        cout << "can not open file" << endl;
        return 0;
    }

  Mat binary = threshold_color(img);
  namedWindow("颜色阈值分割", WINDOW_NORMAL);
    resizeWindow("颜色阈值分割", binary.cols * 0.5, binary.rows * 0.5);
    imshow("颜色阈值分割", binary);
    waitKey(0);

 // 2. 形态学操作：闭运算连接断裂区域，开运算去除小噪点
    Mat morph;
    Mat kernel = getStructuringElement(MORPH_RECT, Size(11, 11));
    morphologyEx(binary, morph, MORPH_CLOSE, kernel);   // 先闭运算连接
  

    namedWindow("形态学操作", WINDOW_NORMAL);
    resizeWindow("形态学操作", morph.cols * 0.5, morph.rows * 0.5);
    imshow("形态学操作", morph);
    waitKey(0);

    vector<vector<Point>> contours;
    findContours(morph.clone(), contours, cv::noArray(), RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    Mat cont_img = img.clone();
    drawContours(cont_img, contours, -1, Scalar(0, 0, 255), 1);
    

    cv::namedWindow("所有外层轮廓", cv::WINDOW_NORMAL);
    cv::resizeWindow("所有外层轮廓", cont_img.cols * 0.5, cont_img.rows * 0.5);
    imshow("所有外层轮廓", cont_img);
    cv::waitKey(0);

    vector<Point> candidateContour;
    for (size_t i = 0; i < contours.size(); i++) {
        cout<<i<<":"<<endl;
        double area = contourArea(contours[i]);
        if (area < 500) {
            cout<<"area:"<<area<<endl;
            continue;
        }


           // ========== 修改点：使用 minAreaRect 替代 boundingRect ==========
        RotatedRect rect = minAreaRect(contours[i]);  // 获取最小外接旋转矩形
        float width = rect.size.width;
        float height = rect.size.height;
        if (width < height) swap(width, height);      // 确保 width 是较长边
        float aspect_ratio = width / height;
        cout << "radio:" << aspect_ratio << endl;
        if (aspect_ratio < 2 || aspect_ratio > 5) {
            continue;
        }

        // 计算矩形度（轮廓面积 / 旋转矩形面积）
        float rect_area = width * height;
        float rectness = area / rect_area;
        cout << "rect_area:" << rect_area << "  " << "area:" << area << endl;
        cout << "rectness:" << rectness << endl;
        if (rectness < 0.6) continue;
       
             candidateContour = contours[i];
        Mat candidate_count_img=img.clone();
drawContours(candidate_count_img, contours, i, Scalar(0, 255, 0), 1);
        cv::namedWindow("筛选后的疑似车牌轮廓", cv::WINDOW_NORMAL);
        cv::resizeWindow("筛选后的疑似车牌轮廓", candidate_count_img.cols * 0.5, candidate_count_img.rows * 0.5);
        imshow("筛选后的疑似车牌轮廓", candidate_count_img);
        cv::waitKey(0);
        break;
    }

    if (candidateContour.empty()) {
        cout << "未找到符合条件的车牌轮廓！" << endl;
        return -1;
    }

    vector<Point> plateCorners;
    double epsilon = 0.02 * arcLength(candidateContour, true);
    approxPolyDP(candidateContour, plateCorners, epsilon, true);
    if (plateCorners.size() == 4) {
        Point tl, tr, bl, br;
        int minSUM = plateCorners[0].x + plateCorners[0].y;
        int maxSUM = minSUM;
        tl = plateCorners[0];
        tr = plateCorners[0];
        bl = plateCorners[0];
        br = plateCorners[0];
        int minDIFF = plateCorners[0].x - plateCorners[0].y;
        int maxDIFF = minDIFF;
        cout << "成功找到车牌4个顶点：" << endl;
         // 计算所有点的和与差
          int sum[4], diff[4];
         for (int i = 0; i < 4; i++) {
           sum[i] = plateCorners[i].x + plateCorners[i].y;
           diff[i] = plateCorners[i].x - plateCorners[i].y;
          }
// 找到最小和（左上角）、最大和（右下角）、最小差（左下角）、最大差（右上角）
int idx_tl = min_element(sum, sum+4) - sum;
int idx_br = max_element(sum, sum+4) - sum;
int idx_bl = min_element(diff, diff+4) - diff;
int idx_tr = max_element(diff, diff+4) - diff;

 tl = plateCorners[idx_tl];
 tr = plateCorners[idx_tr];
 br = plateCorners[idx_br];
 bl = plateCorners[idx_bl];

        vector<Point2f> targetCorners = { Point2f(0, 0), Point2f(440, 0), Point2f(440, 140), Point2f(0, 140) };
        vector<Point2f> srcCorners;
        srcCorners.push_back(Point2f((float)tl.x, (float)tl.y));
        srcCorners.push_back(Point2f((float)tr.x, (float)tr.y));
        srcCorners.push_back(Point2f((float)br.x, (float)br.y));
        srcCorners.push_back(Point2f((float)bl.x, (float)bl.y));

        Mat M = getPerspectiveTransform(srcCorners, targetCorners);
        Mat warpedPlate;
        warpPerspective(img, warpedPlate, M, Size(440, 140), INTER_LINEAR, BORDER_CONSTANT);
        

        cv::namedWindow("矫正后的标准车牌", cv::WINDOW_NORMAL);
        cv::resizeWindow("矫正后的标准车牌", warpedPlate.cols * 0.5, warpedPlate.rows * 0.5);
        imshow("矫正后的标准车牌", warpedPlate);
        cv::waitKey(0);

        string store = string("../data/") + string("warped_") + name;
        imwrite(store, warpedPlate);
    } else {
        cout << "未找到车牌4个顶点：" << endl;
    }
    return 0;
}
