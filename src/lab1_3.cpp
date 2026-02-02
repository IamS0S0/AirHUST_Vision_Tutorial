#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
using namespace cv;
using namespace std;



int main(){


    string file="../data/processed_lena.jpg";
  
    Mat img=cv::imread(file);
    if(img.empty()){
        cout<<"can not open file"<<endl;
        return 0;
    }

     string store="../data/right.jpg";


     Mat img_channels[3];
     split(img,img_channels);
     int gx1=0,gy1=0,gx2=0,gy2=0;
     for(int y=0;y<img.rows;y++){
        if(img_channels[1].at<uchar>(y+1, 110)-img_channels[1].at<uchar>(y, 110)>50 ){
            gy1=y+1;
        }
        else if(img_channels[1].at<uchar>(y,110)-img_channels[1].at<uchar>(y+1,110)>50){
            gy2=y;break;
        }
     }
      for(int x=0;x<img.cols;x++){
        if(img_channels[1].at<uchar>(100,x+1)-img_channels[1].at<uchar>(100,x)>50){
            gx1=x+1;
        }
        else if(img_channels[1].at<uchar>(100,x)-img_channels[1].at<uchar>(100,x+1)>50){
            gx2=x;break;
        }
     }


     int bx1=0,by1=0,bx2=0,by2=0;
     for(int y=0;y<img.rows;y++){
        if(img_channels[0].at<uchar>(y,60)<img_channels[2].at<uchar>(y,60)&&
        img_channels[0].at<uchar>(y+1,60)>img_channels[2].at<uchar>(y+1,60)){
            by1=y+1;
        }
        else if(img_channels[0].at<uchar>(y,60)>img_channels[2].at<uchar>(y,60)&&
        img_channels[0].at<uchar>(y+1,60)<img_channels[2].at<uchar>(y+1,60)){
            by2=y;break;
        }
     }
     if(by2==0)by2=img.rows;
      for(int x=0;x<img.cols;x++){
        if(img_channels[0].at<uchar>(310,x)<img_channels[2].at<uchar>(310,x)&&
    img_channels[0].at<uchar>(310,x+1)<img_channels[2].at<uchar>(310,x+1)){
            bx1=x+1;
        }
        else if(img_channels[0].at<uchar>(310,x)>img_channels[2].at<uchar>(310,x)&&
    img_channels[0].at<uchar>(310,x+1)<img_channels[2].at<uchar>(310,x+1)){
            bx2=x;break;
        }
     }

    //处理Rect



Rect rect(gx1,gy1,gx2-gx1,gy2-gy1);
Mat ROI=img(rect);
Mat channels[3];

split(ROI,channels);
Mat new_channels[3]={channels[2],channels[0],channels[1]};//BGR
merge(new_channels,3,ROI);


Rect rect2(bx1,by1,bx2-bx1,by2-by1);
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

