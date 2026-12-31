# DAY47｜一批找完，再找下一批 · Agent 怎样用上工具结果

[DAY46 讲评与示范](#review) · [Agent](#agent) · [两门语言对照](#compare) · [C++ 与 Whisper](#cpp) · [Python 与医疗助手](#python) · [两份作业](#work) · [六道概念题](课后总结.md)

第一周第 5 天，课表日期 2027 年 1 月 1 日。按[周计划](../2027第一周学习计划.md#d5)、[月计划](../2027第一个月学习计划.md#w1)、[准备方案](../2027实习与校招准备方案.md#book)和[授课总约定](../学习与授课总约定.md)安排。

昨天你能找出一批数据里**所有**合格项。今天把两批数据连在一起，第一批一条都没找到，第二批有两条。要求每批只报第一条，没找到的批次也要占一个位置。今天最关键的一步是分清 **“这批可以停了”和“整个函数可以结束了”**。

| 分钟 | 本节主干 | 今天要做到 |
|---|---|---|
| 0–5 | DAY46 讲评 | 先看结论和三处订正，示范按需展开 |
| 5–20 | AI Agent · 工具请求、执行、反馈与停止 | 跟踪第二次调用模型时新增的两条消息 |
| 20–30 | 两门语言对照 · 条件组合、短路、循环出口 | 看懂何时不算右边，何时还要处理下一组 |
| 30–50 | C++ · 嵌套循环、组内下标 | 读 Whisper，手写[第一组测试](#cppwork) |
| 50–70 | Python · 布尔运算、嵌套循环、局部退出 | 读医疗助手，手写[第一组测试](#pywork)并解包 |
| 70–80 | 换例复测 | 保留第一组，补上变化组和空输入，一次运行看全 |
| 80–90 | [课后总结](课后总结.md) | 六道概念题，程序结果留在入口 |

<a id="review"></a>

## 0　DAY46 讲评

**两个函数的计算都通过了。** 昨天最值得保留的写法是 C++ 先用原下标取值，再保存这个下标，以及 Python 先限定原始消息范围，再判断角色。接下来最需要补的是把验证留在程序里。一个样例能跑通，很难帮你发现“换组以后还沿用上一次结果”的错误。

### 0.1　实际运行与评语

| [原作业要求](../DAY46/DAY46_课程与作业.md#work) | 直接运行你的文件 | 另调原函数的结果 |
|---|---|---|
| [C++ 第 7–42 行](../DAY46/clip.cpp) | 编译无警告，输出 `2 0 3`。四组中保留了第一组 | **782/782**。原题四组依次返回 `[0, 3]`、`[0, 2]`、`[]`、`[]` |
| [Python 第 10–26 行](../DAY46/messages.py) | 输出 `[('user', '门诊须知的编号？')]`。保留了一条消息配 `count=1` 的自选调用，原题第三组用的是 `count=5`。四组指定调用和函数外循环解包都未保留 | **515/515**。原题第一组只保留两条 assistant，后三组依次为空、仅一条 user、空 |

- **C++**　你用范围遍历把数组放进向量，再用下标循环查原位置。`over_one_second(duration_ms[i])` 判断的是值，`index.push_back(i)` 保存的是位置。两个 1001 能留下两个位置，等于 1000 会排除。第 28 行的 `i` 实际装的是毫秒数，写成 `ms` 更容易和第 15 行的下标区分。
- **Python**　第 11 行先拦住零和负数是关键。第 14–17 行分两种长度处理是正确的。正数时可以直接写 `messages[-count:]`，起点超出左边界会自动截到开头。若删掉前面的保护，`-0` 就是 0，会意外取回全部。你已正确组装二元组，第 26 行只打印整个列表，还看不出能否把每个元组拆成两个变量。
- **今天怎么补**　保留一组正常、一次变化、一次空输入，直接连写三次调用，不用反复覆盖同一行。Python 首组再解包一次。DAY46 的原文件保留原样，不用重写整题。

<details>
<summary>复测范围与评价依据</summary>

C++ 在 0、999、1000、1001、61160 中穷举长度 1 至 4 的序列，再加空输入和原题五元素输入。Python 用四种角色组合长度 0 至 3 的历史，分别测试条数 −1、0、1、2、3、5，再加入原题及重复消息、空正文，去掉重复输入。两门都核对顺序、返回类型、输入保持原样和函数内不打印。未发现符合题意却算错的输入。以上是教师复测，不能替代你入口中保留的证据。

| 总约定维度 | C++ | Python |
|---|---|---|
| 概念理解 25 | 数组与追加准确，下标边界待补 | 元组与解包表述准确，切片越界待补 |
| 代码正确性 30 | 原下标和阈值正确，数组到向量已做到 | 先切后筛、返回二元组正确，使用端解包待展示 |
| 独立分析与调试 20 | 会分开处理值和位置，闭卷复现待验 | 会提前处理非正条数，闭卷复现待验 |
| 测试与边界 15 | 入口缺重复值、等于阈值、空输入三组 | 单条配 `count=1` 没有触发超长分支，原四组调用待保留 |
| 记录与表达 10 | 已有 DAY46_Finish 记录，毫秒变量可改名 | 同一提交可追踪，切片分支可简化 |

第 6 题已经说清了模型和工具的分工。第 5 题还需区分历史和本次实际输入。两门语言都可以继续练分组处理。没有闭卷用时、提示和完整自测记录，百分制总分待验。

</details>

### 0.2　三处订正

| 昨天的说法 | 今天能直接用的判断 |
|---|---|
| “序列长度减一就是下标范围” | 长度为 n 时，C++ 合法下标满足 `0 <= i` 且 `i < n`。非空时最后一个才是 `n - 1`。空时直接判断 `i < n` 即可，不拿无符号的 0 去减 1 |
| “切片返回列表的子集” | 对列表，切片得到按顺序取出的新列表，可保留重复项。`a = [7, 7]` 时，`a[2]` 抛出 `IndexError`，`a[:5]` 得到 `[7, 7]`，`a[2:]` 得到 `[]` |
| “本次上下文是对话历史的子集” | 被选中的历史只是本次输入的一部分。即使新会话没有历史，本次也可以有系统说明和当前问题。工具执行后还会有新结果 |

<details>
<summary>DAY46 C++ 示范答案 · 只把重复显示移到一个函数里</summary>

`show` 接收一批下标，只负责打印。`void` 表示不向调用者交回计算结果。这样每加一项测试只多写一行。你的判断和筛选逻辑可原样保留。

~~~cpp
#include <cstddef>
#include <iostream>
#include <vector>

bool over_one_second(int total_ms) {
    return total_ms > 1000;
}

std::vector<std::size_t> long_indices(const std::vector<int>& durations_ms) {
    std::vector<std::size_t> indices;
    for (std::size_t i = 0; i < durations_ms.size(); ++i) {
        if (over_one_second(durations_ms[i])) {
            indices.push_back(i);
        }
    }
    return indices;
}

void show(const std::vector<std::size_t>& indices) {
    std::cout << indices.size();
    for (std::size_t pos : indices) {
        std::cout << ' ' << pos;
    }
    std::cout << '\n';
}

int main() {
    int batch[] = {61160, 999, 1000, 1001, 0};
    std::vector<int> values;
    for (int ms : batch) {
        values.push_back(ms);
    }

    show(long_indices(values));
    show(long_indices({1001, 0, 1001}));
    show(long_indices({1000}));
    show(long_indices({}));
    return 0;
}
~~~

四行输出依次为 `2 0 3`、`2 0 2`、`0`、`0`。

</details>

<details>
<summary>DAY46 Python 示范答案 · 先切后筛，再把一对值拆开</summary>

~~~python
def recent_pairs(messages, count):
    if count <= 0:
        return []

    pairs = []
    for message in messages[-count:]:
        if message["role"] in ("user", "assistant"):
            pairs.append((message["role"], message["content"]))
    return pairs


history = [
    {"role": "user", "content": "门诊须知的编号？"},
    {"role": "assistant", "content": "调用工具：search_knowledge"},
    {"role": "tool", "content": "M-01"},
    {"role": "assistant", "content": "编号为 M-01。"},
]

first = recent_pairs(history, 3)
print(first)
print(recent_pairs(history, 0))
print(recent_pairs([history[0]], 5))
print(recent_pairs([], 2))

for role, content in first:
    print(role, content)
~~~

当 `count` 为 3，先选原下标 1、2、3，然后过滤角色为 tool 的第 2 项。第 0 项不会被补回来。最后一次循环中，每次拿到一个二元组，两个变量分别接收角色和正文。

~~~text
[('assistant', '调用工具：search_knowledge'), ('assistant', '编号为 M-01。')]
[]
[('user', '门诊须知的编号？')]
[]
assistant 调用工具：search_knowledge
assistant 编号为 M-01。
~~~

两份示范均通过与原作业相同的测试。

</details>

<details>
<summary>DAY46 六道理论题 · 逐题评语和参考答案</summary>

对照[你的六道原答](../DAY46/课后总结.md)。

1. **数组与向量，正确。** 普通数组长度固定。vector 的元素个数可以变化。修改合法位置上的值不改变长度，末尾追加一个元素使长度增加 1。下标等于长度时还没有这个元素。
2. **下标与遍历，用途正确，范围少了下界和空序列。** 长度 n 的合法下标是从 0 开始且小于 n 的整数，n 为 0 时没有合法下标。要记录原位置适合按下标遍历，只关心各元素时可直接按元素遍历。
3. **列表、元组和解包，正确。** 列表能增删或替换元素。元组创建后不能增删或重新指定各位置的元素。普通解包不带星号时，接收变量数必须等于元素数，按顺序对应。
4. **索引与切片，区间答对，缺少越界区别。** 对列表，单个索引返回一个元素，负索引可从末尾算，超出合法范围会报错。默认步长的切片左含右不含，边界会按列表长度调整，取不到时返回空列表。
5. **历史与上下文，选取原因答得好，包含关系需修正。** 历史是系统保存的过去消息。本次上下文是模型这次实际收到的信息，可以包含系统说明、选中的历史、当前问题和工具反馈。窗口是一次处理可容纳的 token 容量。保存策略、选取策略和窗口限制都可能使早期消息未进入本次输入。
6. **消息角色，正确。** system 提供规则和角色要求，user 提出需求或补充信息，assistant 给出模型答复或工具请求，tool 带回程序执行工具得到的结果或错误。区分请求和反馈，才能知道模型提出了什么，以及程序实际得到了什么。

</details>

<a id="agent"></a>

## 1　AI Agent｜一条工具结果怎样进入第二次模型调用

**教材**　Roberto Infante [《AI Agents and Applications》](<../../Agent开发/AI Agents and Applications With LangChain, LangGraph, and MCP (Roberto Infante) .pdf>) 第 1 章 1.1.3 节，书内 8–10 页，PDF 36–38 页，重点看图 1.5。把图里的“系统收集数据，再带着原请求和结果去问模型”对应到本地项目的 `messages`。

**昨天的疑点**　你的 `recent_pairs` 会过滤 tool。倘若模型下一轮也只收到筛完的两条 assistant，怎么知道查到了什么？这里要分开两份数据。昨天练习处理的是历史记录。**同一个任务继续执行时，医疗助手直接在当前消息列表末尾加上请求和反馈**，它不会调用你的历史筛选练习。

### 1.1　跟着昨天的“门诊须知的编号？”走一遍

| 步骤 | 谁做什么 | 当前发生的变化 |
|---|---|---|
| 第一次调用模型 | 程序交给模型系统说明、当前问题和可用的工具说明 | 消息角色为 `system → user`。工具说明用单独的参数传入 |
| 工具请求 | 模型提出调用 `search_knowledge`，查询词为“门诊须知” | 程序追加一条 assistant 消息，含请求编号 `t1`、工具名和参数。此时还没有文档编号 |
| 工具执行 | 程序根据名称和参数运行工具 | 工具交回 `{"编号": "M-01"}`。这个返回值此时还在程序中 |
| 工具反馈 | 程序把执行结果写成 tool 消息并追加 | 反馈带上 `tool_call_id = "t1"`，所以能和前面的请求对应。`M-01` 是查到的文档编号，和请求编号用途不同 |
| 第二次调用模型 | 程序再次提交当前消息，模型给出“编号为 M-01。”且没有工具请求 | 输入角色变成 `system → user → assistant → tool`。这次程序得到最终答复，正常结束 |

昨天历史里的“调用工具：search_knowledge”是一句便于保存和阅读的摘要。这里传给模型的请求还有工具名、参数和请求编号，不能只靠那句摘要恢复全部信息。

第一轮的回复已经结束，整个任务仍在继续。**反馈能影响下一次回答，靠的是程序将多出来的消息再次传入模型。** 这个过程没有训练模型。一次用户提问可以产生多次模型调用，一次模型调用也可能请求多个工具。

### 1.2　把五步落到三处真代码上

下列摘录都来自医疗助手 [core/agent_loop.py](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py)，按行号分开读。`await` 本节只读成“等调用返回后再往下走”。

**调用与判断，第 108–113、129 行。** 外层第 102 行的 `while state.should_continue()` 在每轮开始前检查能否继续。

~~~python
llm_response: LLMResponse = await agent.llm_client.chat_with_tools(
    messages=messages,
    tools=tools_openai_format,
    tool_choice="auto",
    temperature=agent.config.get('temperature', 0.7)
)
~~~

~~~python
if llm_response.has_tool_calls():
~~~

`messages` 是本次输入的消息，`tools` 告诉模型有哪些工具。[llm_client.py 第 33–35 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/llm_client.py)用请求列表长度是否大于零来判断。有请求时，即便还带一段文字，也走工具分支。第 143 行先把模型的请求存入消息列表，第 155 行开始逐个处理请求。这里假设还有可用的调用次数。

**执行与反馈，第 155、171–183、194–195 行。** 保留原来的缩进关系，中间两处省略已标出。

~~~python
for tool_call in llm_response.tool_calls:
    # … 省去计数与校验
    tool_result = await agent.execute_tool(
        tool_name=tool_call.name,
        arguments=tool_call.arguments
    )

    # 添加结果消息
    messages.append(
        agent.llm_client.create_tool_message(
            tool_call_id=tool_call.id,
            tool_name=tool_call.name,
            result=tool_result
        )
    )
    # … 省去可选的记忆记录
# 继续下一轮循环
continue
~~~

- `for` 每次取出一条请求。`execute_tool` 接收名称和参数，返回值交给 `tool_result`。仅执行到这里，模型下一次看到的消息列表还没变。
- 后半段用请求编号、名称、结果构造一条消息，再执行 `append`。[llm_client.py 第 228–233 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/llm_client.py)明确写入了 `"role": "tool"`。
- 第 195 行的 `continue` 已经退到处理所有请求的 `for` 外面，作用于外层 `while`。全部工具的结果放好后，再检查能否开始下一轮。

**正常停止，第 197–202、234–245 行。** 没有工具请求时，程序取出文字，组装结果，最后执行下面两行。

~~~python
state.mark_completed(result)
break
~~~

`mark_completed` 记录完成状态和结果，`break` 退出外层循环。前者保存任务结论，后者控制程序往哪里走。项目第 304 行再把结果交给调用者。

<details>
<summary>实测对照 · 有两条工具请求，模型也要多调用两次吗？</summary>

我在本机单独运行项目的 AgentLoop、状态判断和消息构造代码。模型回复和工具返回值由固定测试数据提供，关闭可选校验和短期记忆。未连接在线模型、知识库或实际医疗服务。这里核对的是流程和消息顺序，不能据此判断回答是否真实可靠。

| 预设的回复路径 | 主循环轮数 | 工具执行次数 | 第二次提交的消息角色 |
|---|---:|---:|---|
| 直接给文本 | 1 | 0 | 无第二次 |
| 先请求一个工具，再给文本 | 2 | 1 | system、user、assistant、tool |
| 同一轮请求两个工具，再给文本 | 2 | 2 | system、user、assistant、tool、tool |

另做一次限制实验。把主循环上限设为 1，第一轮只请求工具。此时普通循环无法继续，任务也还没自然完成。第 254–279 行会尝试**关闭工具再请求一次总结**。实测返回的 `iterations` 为 1，带有 `max_iterations_reached` 提醒，总计调用了两次模拟模型。普通循环达到上限，说明允许的轮数已经用完，无法据此确认需求已经满足。

</details>

**记住两个出口。** 模型交回最终答复、程序记录完成，是正常停止。轮数用完也会使常规循环停下，此时任务可能仍未完成，程序还要决定如何收尾。

<a id="compare"></a>

## 2　双语对照｜右边还要算吗，这一组还要找吗

### 2.1　条件组合与短路求值

你在 [DAY44 的 can_search](../DAY44/clip.cpp) 里已经用过 `&&` 和 `!`。把当时的条件拆开，左边判断时间顺序，右边判断文字是否非空。时间顺序已经错了，两项就不可能同时满足，右边可以不用再算。这种**左边已决定结果，右边就不求值**的规则叫短路求值。

- **与**　C++ 写 `A && B`，Python 写 `A and B`。要求两边都成立。左边假，右边跳过。
- **或**　C++ 写 `A || B`，Python 写 `A or B`。至少一边成立即可。左边真，右边跳过。
- **非**　C++ 写 `!A`，Python 写 `not A`。对真假取反，只有一个操作数。多种条件组合时，用括号标明希望先判断的部分。

**能不能安全读取第一个元素，取决于写的顺序。**

| 语言 | 先判断有元素，再读取第一个值 | 输入为空时 | 输入为单个 7 时 |
|---|---|---|---|
| C++ | `!row.empty() && row[0] > 0` | `empty()` 为真，取反为假，停止判断 | 左边真，继续算右边，结果为真 |
| Python | `len(row) > 0 and row[0] > 0` | 长度为 0，右边不会求值 | 左边真，继续算右边，结果为真 |

`row.empty()` 只读向量，空时返回 true，有元素时返回 false。把条件倒过来，空向量的 `row[0]` 会越界，C++ 行为未定义，Python 空列表会抛出 `IndexError`。短路只能省去**尚未执行**的部分。

**返回值有个区别。** C++ 内置的三个逻辑运算都得到 bool。Python 的 `not` 返回布尔值，`and` 和 `or` 返回决定结果的那个操作数。`"" or "缺失"` 得到 `"缺失"`，`"公告" or "缺失"` 得到 `"公告"`。`"" and "公告"` 得到 `""`，`"正文" and "公告"` 得到 `"公告"`。在 `if` 中使用它们时，程序再依据这个值的真假决定是否进入分支。

### 2.2　把“一批”画成“一行”

~~~text
外层取第 0 行     [  ×    ×  ]       读到末尾，交一个“没找到”
外层取第 1 行     [  ×    ✓    ✓  ]  第二项命中，本行第三项不再检查
外层取第 2 行     [          ]       内层运行零次，仍要交一个“没找到”
~~~

**嵌套循环**就是外层每取得一组，内层从这组的开头再走一遍。外层走 3 次，内层实际检查 2 + 2 + 0 次。第二组找到以后，第三组依然要处理。

| 在内层循环体内执行 | 当前组接下来怎样 | 后面的组 |
|---|---|---|
| `continue` | 跳过当前项剩余工作，尝试下一项 | 仍会处理 |
| `break` | 结束内层，接着执行内层循环之后的语句 | 仍会处理 |
| `return` | 直接结束当前函数 | 同一函数里剩余的组不会再处理 |

这里讨论普通的两层循环。`if` 不增加循环层数。读 C++ 看花括号，读 Python 看缩进。刚才 Agent 第 195 行之所以回到模型那一层，就是因为工具循环已经结束。

**确定变量放在哪一层。** 总结果要跨组保留，只建一次。每组的下标、计数或“暂未找到”的值只属于当前组，换组就从头来。需要每组恰好一个结果时，留意内层一次也不执行的空组。

<a id="cpp"></a>

## 3　C++｜怎样让第二批从下标 0 重新开始

**教材**　[《C++ Primer Plus》第 6 版](<../../学习资料/C++/C++ Primer Plus, 6th edition (Stephen Prata).pdf>) 第 5 章书内 244 页的嵌套循环，第 6 章 260–270 页的逻辑表达式和短路、280–282 页的循环控制。沿用昨天的向量、下标和函数。先看一个算总和的例子，再回到原下标。

### 3.1　每行单独求和，遇到范围外的数就结束这一行

~~~cpp
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> rows = {{3, 0, 4}, {}, {1, 4, 9, 2}};
    for (const std::vector<int>& row : rows) {
        int sum = 0;
        for (std::size_t j = 0; j < row.size(); ++j) {
            int x = row[j];
            if (x < 1 || x > 5) {
                break;
            }
            sum += x;
        }
        std::cout << sum << '\n';
    }
    return 0;
}
~~~

1. `std::vector<int>` 装一行整数。把向量的元素类型换成“一行整数”，便得到 `std::vector<std::vector<int>>`。这里 `rows.size()` 是 3，`rows[1].size()` 是 0。各行长度可以不同。`{}` 没有行，`{{}}` 有一行，行里没有数。
2. 昨天的 `for (const int& i : batch)` 每次拿一个整数。这里 `for (const std::vector<int>& row : rows)` 每次拿一整行，只读它。进入新行时，`sum` 重新从 0 开始。
3. 内层的 `j` 是**这一行**里的位置。每次重新进入内层都会执行初始化。比较上界用 `row.size()`，若用外层行数，长行会漏读，短行可能越界。
4. `x < 1 || x > 5` 只要有一边成立就停在这一行。离开内层后仍然打印行和，外层再拿下一行。

| 当前行 | 实际查看 | 这一行打印 |
|---|---|---:|
| `{3, 0, 4}` | 先加 3，见 0 停，没读 4 | 3 |
| `{}` | 内层一次没进，初值保留 | 0 |
| `{1, 4, 9, 2}` | 加 1 和 4，见 9 停 | 5 |

如果把例子中的 `break` 换成 `continue`，后面的 4 和 2 也会加进去，输出变成 7、0、7。保留原写法，只把 `sum` 的初始化移到外层循环之前，输出会变成 3、3、8。**第二行为空却继承了 3**，这就是今天换例要抓的问题。

### 3.2　Whisper 在哪一步能少做一次检查

[examples/cli/cli.cpp 第 1044–1056 行](../../whisper.cpp-master/examples/cli/cli.cpp) 在启动时检查输入文件。先只看第 1048 行的条件。

~~~cpp
if (*it != "-" && !is_file_exist(fname_inp)) {
    fprintf(stderr, "error: input file not found '%s'\n", fname_inp);
    n_failed++;
    it = params.fname_inp.erase(it);
    continue;
}
~~~

`*it` 暂时读成“当前输入名称”。[common-whisper.cpp 第 98–106 行](../../whisper.cpp-master/examples/common-whisper.cpp)把 `"-"` 作为从标准输入读音频的标记。这个名称不需要检查磁盘。

- 名称为 `"-"`，左边已经为假，程序不会调用 `is_file_exist`。
- 普通名称要看右边。文件存在，取反为假，保留它。文件缺失，取反为真，记录错误、移除当前项，继续检查下一项。

课堂把文件检查换成可记录调用的函数，依次给 `"-"`、`"exists"`、`"absent"`、`"-"`。实测只检查中间两个名称，只移除 `"absent"`。这里验证的是原条件的执行顺序。

### 3.3　Whisper 的两层下标各在数什么

同一个 [cli.cpp 第 381–405 行](../../whisper.cpp-master/examples/cli/cli.cpp)，先读外层第 381 行，再看开启彩色显示时的第 395–402 行。两段省去了中间时间戳、说话人等处理。

~~~cpp
for (int i = s0; i < n_segments; i++) {
~~~

~~~cpp
if (params.print_colors) {
    for (int j = 0; j < whisper_full_n_tokens(ctx, i); ++j) {
        if (params.print_special == false) {
            const whisper_token id = whisper_full_get_token_id(ctx, i, j);
            if (id >= whisper_token_eot(ctx)) {
                continue;
            }
        }
~~~

- `i` 选当前转写片段，`j` 选这个片段里的 token，也就是模型处理的一小段文本单位。`whisper_full_n_tokens(ctx, i)` 每次给出当前片段的数量。**片段换了，j 回到 0。**
- 关闭特殊标记显示时，满足第 399 行条件的项被跳过。第 400 行位于 `j` 循环里，于是同一片段的下一个 token 仍有机会显示。
- 用模拟的三个片段 `[1,9,2]`、`[]`、`[9,4]`，临时把特殊标记界限设为 9，单独跑这段控制逻辑。实际进入后续显示部分的位置依次为 `(0,0)`、`(0,2)`、`(2,1)`。中间空片段没有吞掉下一段。9 是教学数据，没有运行语音模型。

**回到作业。** 项目需要显示其余普通 token，所以这里选择跳过。今天只找每批第一条合格片段，找到后就能结束本批搜索。先去写 [C++ 作业](#cppwork)，再回到下一节。

<a id="python"></a>

## 4　Python｜只结束当前组，别把下一组漏掉

**教材顺序**　按《Python 编程：从入门到实践》第 3 版第 4、5、7 章，把遍历、条件、循环出口合在一起。你已经会读取列表中的字典、用 `.get` 取值、向结果列表追加二元组。今天主要练两个循环之间的分工。

### 4.1　先看一个能在本机直接运行的小例子

逐组统计有效文字的条数。空字符串和以井号开头的注释跳过，遇到结束标志后不再看本组的剩余文字。

~~~python
groups = [["好", "", "END", "晚了"], [], ["#备注", "甲", "乙"]]
counts = []

for group in groups:
    count = 0
    for word in group:
        if not word or word[0] == "#":
            continue
        if word == "END":
            break
        count += 1
    counts.append(count)

print(counts)
~~~

1. 外层取得一组，内层取得一个字符串。`count = 0` 每组重新执行，`counts = []` 在所有组开始前执行一次。
2. 空字符串在条件中为假。此时 `not word` 为真，`or` 的右边跳过，安全避开 `word[0]`。换成 `"#备注"` 时，左边为假，右边检查首字符，仍然跳过这条。换成 `"甲"`，两边都假，继续往下判断。
3. 读到 `"END"`，`break` 离开内层。后面的 `"晚了"` 没机会被计数，外层还会继续。空组不会进入内层。
4. `counts.append(count)` 与内层 `for` 对齐，在每组结束时执行一次。结果为 `[1, 0, 2]`。若把这行再缩进一级、放到 `count += 1` 后面，结果就变成 `[1, 1, 2]`，空组没留下位置，最后一组反倒写了两次。**总长度碰巧仍为 3，要逐项核对。**

### 4.2　医疗助手怎样决定是否再问模型

[core/state_manager.py 第 38–44 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/state_manager.py)就是第 1 节外层 `while` 每次检查的条件。

~~~python
def should_continue(self) -> bool:
    """检查是否应该继续迭代"""
    return (
        self.status == TaskStatus.IN_PROGRESS
        and self.iteration < self.max_iterations
        and not self.is_completed()
    )
~~~

把 `self` 看成当前任务状态。先检查任务是否进行中，再检查已用轮数是否小于上限，最后检查任务是否尚未结束。`is_completed()` 在第 34–36 行把成功、失败都算作已结束。按当前状态定义，第一项成立时末项也成立。

- 进行中、已用 1 轮、上限 2 轮，三个条件都真，允许继续。
- 进行中、已经用完 2 轮，第二项为假，不再执行最后一项检查。
- 已完成或已失败，第一项即为假。外层不会因为还有剩余次数就继续运行。

### 4.3　医疗助手怎样从两层结果里取一条文档

[knowledge/milvus_kb.py 第 201–206、213–228 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/knowledge/milvus_kb.py)。检索接口按查询分组返回数据。这个函数实际上只送入一个查询向量，所以通常只收到一组。这里摘出结果整理部分。

~~~python
documents = []
for hits in results:
    for hit in hits:
        try:
            documents.append({
                "id": hit["id"],
                "content": hit["entity"]["content"],
                "metadata": json.loads(hit["entity"]["metadata"]),
                "score": 1 - hit["distance"]  # 转换为相似度分数
            })
        except Exception as e:
            logger.warning(f"Failed to parse result: {e}")
            continue
~~~

从外往里依次是 `results` 全部组、`hits` 一组命中、`hit` 一条原始命中。程序从 `entity` 中取正文，把保存成文字的 metadata 转成字典，算出分数，再往同一个 `documents` 列表中追加。`try / except` 暂时读成“尝试整理这一条，失败就记录并跳过”。

给这段原逻辑三组模拟数据，第一组含一条坏记录和编号 1、2，第二组为空，第三组含编号 3。返回的文档编号依次为 `[1, 2, 3]`。这说明第 225 行只跳过一条坏记录，同时原函数会把各组合并，返回值不保留空组的位置。

**作业里的变化**　设想同时核对多次查询，每个查询都要对应一个回答位置。练习直接给你**已整理好、仍按查询分组**的文档，你只挑每组首条可引用的记录。无需解析 JSON 或连数据库。

<details>
<summary>再看一个项目里确实只取首项的地方 · 已理解局部退出可跳过</summary>

[core/skill_loader.py 第 111–127 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/skill_loader.py)的外层逐个检查技能目录。下面是每进入一个目录就会执行的第 118–123 行。

~~~python
skill_md_path = None
for md_name in ["SKILL.md", "skill.md"]:
    test_path = skill_dir / md_name
    if test_path.exists():
        skill_md_path = test_path
        break
~~~

每个目录先清空上次的查找结果，然后按次序尝试两个文件名。`exists()` 检查文件是否存在。找到第一个就停止尝试本目录的其他名字，后续目录照常检查。这里的 `None` 表示本目录暂未找到文件。作业也要让每组都有自己的初始结果。

</details>

现在去写 [Python 作业](#pywork)。

<a id="work"></a>

## 5　两份手写作业

在 DAY47 里完成，两个项目和前几天的代码保留原样。表中“第 1 次”在对应的上机时间完成。复测时把第 2、3 次**追加在原调用的下方**。本次两门各交一个函数及调用，课堂小例子不用抄进作业。

<a id="cppwork"></a>

### 5.1　[clip.cpp](clip.cpp)　每批第一段符合要求的录音在哪里

沿用 [DAY46 第 7–9 行](../DAY46/clip.cpp)的 `over_one_second`。昨天要求超过一秒，今天为了练习预览筛选，**增加最多两秒的课堂条件**。用原始毫秒判断，不先换算成整数秒。这个上限由练习指定，和 Whisper 本身无关。

**先学一处表示方法。** 找到了就返回从 0 开始的原下标，没找到要写 −1。下标 0 有意义，不能拿它表示没找到。昨天的 `std::size_t` 没有负数，所以今天外面的结果用 `std::vector<int>`。新函数约定如下。

~~~cpp
std::vector<int> first_long_indices(const std::vector<std::vector<int>>& batches);
~~~

声明里的两层向量表示许多批，每批为一串整数毫秒。每批不超过 1 万项。沿用昨天的 `std::size_t` 来遍历时，若要把下标写入有符号结果，可用 `static_cast<int>(j)`。例如 `int pos = static_cast<int>(j);` 把可表示的值转成 int，不改变原变量。这里 j 为 0 时得到整数 0，为 2 时得到整数 2。本题长度保证了转换安全。只需知道这一个用法。

| 项目 | 要求 |
|---|---|
| 输入 | 在入口准备下表的分批数据。可用 `<vector>`、`<cstddef>`、`<iostream>`。不再要求先建普通数组 |
| 判断 | 同时满足“严格大于 1000”和“小于等于 2000”。复用旧函数，组合两个条件。C++ 不能把区间判断连写成 `1000 < ms <= 2000`，第一个比较会先变成真假值 |
| 位置 | 用两层循环。每批从下标 0 重新找，跳过不合格项。遇到第一条合格记录就结束本批搜索，保留其在**本批**的原下标。每批输出一个位置，空批或全不合格均用 −1 |
| 显示 | 函数不打印、不改输入。入口先打印结果个数，再依次打印各个位置，每次调用一行。可沿用示范的显示思路，留意这次元素类型是 int |

| 调用 | 输入各批的毫秒数 | 返回值示意 | 一行打印 |
|---|---|---|---|
| 第 1 次 | `{{0, 1000, 61160}, {999, 1001, 1800}}` | `[-1, 1]` | `2 -1 1` |
| 第 2 次 | `{{2000, 2001}, {}, {61160, 1000, 1001}, {2001}}` | `[0, -1, 2, -1]` | `4 0 -1 2 -1` |
| 第 3 次 | `{}` | `[]` | `0` |

第一批里的 61160 昨天合格，今天超出上限。第二批先跳过 999，1001 原本在位置 1。到这里本批已经结束，不必再检查 1800。可临时在内层打印访问到的值验证提前停止，检查完去掉调试输出。

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY47
clang++ -std=c++17 -Wall -Wextra -Wpedantic clip.cpp -o /tmp/ccy_day47_clip && /tmp/ccy_day47_clip
~~~

[回到 Python 讲解](#python) · [已写完两门，直接复测](#test)

<a id="pywork"></a>

### 5.2　[messages.py](messages.py)　每次查询留下第一条可引用的正文与来源

复用 [DAY44 第 3–9 行的 extract_evidence](../DAY44/evidence.py)，只取这个函数即可。它接收一条命中记录，交回含 `content` 和 `source` 的字典。缺少正文或来源时，对应值为 `""`。项目里的来源字段可对照 [import_hardcoded_data.py 第 72–81 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/knowledge/scripts/import_hardcoded_data.py)。下面的文字和编号均为练习数据。

~~~python
missing = {"content": "开放时间"}
empty = {"content": "", "metadata": {"source": "旧公告"}}
a = {"content": "去一楼服务台", "metadata": {"source": "办理指南"}}
b = {"content": "周六也开放", "metadata": {"source": "窗口公告"}}
~~~

`extract_evidence(missing)` 得到 `{"content": "开放时间", "source": ""}`。`extract_evidence(a)` 得到 `{"content": "去一楼服务台", "source": "办理指南"}`。与 DAY44 相比，今天每访问一条记录只需提取一次，判断与保存都可以用这一次得到的字典。

| 项目 | 要求 |
|---|---|
| 接口 | `first_evidence_by_group(groups)` 接收列表，每个元素为一组文档列表。metadata 若存在一定是字典。正文和来源若存在一定是字符串，只有空字符串算空 |
| 选取 | 用嵌套循环和布尔运算。正文、来源都非空才合格。按原顺序选每组第一个合格项并停止本组搜索，不改输入 |
| 返回 | 每组交一个二元组 `(正文, 来源)`。空组和无合格项都交 `("", "")`。外层没有组才返回空列表 |
| 使用 | 函数外保留三次调用，分别打印返回列表。保存第 1 次结果，再用一次循环把其中每对解包成两个变量，先打印正文再打印来源。两者之间可加竖线，让空值也看得见 |

| 调用 | 传入的 groups | 应得到的返回列表 |
|---|---|---|
| 第 1 次 | `[[missing, empty], [missing, a, b]]` | `[("", ""), ("去一楼服务台", "办理指南")]` |
| 第 2 次 | `[[b], [], [empty, a], [missing]]` | `[("周六也开放", "窗口公告"), ("", ""), ("去一楼服务台", "办理指南"), ("", "")]` |
| 第 3 次 | `[]` | `[]` |

解包时，等号右侧若是 `("正文甲", "来源甲")`，左侧的两个变量按位置分别接到“正文甲”和“来源甲”。空的那对同样含两个元素。可以用 `print(content, "|", source)` 显示它们。第 1 次返回值的解包展示应该能看到下面两行，空格差异无影响。

~~~text
 |
去一楼服务台 | 办理指南
~~~

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY47
python3 messages.py
~~~

<a id="test"></a>

## 6　换例复测与收尾

**10 分钟只做一件事**　把两张表中第 2、3 次调用加到入口。重新运行两份程序，一行一行核对第 1 次是否仍然正确、第 2 次的空组是否留位、第 3 次是否真的没有结果。Python 额外看解包的两行。无需截图、改动 DAY46 或另写测试报告。

<details>
<summary>卡住时按现象排查，一次只改一处</summary>

| 看到的现象 | 先看哪里 |
|---|---|
| 第一组没找到，整个函数就结束 | 是否在外层还没走完时就返回了 |
| 第一组能找到，紧随其后的空组重复了上组答案 | 当前组的初值是否只在所有循环开始前设了一次 |
| 选中了第二个合格项，或者把两条都收进来了 | 找到首项时有没有结束内层循环 |
| C++ 明明命中第 0 项却显示没找到 | 是否拿下标本身的真假判断有没有命中 |
| Python 只看到 content 和 source 两个单词 | 是否解包了字典本身。遍历字典得到的是键，最后展示要逐项解包返回的二元组 |
| 输出内容对，但程序仍检查命中后的记录 | 暂时在处理每项时显示其值，检查 `break` 所在层级。看完移除临时输出 |

</details>

若时间紧，先保留两门的第 1 次调用和 Python 解包，能看到“首组无效、下一组找到首项”就先停。其余调用记作待验，不赶着增加新知识。

最后用 10 分钟写[六道概念题](课后总结.md)。[DAY48](../2027第一周学习计划.md#d6) 按计划复习和纠错，重点是单位、下标和循环出口。DAY49 再做闭卷周测。
