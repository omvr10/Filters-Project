#include <iostream>
#include "Image_Class.h"
using namespace std;
void inverted_filter(Image& img) {
    for (int i = 0 ; i<img.width ; i++) {
        for (int j = 0 ; j<img.height ; j++) {
            for ( int k = 0 ; k<3 ; k++) {
                img(i,j,k) = 255-img(i,j,k);
            }
        }
    }
}
int main() {
Image img("mario.jpg");
    inverted_filter(img);
    img.saveImage("photo_filter.jpg");
    cout << "Saved filter" << endl;
    return 0;
}
