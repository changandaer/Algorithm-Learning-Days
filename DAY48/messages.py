# 每组保留首条有效记录的来源和布尔标志，保留三次调用并解包展示首组测试结果。

def first_source_flags(groups):
    source_find = []
    for i,group in enumerate(groups):
        found_index = False
        for j,message in enumerate(group):
            content = message[0]
            if_find = bool(message[-1])
            if content and if_find:
                found_index = True
                source_find.append((message[-1],if_find))
                break
        if not found_index:
            source_find.append(('',False))
            
    return source_find

first = [("开放时间", ""), ("办理地点", "指南"), ("周末安排", "公告")]
second = [("", "旧页"), ("领卡位置", "须知")]
third = []
groups = [first, second, third]
print(first_source_flags(groups))

