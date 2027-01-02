// 每批保留第一段符合时长要求的原下标，没找到也留位，在入口同时保留三组调用。
#include<iostream>
#include<vector>
#include<cstddef>

bool over_one_second(int total_ms){
    return total_ms > 1000 && total_ms <= 2000;
}

std::vector<int> first_long_indices(const std::vector<std::vector<int>>& batches){
    std::vector<int> indices;
    for(const std::vector<int>& batch : batches){

        int found_index = -1;
        for(int i=0; i<batch.size(); i++){
    
            if(over_one_second(batch[i])){
                found_index = i;
                break;
            }    
        }
        indices.push_back(found_index);
    }
    return indices;
}

int main(){

    std::vector<std::vector<int>> batches = {{0, 1000, 61160}, {999, 1001, 1800}};
    std::vector<int> results = first_long_indices(batches);

    for(const int& i : results){
        std::cout << i << ' ';
    }

    std::cout << '\n';
    

    return 0;
}