#include <iostream>
#include <string>
#include "Image_Class.h"
using namespace std;

void lighten_image(Image& img) {
    double lightning_percentage;
    cout << "enter lightning percentage: ";
    cin >> lightning_percentage;
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            for (int k = 0; k < 3; k++) {
                double lightened_img = img(i, j, k) +( img( i , j , k ) * lightning_percentage / 100.0 );
                if (lightened_img > 255) {
                    img(i, j, k) = 255;
                } else {
                    img(i, j, k) = lightened_img;
                }


            }
        }
    }
}

void darken_image(Image& img) {
    double darkening_percentage;
    cout << "enter darkening percentage: ";
    cin >> darkening_percentage;
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            for (int k = 0; k < 3; k++) {
                double darkened_img = img(i , j, k) -( img(i , j , k ) *darkening_percentage / 100.0);
                img(i , j, k) = darkened_img;
            }
        }
    }
}