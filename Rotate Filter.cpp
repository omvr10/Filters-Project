#include "Image_Class.h"
using namespace std;
Image RotateImage90deg(Image& img){
    Image rotated(img.height,img.width);
    for(int i = 0; i<img.width; i++) {
        for(int j = 0; j<img.height; j++) {
            for(int k = 0; k<img.channels; k++) {
                rotated(img.height-1-j,i,k) = img(i,j,k);
            }
        }
    }
return rotated;
}
Image RotateImage180deg(Image& img){
   Image rotated(img.width,img.height);
    for(int i = 0; i<img.width; i++) {
        for(int j = 0; j<img.height; j++) {
            for(int k = 0; k<img.channels; k++) {
                rotated(img.width-1-i,img.height-1-j,k) = img(i,j,k);
            }
        }
    }
return rotated;
}
Image RotateImage270deg(Image& img){
   Image rotated(img.height,img.width);
    for(int i = 0; i<img.width; i++) {
        for(int j = 0; j<img.height; j++) {
            for(int k = 0; k<img.channels; k++) {
                rotated(j,img.width-1-i,k) = img(i,j,k);
            }
        }
    }
return rotated;
}
int main()
{
Image img("night3.jpg");
Image rotatedimg;
int x = 0;
int counter = 1;
do {
    cout<<"1->rotate 90deg"<<"\n"<<"2->rotate 180deg"<<"\n"<<"3->rotate 270deg"<<"\n";
    cin>>x;
    if (x==1){
        rotatedimg = RotateImage90deg(img);
        rotatedimg.saveImage("night3 90deg rotated.jpg");
        }
    else if (x==2){
        rotatedimg = RotateImage180deg(img);
        rotatedimg.saveImage("night3 180deg rotated.jpg");
        }
    else if (x==3){
        rotatedimg = RotateImage270deg(img);
        rotatedimg.saveImage("night3 270deg rotated.jpg");
        }
    cout<<"0-> exit"<<"\n"<<"1-> continue"<<"\n";
    cin>> counter;
    }while ( counter!=0 );
}
