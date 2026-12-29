# 复用 DAY42 的证据提取和动作判断，用 continue 跳过不可引用项，按原顺序收集来源。

def extract_evidence(hit):
    metadata = hit.get("metadata",{})

    return {
        "content": hit.get("content",""),
        "source": metadata.get("source","")
    }

def choose_action(evidence):
    if not evidence["content"]:
        return "no_hit"
    if not evidence["source"]:
        return "check_source"
    return "answer"

def collect_sources(hits):
    results = []
    for i in range(len(hits)):
        hit = extract_evidence(hits[i])
        answer = choose_action(hit)
        if answer != "answer":
            continue
        results.append(hit.get("source"))
    return results

hits = [
    {"content": "去一楼服务台", "metadata": {"source": "办理指南"}},
    {"content": "可在线预约", "metadata": {}},
    {"content": "周六也开放", "metadata": {"source": "窗口公告"}},
]
sources = collect_sources(hits)
print(sources)