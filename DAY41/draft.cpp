#include <iostream>
#include <string>

std::string time_tag(int t0, int t1, bool with_unit = true) {
    if (t0 < 0 || t1 < t0 || t1 > 60000) {
        return "warning";
    }

    const int from_ms = t0 * 10;
    const int to_ms = t1 * 10;
    std::string label = "[" + std::to_string(from_ms) + "-" + std::to_string(to_ms);
    if (with_unit) {
        label += " ms";
    }
    return label + "]";
}

int main() {
    std::cout << time_tag(120, 235) << '\n';
    std::cout << time_tag(120, 235, false) << '\n';
    std::cout << time_tag(0, 5, false) << '\n';
    std::cout << time_tag(10, 10) << '\n';
    return 0;
}