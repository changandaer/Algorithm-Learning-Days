# 每组保留第一条正文和来源都齐全的记录，空组也留位，在入口保留三次调用和一次循环解包。

missing = {"content": "开放时间"}
empty = {"content": "", "metadata": {"source": "旧公告"}}
a = {"content": "去一楼服务台", "metadata": {"source": "办理指南"}}
b = {"content": "周六也开放", "metadata": {"source": "窗口公告"}}

def extract_evidence(evidence):

    return {"content": evidence.get("content",""),
            "source": (evidence.get("metadata",{})).get("source","")}

def first_evidence_by_group(groups):

    results = []
    for group in groups:
        found = ("", "")
        for evidence in group:
            extract = extract_evidence(evidence)
            if extract["content"] and extract["source"]:
                found =  (extract.get("content"),extract.get("source"))
                break
        results.append(found)
    return results

gropus = [[b], [], [empty, a], [missing]]
print(first_evidence_by_group(gropus))
