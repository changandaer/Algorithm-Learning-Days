// 把一段转写整理成可继续使用的记录，再独立判断能否提交查询。用正常和变化后的输入验证。

#include<iostream>

struct Clip{
    int from_ms;
    int to_ms;
    std::string text;
};

Clip make_clip(int t0, int t1, std::string text){

    const int from_ms = t0 * 10;
    const int to_ms = t1 * 10;
    
    return{from_ms,to_ms,text};

}

bool can_search(const Clip& clip){
    if(clip.from_ms < 0 || clip.from_ms > clip.to_ms || clip.to_ms > 60000 || clip.text.empty()){
        return false;
    }
    return true;
}

int main(){

    Clip clip = make_clip(120, 235, "预约去哪办");
    bool if_can_search = can_search(clip);

    std::cout << clip.from_ms << ' ' << clip.to_ms << ' ' << clip.text << ' ' << if_can_search << '\n';

    return 0;
}