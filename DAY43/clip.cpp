// 复用修正后的 DAY42 片段判断，用 continue 跳过无效片段，统计全部可查询片段。
#include<iostream>
#include<string>
#include<vector>

struct Clip{
    int from_ms;
    int to_ms;
    std::string text;
};

Clip make_clip(int t0, int t1, std::string text){
    return {t0 * 10, t1 * 10, text};
}

bool can_search(const Clip& clip){
    return clip.from_ms <= clip.to_ms && !clip.text.empty();

}

int count_searchable(const std::vector<Clip>& clips){

    int total = 0;
    for(const Clip& clip : clips){
        if(!can_search(clip)){
            continue;
        }
        total += 1;
        std::cout << clip.text + "能查询" << '\n';
        std::cout << "当前共有" << total << "项能查询" << '\n';
        
    }
    return total;
}

int main(){

    Clip A = make_clip(120,235,"预约去哪办");
    Clip B = make_clip(10,9,"时间倒置");
    Clip C = make_clip(0,6001,"周末也能办吗");
    std::vector<Clip> clips = {A,B,C};

    int total_searchable = count_searchable(clips);

    std::cout << total_searchable << '\n';

    return 0;
}