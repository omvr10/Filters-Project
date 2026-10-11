#include <iostream>
#include "Image_Class.h"
#include <string>
using namespace std;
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
    cout << "Enter new file name (with extension): ";
    string filtered_img_Name;
    cin.ignore();
    getline(cin, filtered_img_Name);

    img.saveImage(filtered_img_Name);
    cout << "Successfully saved to " << filtered_img_Name << endl;
}

    int main() {
        string filename;
        cout << "Enter original image file name: ";
        cin >> filename;
        Image img(filename);
        purple_filter(img);
        return 0;
    }
