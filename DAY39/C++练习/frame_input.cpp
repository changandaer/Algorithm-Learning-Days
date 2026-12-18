// 按 DAY38 错误链修好 split_views，再定义构造函数、配置查询和只读 split 方法。
#include"frame_input.h"

Image crop_colum(const Image& source, int start_col, int crop_width){

    Image result = {crop_width, source.height, {}};
    for(int i=0;i<source.height;i++){
        for(int j=0;j<crop_width;j++){
            const int image_index = i*source.width + start_col + j;
            result.pixles.push_back(source.pixles[image_index]);
        }
    }
    return result;
}

std::vector<Image> split_views(const Image& source, int num_views){
    if(num_views<=0 || source.width<=0 || source.height<=0 || source.width % num_views != 0){
        return {};
    }
    std::vector<Image> Image_views(num_views);
    for(int i=0;i<num_views;i++){
        const int start_col = i * (source.width / num_views);
        const int crop_width = source.width / num_views;
        Image_views[i] = crop_colum(source,start_col,crop_width);
    }
    return Image_views;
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

