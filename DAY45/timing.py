# 按参与者数量均摊总毫秒数，区分平均值、整份数和没有平均值。保留五组调用。

def timing_stats(total_ms, agent_count):
    if agent_count <= 0:
        return None

    average_ms = total_ms / agent_count
    whole_ms = total_ms // agent_count

    if average_ms > 1000:
        over_one_second = True
    else:
        over_one_second = False
    
    dic = {"average_ms":average_ms, "whole_ms":whole_ms, "over_one_second":over_one_second}
    
    return dic

print(timing_stats(2001,2))
