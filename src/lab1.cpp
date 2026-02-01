#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
using namespace cv;
using namespace std;
int main(){
    string file;
    cout<<"file path:"<<endl;
    cin>>file;
    Mat img=cv::imread(file);
    if(img.empty()){
        cout<<"can not open file"<<endl;
        return 0;
    }
     string store;
     cout<<"store path:"<<endl;
     cin>>store;
    cv::imshow("img",img);
    cv::waitKey(0);
    if(cv::imwrite(store,img)==false)cout<<"can not store"<<endl;
    
    return 0;
}
