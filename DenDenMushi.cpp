#include "Image_Class.h"
using namespace std;
Image DenDenMushi(Image& img){
for(int i = 0; i < img.height; i++){
  if(i%2==0){
    for(int j = 0; j < img.width; j++){
        for(int k = 0; k < img.channels; k++){
            img(j,i,k)*=0.3;
        }

}
}
}
return img;
}
int main()
{
Image img("luffy.jpg");
img = DenDenMushi(img);
img.saveImage("luffy_DenDenMushi.jpg");
}
