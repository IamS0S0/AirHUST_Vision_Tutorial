#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
using namespace cv;
using namespace std;

void onMouse(int event,int x,int y,int flags,void* param){
    if(event==EVENT_LBUTTONDOWN){
        cout<<"mouse x:"<<x<<endl<<"y:"<<y<<endl;
    }
}

int main(){
    namedWindow("ClickToGetCoord", WINDOW_AUTOSIZE);
     setMouseCallback("ClickToGetCoord", onMouse);
  string name;
  cout<<"file name in data:"<<endl;
  cin>>name;
    string file=string("../data/")+name;
  Mat img=imread(file,1);
  if(img.empty()){
    cout<<"can not open file"<<endl;
    return 0;
  }

  //鼠标处理自己找到四个点
  float x1,y1,x2,y2,x3,y3,x4,y4;
   cout<<"find 4 points"<<endl;
 cv::imshow("ClickToGetCoord",img);
    cv::waitKey(0);
  cout<<"请输入左上点 x1 y1："<<endl;
    cin>>x1>>y1;
    cout<<"请输入右上点 x2 y2："<<endl;
    cin>>x2>>y2;
    cout<<"请输入右下点 x3 y3："<<endl;
    cin>>x3>>y3;
    cout<<"请输入左下点 x4 y4："<<endl;
    cin>>x4>>y4;
Point2f src[4]={Point2f(x1,y1),Point2f(x2,y2),Point2f(x3,y3),Point2f(x4,y4)};
Point2f dst[4] = {
    Point2f(0, 0),                // 左上
    Point2f(200, 0),             // 右上
    Point2f(200, 250),          // 右下
    Point2f(0, 250)              // 左下
};

Mat M=getPerspectiveTransform(src,dst,0);

Mat perspective_result,inverse_result;

warpPerspective(img,perspective_result,M,Size(200,250),INTER_LINEAR, BORDER_CONSTANT,cv::Scalar());

string store1 = string("../data/") + string("perspective_result") + name;
 imwrite(store1, perspective_result);
    imshow("正向透视变换结果（四边形→矩形）", perspective_result);
      cv::waitKey(0);

string store2= string("../data/") + string("inverse_result") + name;
Mat M_inv=M.inv(DECOMP_LU);
warpPerspective(perspective_result,inverse_result,M_inv,img.size(),INTER_LINEAR, BORDER_CONSTANT,cv::Scalar());
    imwrite(store2, inverse_result);  
      imshow("逆透视变换结果（矩形→原四边形）", inverse_result);
          cv::waitKey(0);
   destroyAllWindows();
return 0;
}

