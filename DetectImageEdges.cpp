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
					img(i, j, k) = 255;
				}
				else {
					img(i, j, k) = 0;
				}
			}
		}
	}
	return img;
}
Image DetectImageEdges(Image& img){
    Image DetectedImage(img.width,img.height);
    for(int i = 0; i < img.width; i++){
        for(int j = 0; j < img.height; j++){
            for(int k = 0; k < img.channels; k++){
                DetectedImage(i,j,k)=255;
            }
        }
    }
    for(int i = 0; i < img.width-1; i++){
        for (int j = 0; j < img.height-1; j++){
            for (int k = 0; k < img.channels; k++){
                if(img(i,j,k)!=img(i+1,j,k)){
                    DetectedImage(i,j,k) = 0;
                }
                else if(img(i,j,k)!=img(i,j+1,k)){
                    DetectedImage(i,j,k) = 0;
                }
            }
        }
    }
    return DetectedImage;
}
int main() {
	Image img("photographer.bmp");
	BlackWhite(img);
	Image DetectedImageEdges = DetectImageEdges(img);
    DetectedImageEdges.saveImage("photographer_DetectImageEdges.bmp");
}
