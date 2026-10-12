//====================================================================================
//====================================== Part 2 ========================================
// Omar Mohamed Hassanien Abdelmaksod: 20250433 |||| Filters: 1,5,9,13. + Menu
// Marcos Safwat Zaki : 20250619  |||| Filters: 2,6,10,14.
// Hady Osama Ahmed Eid : 20250719 |||| Filters: 3,7,11,15.
// Mohamed Wael Mounir Gouda : 20251360 |||| Filters: 4,8,12,16.
//section: S32
//===================================================================================
//===================================================================================
#include <iostream>
#include "Image_Class.h"
#include <string>
#include <algorithm>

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
                double lightened_img = img(i, j, k) + (img(i, j, k) * lightning_percentage / 100.0);
                if (lightened_img > 255) {
                    img(i, j, k) = 255;
                }
                else {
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
                double darkened_img = img(i, j, k) - (img(i, j, k) * darkening_percentage / 100.0);
                img(i, j, k) = darkened_img;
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
            int avg = 0;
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

void ResizeImage(Image& img, int newWidth, int newHeight) {
    Image resizedImg(newWidth, newHeight);

    double scaleI = (double)img.width / newWidth;
    double scaleJ = (double)img.height / newHeight;

    for (int i = 0; i < newWidth; ++i) {
        for (int j = 0; j < newHeight; ++j) {
            int origI = i * scaleI;
            int origJ = j * scaleJ;

            for (int k = 0; k < img.channels; ++k) {
                resizedImg(i, j, k) = img(origI, origJ, k);
            }
        }
    }

    img = resizedImg;
}
Image DenDenMushi(Image& img) {
    for (int i = 0; i < img.height; i++) {
        if (i % 2 == 0) {
            for (int j = 0; j < img.width; j++) {
                for (int k = 0; k < 3; k++) {
                    img(j, i, k) *= 0.3;
                }

            }
        }
    }
  return img;
}

int imageFrame = 15;

void Simple_Frame(Image& img) {
    for (int i = 0; i < img.width; ++i) {
        for (int j = 0; j < img.height; ++j) {
            if (i < imageFrame || i >= img.width - imageFrame || j < imageFrame || j >= img.height - imageFrame) {
                img(i, j, 0) = 255;
                img(i, j, 1) = 255;
                img(i, j, 2) = 255;
            }
        }
    }
}

void Pattern_Frame(Image& img) {
    for (int i = 0; i < img.width; ++i) {
        for (int j = 0; j < img.height; ++j) {
            if (i < imageFrame || i >= img.width - imageFrame || j < imageFrame || j >= img.height - imageFrame) {
                if ((i / 8 + j / 8) % 2 == 0) {
                    img(i, j, 0) = 0;
                    img(i, j, 1) = 0;
                    img(i, j, 2) = 0;
                }
                else {
                    img(i, j, 0) = 255;
                    img(i, j, 1) = 255;
                    img(i, j, 2) = 255;
                }
            }
        }
    }
}

Image RotateImage90deg(Image& img) {
    Image rotated(img.height, img.width);
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            for (int k = 0; k < img.channels; k++) {
                rotated(img.height - 1 - j, i, k) = img(i, j, k);
            }
        }
    }
    return rotated;
}

Image RotateImage180deg(Image& img) {
    Image rotated(img.width, img.height);
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            for (int k = 0; k < img.channels; k++) {
                rotated(img.width - 1 - i, img.height - 1 - j, k) = img(i, j, k);
            }
        }
    }
    return rotated;
}

