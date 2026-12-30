// 复用昨天的累计时长，分别求整秒、带小数的总秒数和严格超过一秒的判断。在入口保留五组调用。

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
    return clip.from_ms <= clip.to_ms && ! clip.text.empty();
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

int whole_seconds(int total_ms){
    return total_ms / 1000;
}

double total_seconds(int total_ms){
    return total_ms / 1000.0;

}

bool over_one_second(int total_ms){
    return total_ms > 1000;
}

int main(){

    Clip A = make_clip(120,235,"预约去哪办");
    Clip B = make_clip(10,9,"时间倒置");
    Clip C = make_clip(0,6001,"周末也能办吗");
    Clip D = make_clip(1,4,"在几楼");
    std::vector<Clip> clips = {A,B,C,D};

    int total_ms = first_duration_ms(clips,2);
    int result_whole = whole_seconds(total_ms);
    double result_total = total_seconds(total_ms);
    bool result_over_one = over_one_second(total_ms);
    
    std::cout << total_ms << ' ' << result_whole << ' ' << result_total << ' ' << result_over_one <<'\n';

    return 0;
}