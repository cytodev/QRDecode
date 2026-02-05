#include <opencv2/opencv.hpp>
#include <iostream>

int main(int argc, char *argv[]) {
    if(argc < 2) {
        std::cerr << "Usage: qrdecode <image>\n";

        return 1;
    }

    cv::Mat img = cv::imread(argv[1]);

    if(img.empty()) {
        std::cerr << "Error: could not load image\n";

        return 1;
    }

    cv::QRCodeDetector detector;

    bool found_any = false;

    try {
        // Try single QR code detection first
        std::string decoded_text;
        std::vector<cv::Point2f> points;

        decoded_text = detector.detectAndDecode(img, points);

        if(!decoded_text.empty()) {
            std::cout << decoded_text << "\n";

            found_any = true;
        }

        // Try multi detection - use different overload to avoid segfault
        std::vector<std::string> decoded_texts;

        // This version should be more stable
        if(detector.detectMulti(img, points)) {
            decoded_texts.clear();

            for(size_t i = 0; i < points.size(); i += 4) {
                if(i + 3 < points.size()) {
                    std::vector<cv::Point2f> qr_points(points.begin() + i, points.begin() + i + 4);

                    cv::Mat straight_qrcode;

                    std::string text = detector.decode(img, qr_points, straight_qrcode);

                    if(!text.empty() && text != decoded_text) {
                        std::cout << text << "\n";

                        found_any = true;
                    }
                }
            }
        }
    } catch(const cv::Exception &e) {
        std::cerr << "OpenCV error: " << e.what() << "\n";

        return 1;
    } catch(const std::exception &e) {
        std::cerr << "Error: " << e.what() << "\n";

        return 1;
    }

    if(!found_any) {
        std::cerr << "Error: no QR code found in image\n";

        return 1;
    }

    return 0;
}
