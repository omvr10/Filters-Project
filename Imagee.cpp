#include <iostream>
#include "Image_Class.h"

using namespace std;

void imagefilter(Image& img) {
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            int r = img(i, j, 0);
            int g = img(i, j, 1);
            int b = img(i, j, 2);
            int avg = (r + g + b) / 3;
            img(i, j, 0) = avg;
            img(i, j, 1) = avg;
            img(i, j, 2) = avg;

        }
    }
}


int main() {
    Image img("photo.jpg");
    imagefilter(img);
    img.saveImage("photofilter.jpg");
    return 0;
}