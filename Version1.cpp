#include <iostream>
#include "Image_Class.h"

using namespace std;

void imageflip1(Image& img) {
	for (int j = 0; j < img.height; j++) {
		for (int i = 0; i < img.width / 2; i++) {
			for (int k = 0; k < 3; k++) {
				swap(img(i, j, k), img(img.width - 1 - i, j, k));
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
void lighten_image(Image& img) {
	double lightning_percentage;
	cout << "enter lightning percentage: ";
	cin >> lightning_percentage;
	for (int i = 0; i < img.width; i++) {
		for (int j = 0; j < img.height; j++) {
			for (int k = 0; k < 3; k++) {
				double lightened_image = img(i, j, k) + img(i, j, k) * lightning_percentage / 100.0;
				img(i, j, k) = lightened_image;
				if (lightened_image > 255)
					img(i, j, k) = 255;
				else
					img(i, j, k) = lightened_image;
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
				img(i, j, k) -= img(i, j, k) * darkening_percentage / 100.0;
			}
		}
	}
}
void inverted_filter(Image& img) {
	for (int i = 0; i < img.width; i++) {
		for (int j = 0; j < img.height; j++) {
			for (int k = 0; k < 3; k++) {
				img(i, j, k) = 255 - img(i, j, k);
			}
		}
	}
}
void black_white(Image& img) {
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
}

void menu() {
	cout << "----------------------------\n";
	cout << "    Image Filter Program    \n";
	cout << "----------------------------\n";
	cout << "Image Grayscale = 1\n";
	cout << "Image Flip = 2\n";
	cout << "Image Brightness=3\n";
	cout << "Image Inverter = 4\n";
	cout << "Image B&W = 5\n";
	cout << "Please choose a filter (1-5)\n";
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
	case 3: {
		cout << "Choose if u like to lighten or darken the image\n";
		cout << "Brighten = 1 | Darken = 2\n";
		int level;
		cin >> level;
		if (level == 1)
			lighten_image(img);
		else
			darken_image(img);
		break;
	}
	case 4:
		inverted_filter(img);
		break;
	case 5:
		black_white(img);
		break;
		
	}
	img.saveImage("photofilter.jpg");
}
