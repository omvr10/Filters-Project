#include <iostream>
#include "Image_Class.h"

using namespace std;

void imageflip1(Image& img) {
	for (int j = 0; j < img.height; j++) {
		for (int i = 0; i < img.width / 2; i++) {
			for (int k = 0; k < 3; k++) {
				swap(img(i, j, k), img(img.width-1-i, j, k));
			}
		}
	}
}
void imageflip2(Image& img) {
	for (int i = 0;i < img.width; i++) {
		for (int j = 0;j < img.height / 2; j++) {
			for (int k = 0;k < 3; k++) {
				swap(img(i, j, k), img(i, img.height - 1 - j, k));
			}
		}
	}
}
void imagegrayscale(Image& img) {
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
void menu() {
	cout << "----------------------------\n";
	cout << "    Image Filter Program    \n";
	cout << "----------------------------\n";
	cout << "Image Grayscale = 1\n";
	cout << "Image Flip = 2\n";
	cout << "Please choose a filter (1-16)\n";
}

int main() {
	menu();
	int choice;
	cin >> choice;
	Image img("photo.jpg");
	switch (choice) {
	  case 1:
		imagegrayscale(img);
		break;
	  case 2: {
		cout << "Choose flip direction\n";
		cout << "Horizontally = 1 | Vertically = 2\n";
		int direction;
		cin >> direction;
		if (direction == 1)
			imageflip1(img);
		else
			imageflip2(img);
		break;
	  }
	}
	img.saveImage("photofilter.jpg");
}