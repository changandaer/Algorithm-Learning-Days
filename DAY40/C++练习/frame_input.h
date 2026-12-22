// 沿用 DAY39 的图像类型和接口，今天不用改声明。
#pragma once
#include<vector>

struct Image{
    int width;
    int height;
    std::vector<int> pixels;
};

class ImageSplitter{
    private:
        int num_views;
    public:
        ImageSplitter(int parts);

        int view_count() const;
        std::vector<Image> split(const Image& source) const;

};

Image crop_colum(const Image& source, int start_col, int col_width);

std::vector<Image> split_views(const Image& source, int num_views);
std::vector<Image> split_views(const Image& source);