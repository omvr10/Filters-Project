#include <iostream>
#include "Image_Class.h"
#include <string>
#include <algorithm>

using namespace std;
void BetterImage(Image& img) {
	for (int i = 0; i < img.width; i++) {
		for (int j = 0; j < img.height; j++) {
		   int r = img (i,j,0)+20;
		   int g = img (i,j,1)+20;
		   int b = img (i,j,2)+20;
	       r*=1.2;
	       g*=1.1;
	       b*=0.9;
	       img(i,j,0)=std::clamp(r , 0 , 255);
	       img(i,j,1)=std::clamp(g , 0 , 255);
	       img(i,j,2)=std::clamp(b , 0 , 255);
		}
	}
}
int main() {
	Image img("photo1.jpg");
	BetterImage(img);
	img.saveImage("photxo.jpg");
}
