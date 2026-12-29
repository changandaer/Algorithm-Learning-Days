# 从单条检索命中整理出一份证据，让下一步决定如何回应。用同一正文对照不同的来源情况。
def extract_evidence(hit):
    # 取出正文；没有 content 时使用空字符串
    content = hit.get("content", "")

    # metadata 可能缺失，缺失时用空字典
    metadata = hit.get("metadata", {})

    # 从 metadata 中取出来源；没有 source 时使用空字符串
    source = metadata.get("source", "")

    # 返回一个新字典，不修改原始输入
    return {
        "content": content,
        "source": source
    }


def choose_action(evidence):
    content = evidence["content"]
    source = evidence["source"]

    # 没有正文：零命中
    if not content:
        return "no_hit"

    # 有正文，但没有具体来源：需要核实
    if not source:
        return "check_source"

    # 正文和来源都存在：可以引用
    return "answer"


# 测试数据
hit = {
    "content": "去一楼服务台",
    "metadata": {
        "source": "办理指南"
    }
}

evidence = extract_evidence(hit)
print(evidence)

action = choose_action(evidence)
print(action)
