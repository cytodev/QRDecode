#include "decoder.hpp"

#include <zbar.h>
#include <opencv2/opencv.hpp>

namespace Decoder {
    std::string decode_from_file(const std::string& image_path) {
        cv::Mat image = cv::imread(image_path);

        if(image.empty())
            throw std::runtime_error("Could not load image");

        cv::Mat gray;

        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);

        zbar::ImageScanner scanner;

        scanner.set_config(zbar::ZBAR_NONE, zbar::ZBAR_CFG_ENABLE, 1);

        zbar::Image zbar_image(gray.cols, gray.rows, "Y800", gray.data, gray.cols * gray.rows);

        int n = scanner.scan(zbar_image);

        std::string result;

        if(n > 0) {
            for(zbar::Image::SymbolIterator symbol = zbar_image.symbol_begin(); symbol != zbar_image.symbol_end(); ++symbol) {
                if(!result.empty())
                    result += "\n---\n";

                result += symbol->get_data();
            }
        } else {
            result = "No QR code found in image";
        }

        return result;
    }

}
