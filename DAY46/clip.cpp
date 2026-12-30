// 用普通数组和向量组织一批毫秒数，保留严格超过一秒的原下标。入口保留四组调用。

#include<iostream>
#include<vector>
#include<cstddef>

bool over_one_second(int total_ms){
    return total_ms > 1000;
}


std::vector<std::size_t> long_indices(const std::vector<int>& duration_ms){

    std::vector<std::size_t> index;
    for(std::size_t i = 0; i < duration_ms.size(); ++i){
        if(over_one_second(duration_ms[i])){
            index.push_back(i);
        }
    }
    return index;
}

int main(){

    int batch[] = {61160, 999, 1000, 1001, 0};
    std::vector<int> values;

    for(const int& i : batch){
        values.push_back(i);
    }

    std::vector<std::size_t> index = long_indices(values);

    std::cout << index.size() << ' ';

    for(const std::size_t& i : index){
        std::cout << i << ' ';
    }

    std::cout << '\n';

    return 0;
}