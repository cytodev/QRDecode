#include "decoder.hpp"

#include <iostream>
#include <opencv2/opencv.hpp>

int main(int argc, char *argv[]) {
    if(argc < 2) {
        std::cerr << "Usage: qrdecode <image>\n";

        return 1;
    }

    try {
        std::cout << Decoder::decode_from_file(argv[1]) << "\n";
    } catch(const cv::Exception &e) {
        std::cerr << "OpenCV error: " << e.what() << "\n";

        return 1;
    } catch(const std::exception &e) {
        std::cerr << "Error: " << e.what() << "\n";

        return 1;
    }

    return 0;
}
