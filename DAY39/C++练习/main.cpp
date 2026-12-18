// 验证普通函数后，用 4 块、2 块、0 块三个对象处理输入，检查尺寸、像素和配置保持。
#include "frame_input.h"
#include<cassert>
#include<iostream>

int main(){

   Image source{8,2,{10,11,20,21,30,31,40,41,
                     12,13,22,23,32,33,42,43}};

   ImageSplitter four(4);
   ImageSplitter two(2);

   std::vector<Image> four_image = four.split(source);
   std::vector<Image> two_image = two.split(source);
   
   std::cout << four_image.size() << ' ' << four.view_count() << '\n';
   std::cout << two_image.size() << ' ' << two.view_count() << '\n';


   for(int i=0;i<four.view_count();i++){
      const Image img = four_image[i];
      std::cout << img.width << '*' << img.height << "像素";
      for(int pixel : img.pixles){
         std::cout << pixel << ' ';
      }
      std::cout << '\n';
   }

   for(int i=0;i<two.view_count();i++){
      const Image img = two_image[i];
      std::cout << img.width << '*' << img.height << "像素";
      for(int pixel : img.pixles){
         std::cout << pixel << ' ';
      }
      std::cout << '\n';
   }
}