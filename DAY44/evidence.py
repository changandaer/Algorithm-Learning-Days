# 按顺序收集可引用的来源，跳过不合格项，收够或读完就停。

def extract_evidence(hit):
    metadata = hit.get("metadata",{})

    return{
        "content" : hit.get("content",""),
        "source" : metadata.get("source","")
    }

def choose_action(evidence):

    if not evidence["content"]:
        return "no_hit"
    if not evidence["source"]:
        return "check_source"
    return "answer"

def first_sources(hits, limit):

    results = []
    if limit<=0:
        return results
    
    i = 0
    while limit != 0:

        if i >= len(hits):
            break

        if choose_action(extract_evidence(hits[i])) != "answer":
            i += 1
            continue
        results.append((extract_evidence(hits[i]))["source"])
        i += 1
        limit -= 1
    
    return results

hits = [
    {"content": "去一楼服务台", "metadata": {"source": "办理指南"}},
    {"content": "可在线预约", "metadata": {}},
    {"content": "周六也开放", "metadata": {"source": "窗口公告"}},
    {"content": "在三楼领卡", "metadata": {"source": "领卡须知"}}
]


print(first_sources(hits,2))
