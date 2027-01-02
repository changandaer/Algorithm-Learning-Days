// 从一批时长刻度里找第一段符合预览条件的原下标，在调用处显示结果并保留换例。
#include<iostream>
#include<vector>
#include<cstddef>

 bool over_one_second(int total_ms){
    return total_ms > 1000;
 }

 int first_preview_index(const std::vector<int>& duration_ticks){
    int found_index = -1;
    for(int i=0; i<duration_ticks.size(); i++){
        int duration_ms = duration_ticks[i] * 10;
        if(over_one_second(duration_ms) && duration_ms <= 2000){
            found_index = i;
            break;
        }
    }
    return found_index;
 }

 int main(){

    std::vector<int> duration_ticks = {0, 100, 201, 101, 150};
    int index = first_preview_index(duration_ticks);
    std::cout << index << ' ' << duration_ticks[index] / 100.0 << '\n';

    return 0;
 }