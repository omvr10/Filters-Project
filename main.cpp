#include <iostream>
#include "Image_Class.h"
#include <string>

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
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height / 2; j++) {
            for (int k = 0; k < 3; k++) {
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
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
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
    cout << " 1- Load a new image\n";
    cout << " 2- Apply a filter\n";
    cout << " 3- Save the image\n";
    cout << " 4- Exit\n";
}

int main() {
    Image img;
    string imagename;

    while (true) {
        cout << "Enter the image name\n";
        getline(cin, imagename);
        try {
            img.loadNewImage(imagename);
            cout << "Image loaded successfully\n";
            break;
        }
        catch (...) {
            cout << "Image not found or invalid format , Try Again\n";
        }
    }

    int choice;
    while (true) {
        menu();
        cout << "Enter your choice\n";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                while (true) {
                    cout << "Enter the image name\n";
                    getline(cin, imagename);
                    try {
                        img.loadNewImage(imagename);
                        cout << "Image loaded successfully\n";
                        break;
                    }
                    catch (...) {
                        cout << "Image not found or invalid format , Try Again\n";
                    }
                }
                break;
            }

            case 2: {
                cout << " Enter filter number\n ";
                cout << "1 - Grayscale Filter\n";
                cout << "2 - Flip Filter\n";
                cout << "3 - Brightness Filter\n";
                cout << "4 - Inverter Filter\n";
                cout << "5 - Black and White Filter\n";
                int filternum;
                cin >> filternum;

                switch (filternum) {
                    case 1: {
                        imagegrayscale(img);
                        cout << "Filter applied successfully\n";
                        break;
                    }

                    case 2: {
                        cout << "Choose flip direction\n";
                        cout << "Horizontally = 1 | Vertically = 2\n";
                        int direction;
                        cin >> direction;
                        if (direction == 1)
                            imageflip1(img);
                        else
                            imageflip2(img);

                        cout << "Filter applied successfully\n";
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
                        cout << "Filter applied successfully\n";
                        break;
                    }

                    case 4: {
                        inverted_filter(img);
                        cout << "Filter applied successfully\n";
                        break;
                    }

                    case 5: {
                        black_white(img);
                        cout << "Filter applied successfully\n";
                        break;
                    }
                }
                break;
            }

            case 3: {
                cout << "Do you want to save on the same file or change the file name?\n";
                cout << "1- Same file (overwrite)\n";
                cout << "2- New file\n";
                cout << "Enter your choice: ";
                int choice2;
                cin >> choice2;
                cin.ignore();
                if (choice2 == 1) {
                    img.saveImage(imagename);
                    cout << "Image saved successfully\n";
                }
                else {
                    while (true) {
                        cout << "Enter new file name (with extension): ";
                        string filteredimgName;
                        getline(cin, filteredimgName);
                        try {
                            img.saveImage(filteredimgName);
                            cout << "Image saved successfully\n";
                            break;
                        }
                        catch (...) {
                            cout << "Invalid Format , Try Again\n";
                        }
                    }
                }
                break;
            }

            case 4:
                cout << "Goodbye\n";
                return 0;
                break;
        }
    }
}