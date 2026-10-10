#include "Image_Class.h"
using namespace std;
Image BlackWhite(Image& img){
for (int i = 0;i < img.width;i++) {
		for (int j = 0;j < img.height;j++) {
			pixel avg = 0;
			for (int k = 0; k < img.channels; k++) {
				avg += img(i, j, k);
			}
			avg /= img.channels;

			for (int k = 0; k < img.channels; k++) {

				if (avg >= 128) {
					img(i, j, k) = 0;
				}
				else {
					img(i, j, k) = 255;
				}
			}
		}
	}
}
int main() {
	Image img("building.jpg");
	Image BlackWhiteimg = BlackWhite(img);
	 BlackWhiteimg.saveImage("building_blackwhite.jpg");
}