Image RotateImage270deg(Image& img) {
    Image rotated(img.height, img.width);
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            for (int k = 0; k < img.channels; k++) {
                rotated(j, img.width - 1 - i, k) = img(i, j, k);
            }
        }
    }
    return rotated;
}
void BetterImage(Image& img) {
	for (int i = 0; i < img.width; i++) {
		for (int j = 0; j < img.height; j++) {
		   int r = img (i,j,0)+20;
		   int g = img (i,j,1)+20;
		   int b = img (i,j,2)+20;
	       r*=1.2;
	       g*=1.1;
	       b*=0.9;
	       img(i,j,0)=std::clamp(r , 0 , 255);
	       img(i,j,1)=std::clamp(g , 0 , 255);
	       img(i,j,2)=std::clamp(b , 0 , 255);
		}
	}
}
void BlurImage(Image& img, int radius) {
    Image result = img;

    for (int i = 0; i < img.height; ++i) {
        for (int j = 0; j < img.width; ++j) {
            long long sumR = 0,sumG = 0,sumB = 0;
            int count = 0;

            for ( int deltaI = -radius; deltaI <= radius; ++deltaI) {
                for ( int deltaJ = -radius; deltaJ <= radius; ++deltaJ) {
                    int newI = i + deltaI;
                    int newJ = j + deltaJ;

                    if ( newI >= 0 && newI < img.height && newJ >= 0 && newJ < img.width ) {
                        sumR += img.getPixel(newJ, newI,0);
                        sumG += img.getPixel(newJ, newI,1);
                        sumB += img.getPixel(newJ, newI,2);
                        count++;
                    }
                }
            }
            result.setPixel(j, i , 0, sumR / count );
            result.setPixel(j, i , 1, sumG / count );
            result.setPixel(j, i , 2, sumB / count );
        }
    }
    img = result;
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
void purple_filter(Image& img) {
    for (int i=0; i<img.width; i++) {
        for (int j=0; j<img.height; j++) {
            int red   = img(i, j, 0);
            int green = img(i, j, 1);
            int blue  = img(i, j, 2);

            int new_Red=min(255,(int)(red*1.1));
            int new_Green=(int)(green*0.7);
            int new_Blue=min(255,(int)(blue*1.4));
            img(i, j, 0) = new_Red;
            img(i, j, 1) = new_Green;
            img(i, j, 2) = new_Blue;
        }
    }
}
void cut_image(Image& img) {
    int x , y, w, h;
    cout<<"Enter the starting point (x y) separated by space: ";
    cin>>x>>y;
    cout<<"Enter the width and height (w h) separated by space: ";
    cin>>w>>h;
    while (x < 0 || y < 0 || w <= 0 || h <= 0 || (x + w) > img.width || (y + h) > img.height) {
        cout<<"invalid dimensions";
        cout << "Please re-enter starting point (x y): ";
        cin >> x >> y;
        cout<<"image size is:" <<img.width << "x" << img.height << endl;
        cout << "Please re-enter width and height (w h): ";
        cin >> w >> h;

    }
    Image cropped_image(w,h);
    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            for (int k = 0; k < 3; k++) {
                cropped_image(i, j, k) = img( x+i, y + j, k);
            }
        }
    }
    img = cropped_image;
}


void InfraredImage (Image& img) {
    for (int i = 0; i < img.height; ++i) {
        for (int j = 0; j < img.width; ++j) {

            int colorR = img.getPixel(j,i,0);
            int colorG = img.getPixel(j,i,1);
            int colorB = img.getPixel(j,i,2);

            int avg = ( colorR + colorG + colorB ) / 3;

            img.setPixel(j,i,0,255);

            img.setPixel(j,i,1,255 - avg);
            img.setPixel(j,i,2,255 - avg);
        }
    }
}

