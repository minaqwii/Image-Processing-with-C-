#include <iostream>
#include <iomanip>
using namespace std;

class Image {
private:
    int pixels[5][5];

public:
    Image(const int data[5][5]);

    int getPixel(int i, int j) const;
    void setPixel(int i, int j, int value);
    void display() const;
};

Image::Image(const int data[5][5]) {
	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 5; j++) {
			pixels[i][j] = data[i][j];
		}
	}
}

int Image::getPixel(int i, int j) const {
	return pixels[i][j];
}

void Image::setPixel(int i, int j, int value) {
	pixels [i][j] = value;
}

void Image::display() const {
	for(int i = 0; i < 5; i++) {
		for (int j = 0; j < 5; j ++) {
			cout << setw(4) << pixels[i][j];
		}
		cout << endl;
	}
}

class ImageFilter {
public:
    virtual void apply(Image& image) const = 0;

    virtual ~ImageFilter() {}
};

class BrightnessFilter : public ImageFilter {
private: 
    int amount;

public: 
    BrightnessFilter (int amount) {
			this->amount = amount;
		}

    void apply(Image& image) const override {
			for (int i = 0; i < 5; i++) {
				for (int j = 0; j < 5; j++) {
					int newValue = image.getPixel(i,j) + amount;

					if (newValue > 255) {
						newValue = 255;
					}

					image.setPixel(i, j, newValue);
				}
			}
		}
};

class BlurFilter : public ImageFilter {
public: 
    void apply(Image& image) const override {
			int original[5][5];

			for (int i = 0; i < 5; i++) {
				for (int j = 0; j < 5; j++) {
					original[i][j] = image.getPixel(i,j);
				}
			}

			for (int i = 1; i < 4; i++) {
				for (int j = 1; j < 4; j++) {
					int sum = 0;

					for (int x = i - 1; x <= i + 1; x++) {
						for (int y = j - 1; y <= j + 1; y++) {
							sum += original[x][y];
						}
					}

					int average = sum / 9;
					image.setPixel(i, j, average);
				}
			}
 		}
};

int main() {
    const int data[5][5] = {
        { 10,  10,  10,  10, 10},
        { 10,  20,  20,  20, 10},
        { 10,  20, 240,  20, 10},
        { 10,  20,  20,  20, 10},
        { 10,  10,  10,  10, 10}
    };

    Image image(data);

    cout << "Original Image:" << endl;
    image.display();
    cout << endl;

    cout << "Select a filter:" << endl;
    cout << "1. Brightness" << endl;
    cout << "2. Blur" << endl;
    cout << "Choice: ";

    int choice;
    cin >> choice;

    ImageFilter* filter = nullptr;

    if (choice == 1) {
        filter = new BrightnessFilter(40);
    }
    else if (choice == 2) {
        filter = new BlurFilter();
    }
    else {
        cout << "Invalid filter choice." << endl;
        return 0;
    }

    filter->apply(image);

    cout << endl << "Processed Image:" << endl;
    image.display();

    delete filter;

    return 0;
}
