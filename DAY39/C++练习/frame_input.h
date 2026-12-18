// 复用 Image 与普通函数声明，补 ImageSplitter 的类定义和三个公开接口。
#pragma once
#include<vector>

struct Image{
    int width;
    int height;
    std::vector<int> pixles;
};

class ImageSplitter{
    private:
        int num_views;
    public:
        ImageSplitter(int parts);

        int view_count() const;
        
        std::vector<Image> split(const Image& source) const;
};

Image crop_colum(const Image& source, int start_col, int crop_width);

std::vector<Image> split_views(const Image& source, int num_views);

std::vector<Image> split_views(const Image& source);