void save_image(Image& img, const string& filename) {
    img.saveImage(filename);
}
void imageMerge(Image& img, Image& img2) {
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            int r1 = img(i, j, 0);
            int g1 = img(i, j, 1);
            int b1 = img(i, j, 2);
            int r2 = img2(i, j, 0);
            int g2 = img2(i, j, 1);
            int b2 = img2(i, j, 2);
            img(i, j, 0) = (r1 + r2) / 2;
            img(i, j, 1) = (g1 + g2) / 2;
            img(i, j, 2) = (b1 + b2) / 2;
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
    Image img2;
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
            cout << "Do you want to save the current image before loading a new one?\n";
            cout << "1- Yes\n";
            cout << "2- No\n";
            cout << "Enter your choice: ";
            int saveChoice;
            cin >> saveChoice;
            cin.ignore();

            if (saveChoice == 1) {
                cout << "Do you want to save on the same file or change the file name?\n";
                cout << "1- Same file (overwrite)\n";
                cout << "2- New file\n";
                cout << "Enter your choice: ";
                int choice2;
                cin >> choice2;
                cin.ignore();

                if (choice2 == 1) {
                    save_image(img, imagename);
                    cout << "Image saved successfully\n";
                }
                else {
                    while (true) {
                        cout << "Enter new file name (with extension): ";
                        string filteredimgName;
                        getline(cin, filteredimgName);
                        try {
                            save_image(img, filteredimgName);
                            cout << "Image saved successfully\n";
                            break;
                        }
                        catch (...) {
                            cout << "Invalid Format , Try Again\n";
                        }
                    }
                }
            }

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
            cout << "2 - Black and White Filter\n";
            cout << "3 - Inverter Filter\n";
            cout << "4 - Frame Filter\n";
            cout << "5 - Flip Filter\n";
            cout << "6 - Rotate Filter\n";
            cout << "7 - Brightness Filter\n";
            cout << "8 - Resize Filter\n";
            cout << "9 - Merge Filter\n";
            cout << "10 - Detect Image Edges Filter\n";
            cout << "11 - Crop Image Filter\n";
            cout << "12 - Blur Filter\n";
            cout << "13 - LandofWano Filter\n";
            cout << "14 - Den Den Mushi Filter\n";
            cout << "15 - Purple Filter\n";
            cout << "16 - Infrared Image Filter\n";
            int filternum;
            cin >> filternum;

            switch (filternum) {
              case 1: {
                imagegrayscale(img);
                cout << "Filter applied successfully\n";
                break;
              }

              case 2: {
                black_white(img);
                cout << "Filter applied successfully\n";
                break;
              }

              case 3: {
                inverted_filter(img);
                cout << "Filter applied successfully\n";
                break;
              }

              case 4: {
                cout << "Choose the Frame Type ( s for Simple,p for Pattern)" << endl;
                char frameChoice;
                cin >> frameChoice;

                if (frameChoice == 's') {
                    Simple_Frame(img);
                    cout << "Filter applied successfully\n";
                }
                else if (frameChoice == 'p') {
                    Pattern_Frame(img);
                    cout << "Filter applied successfully\n";
                }
                else {
                    cout << "Invalid Choice" << endl;
                }
                break;
              }

              case 5: {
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

              case 6: {
                cout << "1->rotate 90deg" << "\n" << "2->rotate 180deg" << "\n" << "3->rotate 270deg" << "\n";
                int rotateChoice;
                cin >> rotateChoice;

                if (rotateChoice == 1) {
                    img = RotateImage90deg(img);
                    cout << "Filter applied successfully\n";
                }
                else if (rotateChoice == 2) {
                    img = RotateImage180deg(img);
                    cout << "Filter applied successfully\n";
                }
                else if (rotateChoice == 3) {
                    img = RotateImage270deg(img);
                    cout << "Filter applied successfully\n";
                }
                else {
                    cout << "Invalid Choice" << endl;
                }
                break;
              }

              case 7: {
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

              case 8: {
                int choice3;
                int newWidth = 0, newHeight = 0;

                cout << "1. Enter new Dimensions (Width x Height)\n";
                cout << "2. Enter Scaling Ratio percentage\n";
                cout << "Choice: ";
                cin >> choice3;

                if (choice3 == 1) {
                    cout << "Enter new Width and Height: ";
                    cin >> newWidth >> newHeight;
                }
                else if (choice3 == 2) {
                    double ratio;
                    cout << "Enter scale ratio (e.g. 50 for half size, 200 for double size): ";
                    cin >> ratio;
                    newWidth = img.width * (ratio / 100.0);
                    newHeight = img.height * (ratio / 100.0);
                }
                else {
                    cout << "Invalid Choice!\n";
                    break;
                }

                if (newWidth <= 0 || newHeight <= 0) {
                    cout << "Invalid dimensions!\n";
                    break;
                }

                ResizeImage(img, newWidth, newHeight);
                cout << "Filter applied successfully\n";
                break;
              }

              case 9: {
                cin.ignore();
                cout << "Enter the two images you want to merge\n";
                string name1, name2;

                while (true) {
                    cout << "Enter the first image name\n";
                    getline(cin, name1);
                    try {
                        img.loadNewImage(name1);
                        cout << "Image one loaded successfully\n";
                        break;
                    }
                    catch (...) {
                        cout << "Image not found or invalid format , Try Again\n";
                    }
                }
                while (true) {
                    cout << "Enter the second image name\n";
                    getline(cin, name2);
                    try {
                        img2.loadNewImage(name2);
                        cout << "Image two loaded successfully\n";
                        break;
                    }
                    catch (...) {
                        cout << "Image not found or invalid format , Try Again\n";
                    }
                }

                if (img2.width != img.width || img2.height != img.height) {
                    ResizeImage(img2, img.width, img.height);
                }
                imageMerge(img, img2);
                imagename = name1;

                cout << "Filter applied successfully\n";
                break;
              }
              case 13 : {
              BetterImage(img);
              cout << "Filterr applied successfully\n";
              break;
              }
              case 12 : {
              int blurDegree ;
              cout << "Enter blur degree (3 for low,6 for medium,9 for high)\n";
              cin >> blurDegree;
              BlurImage(img, blurDegree);
              cout << "Filter applied successfully\n";
              break;
              }
              case 16 : {
              InfraredImage(img);
              cout << "Filter applied successfully\n";
              break;
              }
              case 14 : {
              DenDenMushi(img);
               cout << "Filter applied successfully\n";
               break;
               }
               case 10 : {
               black_white(img);
	           img = DetectImageEdges(img);
               cout << "Filter applied successfully\n";
               break;
               }
               case 15 : {
               purple_filter(img);
               cout << "Filter applied successfully\n";
               break;
               }
               case 11 : {
               cut_image(img);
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
                save_image(img, imagename);
                cout << "Image saved successfully\n";
            }
            else {
                while (true) {
                    cout << "Enter new file name (with extension): ";
                    string filteredimgName;
                    getline(cin, filteredimgName);
                    try {
                        save_image(img, filteredimgName);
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

        case 4: {
            cout << "Do you want to save the image before exiting?\n";
            cout << "1- Yes\n";
            cout << "2- No\n";
            cout << "Enter your choice: ";
            int exitSaveChoice;
            cin >> exitSaveChoice;
            cin.ignore();
            if (exitSaveChoice == 1) {
                cout << "Do you want to save on the same file or change the file name?\n";
                cout << "1- Same file (overwrite)\n";
                cout << "2- New file\n";
                cout << "Enter your choice: ";
                int choice2;
                cin >> choice2;
                cin.ignore();
                if (choice2 == 1) {
                    save_image(img, imagename);
                    cout << "Image saved successfully\n";
                }
                else {
                    while (true) {
                        cout << "Enter new file name (with extension): ";
                        string filtered_img_name;
                        getline(cin, filtered_img_name);
                        try {
                            save_image(img, filtered_img_name);
                            cout << "Image saved successfully\n";
                            break;
                        }
                        catch (...) {
                            cout << "Invalid Format, Try Again\n";
                        }
                    }
                }
            }
            cout << "Goodbye\n";
            return 0;
        }
        }
    }
}