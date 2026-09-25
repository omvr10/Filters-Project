#include <iostream>
#include "Image_Class.h"
#include <algorithm>

using namespace std;

void imagehorizontal(Image& img) {
	for (int i = 0; i < img.height; i++) {
		for (int j = 0; j < img.width / 2; j++) {
			for (int k = 0; k < 3;k++) {
				swap(img(j, i, k), img(img.width - 1 - j , i , k));
			}
		}
	}
}
void imagevertical(Image& img) {
	for (int i = 0; i < img.width; i++) {
		for (int j = 0; j < img.height / 2; j++) {
			for (int k = 0; k < 3;k++) {
				swap(img(i, j, k), img(i, img.height-1-j, k));
			}
		}
	}
}
int main() {
	char type;
	cout << "Enter the type of flip(Horizontal=H/Vertical=V):\n ";
	cin >> type;
	if (type=='H'){
		Image img("photo.jpg");
		imagehorizontal(img);
		img.saveImage("photofilter.jpg");
	}
	else {
		Image img("photo.jpg");
		imagevertical(img);
		img.saveImage("photofilter.jpg");
	}
}