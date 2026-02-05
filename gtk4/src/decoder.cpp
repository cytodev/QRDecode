#include "decoder.hpp"

#include <zbar.h>
#include <opencv2/opencv.hpp>

using namespace zbar;

namespace Decoder {
    std::string decode_from_file(const std::string& image_path) {
        cv::Mat image = cv::imread(image_path);

        if(image.empty())
            return "Error: Could not load image";
        
        cv::Mat gray;

        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
        
        ImageScanner scanner;

        scanner.set_config(ZBAR_NONE, ZBAR_CFG_ENABLE, 1);
        
        Image zbar_image(gray.cols, gray.rows, "Y800", gray.data, gray.cols * gray.rows);
        
        int n = scanner.scan(zbar_image);
        
        std::string result;

        if(n > 0) {
            for(Image::SymbolIterator symbol = zbar_image.symbol_begin(); symbol != zbar_image.symbol_end(); ++symbol) {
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
