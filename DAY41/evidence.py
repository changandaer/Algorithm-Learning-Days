# 把一条检索结果变成可核对出处的文字。手写展示函数，换来源和显示方式验证。
def format_hit(doc, *, show_source=True):

    content = doc.get("content","来源待核")
    source = doc.get("source","来源待核")

    return content +'[' + source+']'

result = format_hit({"content": "去一楼服务台", "source": "办理指南"})
print(result)