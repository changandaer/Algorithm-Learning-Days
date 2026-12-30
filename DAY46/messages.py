# 按原消息条数选取最近记录，保留用户和助手的角色与正文。入口保留四组调用和一次解包展示。

history = [
    {"role": "user", "content": "门诊须知的编号？"},
    {"role": "assistant", "content": "调用工具：search_knowledge"},
    {"role": "tool", "content": "M-01"},
    {"role": "assistant", "content": "编号为 M-01。"},
]

def recent_pairs(messages, count):
    if count <= 0:
        return []
    
    if count <= len(messages):
        context = messages[len(messages)-count:]
    else:
        context = messages[:]
    
    openai_messages = []
    for message in context:
        if message["role"] in ["user", "assistant"]:
            openai_messages.append((message["role"],message["content"]))
    
    return openai_messages

print(recent_pairs([history[0]], 1))


    


