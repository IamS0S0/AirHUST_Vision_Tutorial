#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
using namespace cv;
using namespace std;
int flag=255;//to identify 1/0 or 0-255
int getNUM(const string& line,const string& key){
    size_t pos = line.find(key + "=");
    if (pos == string::npos) {
        cerr << "错误：未找到键 " << key << endl;
        return -1;
    }
    pos += key.size() + 1; // 跳过"宽度="这类前缀，定位到数值起始位置
    size_t end_pos = line.find(",", pos); // 找到数值后的逗号（结束位置）
    string val_str = line.substr(pos, end_pos - pos); // 截取数值字符串
    return stoi(val_str); // 转为整数
}

vector<int> splitComma(const string& line) {
    vector<int> nums;
    stringstream ss(line);
    string temp;
    while (getline(ss, temp, ',')) {
        if (!temp.empty()) nums.push_back(stoi(temp));
           if(stoi(temp)>1){flag=1;}
    }
    return nums;
}

Mat createMat(const string& path){
   ifstream txt_file(path);
   if(!txt_file.is_open()){
    cerr << "错误：无法打开像素文件 " << path << endl;
        return Mat();
   }
   string first_line;
   getline(txt_file,first_line);
   int cols=getNUM(first_line,"宽度");
   int rows = getNUM(first_line, "高度"); 
   int channels = getNUM(first_line, "通道数");
     int mat_type = (channels == 1) ? CV_8UC1 : CV_8UC3;
     Mat img(rows, cols, mat_type, Scalar(0));
       string pixel_line;
    int row_idx = 0;
    int pixel_count = 0;
    vector<int> all_pixels; // 存储所有像素值
    
    // 先读取所有行的像素值，合并为一个列表（适配跨行的情况）
    while (getline(txt_file, pixel_line)) {
        vector<int> line_pixels = splitComma(pixel_line);
        all_pixels.insert(all_pixels.end(), line_pixels.begin(), line_pixels.end());
    }
     if (mat_type == CV_8UC1) { // 单通道（灰度图）
        for (int i = 0; i < rows && pixel_count < all_pixels.size(); ++i) {
            uchar* row_ptr = img.ptr<uchar>(i);
            for (int j = 0; j < cols && pixel_count < all_pixels.size(); ++j) {
                row_ptr[j] = static_cast<uchar>(flag*all_pixels[pixel_count++]);
            }
        }
    } else if (mat_type == CV_8UC3) { // 三通道（彩色图，BGR顺序）
        for (int i = 0; i < rows && pixel_count < all_pixels.size(); ++i) {
            uchar* row_ptr = img.ptr<uchar>(i);
            for (int j = 0; j < cols && pixel_count+2 < all_pixels.size(); ++j) {
                // 按BGR顺序填充（OpenCV默认彩色格式）
                row_ptr[j*3 + 0] = static_cast<uchar>(all_pixels[pixel_count++]); // B通道
                row_ptr[j*3 + 1] = static_cast<uchar>(all_pixels[pixel_count++]); // G通道
                row_ptr[j*3 + 2] = static_cast<uchar>(all_pixels[pixel_count++]); // R通道
            }
        }
    }

    txt_file.close();
    return img;
     
}

int main(){
string txt_path ;
cout<<"txt_path:"<<endl;
cin>>txt_path;
  string save_path = "save/restored.png";
  cout<<"save_path"<<endl;
  cin>>save_path;
     Mat img = createMat(txt_path);
       if (img.empty()) {
        cerr << "图像创建失败！" << endl;
        return -1;
    }
     imshow("恢复的图像", img);
    cout << "按任意键关闭窗口并保存图像..." << endl;
    waitKey(0);
 if (imwrite(save_path, img)) {
        cout << "图像已保存至：" << save_path << endl;
    } else {
        cerr << "图像保存失败！" << endl;
    }
      destroyAllWindows();
    return 0;
}
