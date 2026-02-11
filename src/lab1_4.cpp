#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
using namespace cv;
using namespace std;



int main(){


    string file="../data/ranjinle.jpg";
  Mat img=imread(file,1);
  if(img.empty()){
    cout<<"can not open file"<<endl;
    return 0;
  }
  Point2f center (img.cols/2.0,img.rows/2.0);
  Mat r1=getRotationMatrix2D(center,30.0,1);
  Mat ans1,ans2;
  warpAffine(img,ans1,r1,img.size(),INTER_LINEAR,BORDER_CONSTANT ,Scalar(0,0,0));
cv::imshow("ans1", ans1);
 cv::waitKey( 0);


  if(imwrite("../data/ans1.jpg",ans1)==false){cout<<"can not store ans1!"<<endl;return 0;}
 Mat r2=getRotationMatrix2D(center,-30.0,1);
  warpAffine(ans1,ans2,r2,ans1.size(),INTER_LINEAR,BORDER_CONSTANT ,Scalar(0,0,0));
cv::imshow("ans2", ans2);
 cv::waitKey( 0);

  if(imwrite("../data/ans2.jpg",ans2)==false){cout<<"can not store ans2!"<<endl;return 0;}

    return 0;
}

