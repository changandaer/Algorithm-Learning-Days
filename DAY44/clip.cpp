// 按顺序累计最先合格的若干段时长，达到条数上限就停。仅在调用处显示结果。
#include<iostream>
#include<string>
#include<vector>

struct Clip{
    int from_ms;
    int to_ms;
    std::string text;
};

Clip make_clip(int t0, int t1, std::string text){
    return {t0 * 10,t1 * 10,text};
}

bool can_search(const Clip& clip){
    return clip.from_ms <= clip.to_ms && !clip.text.empty();
}

int first_duration_ms(const std::vector<Clip>& clips, int limit){
    int total = 0;

    if(limit <= 0){
        return total;
    }
    
    for(const Clip& clip : clips){
        if(! can_search(clip)){
            continue;
        }
        total += clip.to_ms - clip.from_ms;
        limit -= 1;
        if(limit == 0){
            break;
        }
    }
    return total;
}

int main(){

    Clip A = make_clip(120,235,"预约去哪办");
    Clip B = make_clip(10,9,"时间倒置");
    Clip C = make_clip(0,6001,"周末也能办吗");
    Clip D = make_clip(1,4,"在几楼");
    std::vector<Clip> clips = {A,B,C,D};

    int results = first_duration_ms(clips,2);
    std::cout << results << '\n';

    return 0;
}