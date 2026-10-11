#include <iostream>
#include "Image_Class.h"
#include <string>
using namespace std;
void cut_image(Image& img) {
    int x , y, w, h;
    cout<<"Enter the starting point (x y) separated by space: "<<endl;
    cin>>x>>y;
    cout<<"Enter the width and height (w h) separated by space: "<<endl;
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
    cout << "Enter new file name (with extension): ";
    string filtered_img_Name;
    cin.ignore();
    getline(cin, filtered_img_Name);

    cropped_image.saveImage(filtered_img_Name);
    cout << "Successfully saved to " << filtered_img_Name << endl;
}
int main() {
    string filename;
    cout << "Enter the image name that you want to crop: " <<endl;
    cin >> filename;
    Image img(filename);
    cut_image(img);
    return 0;
}