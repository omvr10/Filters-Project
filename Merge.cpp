#include <iostream>
#include "Image_Class.h"
#include <string>

using namespace std;
void imageMerge(Image& img1,Image& img2) {
	for (int i = 0; i < img1.width; i++) {
		for (int j = 0; j < img1.height; j++) {
					int r1 = img1(i, j, 0);
					int g1 = img1(i, j, 1);
					int b1 = img1(i, j, 2);
					int r2 = img2(i, j, 0);
					int g2 = img2(i, j, 1);
					int b2 = img2(i, j, 2);
					img2(i, j, 0) = (r1 + r2) / 2;
					img2(i, j, 1) = (g1 + g2) / 2;
					img2(i, j, 2) = (b1 + b2) / 2;
		}
	}
}
	int main() {
        Image img1("photo1.jpg");
        Image img2("photo2.jpg");
		imageMerge(img1, img2);
		img2.saveImage("Merged.jpg");
	}
