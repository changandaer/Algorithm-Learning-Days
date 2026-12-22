// 复用 DAY39 的拆图实现，在切图之前核对尺寸范围和像素数量。
#include"frame_input.h"
#include <cstddef>

Image crop_colum(const Image& source, int start_col, int crop_width){

    Image result = {crop_width, source.height, {}};
    for(int i=0;i<source.height;i++){
        for(int j=0;j<crop_width;j++){
            const int colum_index = i * source.width + start_col + j;
            result.pixels.push_back(source.pixels[colum_index]);
        };
    };
    
    return result;

}

std::vector<Image> split_views(const Image& source, int num_views){

    const std::size_t seats = source.width * source.height;

    if(num_views <= 0 || source.width % num_views != 0 || source.width <= 0 || source.width > 4096 || source.height <= 0 || source.height > 4096 || source.pixels.size() != seats){
        return {};
    };

    std::vector<Image> views(num_views);
    // views.reserve(num_views);
    for(int i=0; i<num_views; i++){
        int start_col = i * (source.width / num_views);
        int crop_width = source.width / num_views;
        views[i] = crop_colum(source, start_col, crop_width);
    };

    return views;

}

std::vector<Image> split_views(const Image& source){
    return split_views(source,4);
}

ImageSplitter::ImageSplitter(int parts){
    num_views = parts;
}

int ImageSplitter::view_count() const{
    return num_views;
}

std::vector<Image> ImageSplitter::split(const Image& source) const{
    return split_views(source,num_views);
}