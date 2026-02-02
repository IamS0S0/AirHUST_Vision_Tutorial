#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
using namespace cv;
using namespace std;

//鼠标回调函数
void onMouse(int event,int x,int y,int flags,void* param){
    if(event==EVENT_LBUTTONDOWN){
        cout<<"mouse x:"<<x<<endl<<"y:"<<y<<endl;
    }
}

int main(){

    namedWindow("ClickToGetCoord", WINDOW_AUTOSIZE);
     setMouseCallback("ClickToGetCoord", onMouse);

    string file="../data/processed_lena.jpg";
  
    Mat img=cv::imread(file);
    if(img.empty()){
        cout<<"can not open file"<<endl;
        return 0;
    }

     string store="../data/right.jpg";
     cout<<"count blue and green!"<<endl;
    cv::imshow("ClickToGetCoord",img);
    cv::waitKey(0);

    //处理Rect
    int Re_x,Re_y,Re_w,Re_h;

cout<<"green to red!"<<endl;
cout<<"calculate Rect"<<endl;
cout<<"Rect_x:"<<endl;cin>>Re_x;
cout<<"Rect_y:"<<endl;cin>>Re_y;
cout<<"Rect_width:"<<endl;cin>>Re_w;
cout<<"Rect_height:"<<endl;cin>>Re_h;
Rect rect(Re_x,Re_y,Re_w,Re_h);
Mat ROI=img(rect);
Mat channels[3];

split(ROI,channels);
Mat new_channels[3]={channels[2],channels[0],channels[1]};//BGR
merge(new_channels,3,ROI);

cout<<"blue to red!"<<endl;
cout<<"calculate Rect"<<endl;
cout<<"Rect_x:"<<endl;cin>>Re_x;
cout<<"Rect_y:"<<endl;cin>>Re_y;
cout<<"Rect_width:"<<endl;cin>>Re_w;
cout<<"Rect_height:"<<endl;cin>>Re_h;
Rect rect2(Re_x,Re_y,Re_w,Re_h);
Mat ROI2=img(rect2);
Mat channels2[3];

split(ROI2,channels2);
Mat new_channels2[3]={channels2[2],channels2[1],channels2[0]};//BGR
merge(new_channels2,3,ROI2);

   cv::imshow("RightIMG",img);
    cv::waitKey(0);


     
    if(cv::imwrite(store,img)==false)cout<<"can not store"<<endl;
    destroyAllWindows(); // 释放所有窗口
    return 0;
}

