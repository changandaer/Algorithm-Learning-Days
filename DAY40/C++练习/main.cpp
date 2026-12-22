// 沿用 DAY39 的输入与两行打印，按课程换数据，只看实际返回张数和设置的块数。
# include "frame_input.h"
# include <cassert>
# include <iostream>

int main(){

    Image source = {8, 2, {10,11,20,21,30,31,40,41,
                           12,13,22,23,32,33,42,43}};

    ImageSplitter two(2);
    ImageSplitter four(3);

    std::vector<Image> two_image = two.split(source);
    std::vector<Image> four_image = four.split(source);

    std::cout << four_image.size() << ' ' << four.view_count() << '\n';
    std::cout << two_image.size() << ' ' << two.view_count() << '\n';

    return 0;
}