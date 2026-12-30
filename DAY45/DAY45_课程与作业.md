# DAY45｜数值类型、除法与比较 · 智能体怎样选择下一步

[DAY44 讲评与示范](#review) · [Agent 教材与项目](#agent) · [双语对照](#numbers) · [Whisper](#cpp) · [医疗助手](#python) · [两份作业](#work) · [概念短答](课后总结.md)

第一周第 3 天，约 90 分钟。讲评 5 分钟，Agent 15 分钟，数值对照 10 分钟，C++ 与 Python 各 20 分钟，换例 10 分钟，理论 10 分钟。已经会循环、条件、函数、列表和字典，今天只在需要时复用。

| 学科 | 这节课学什么 | 完成标志 |
|---|---|---|
| AI Agent | 预设工作流、聊天机器人、智能体，模型请求、工具执行与反馈 | 分清一次用户提问、一次模型调用、一次工具执行 |
| C++ | int、double、整数除法、浮点除法、类型转换、比较 | 同一段录音能同时给出整秒和小数秒，判断临界值不丢精度 |
| Python | int、float、真除法、向下取整除法、布尔值、零分母 | 给出平均值和整份数，能分清没有平均值和平均值为零 |

<a id="review"></a>

## 0　DAY44 讲评

**两门语言的循环都可以往下走。** 你上次已经把 C++ 的输出移到调用处。昨天第一个样例现在只打印一行 61160，确认调试输出问题已解决。两份文件仍各只保留了第一组调用。你这次最值得练习的是把边界情况也留在程序里，让别人能直接重跑。

### 实测和评语

| 原题的输入和上限 | [你的 C++](../DAY44/clip.cpp) | [你的 Python](../DAY44/evidence.py) |
|---|---:|---|
| A、B、C、D，取 2 条 | 61160 毫秒 | `['办理指南', '窗口公告']` |
| B、D，最多 3 条 | 30 毫秒 | `['领卡须知']` |
| A、C，上限为 0 | 0 | `[]` |
| 空输入，上限为 2 | 0 | `[]` |

第一行是你的入口实际输出。其余三行是我调用你的原函数补测的。另对两门语言分别选 6 种记录，生成长度 0 到 4 的所有有序序列，允许重复，分别试上限 −1、0、1、2、3、5。每门共 `(1 + 6 + 36 + 216 + 1296) × 6 = 9330` 组，约定范围内全部通过。包含等长片段、时间倒置、空文字、无来源、缺元数据、重复来源等各自适用的情况。Python 输入保持不变。

**C++ 第 23–37 行**　你把 `limit` 当作剩余名额，只有真收下记录才减一。它按值传入，函数里减一不会修改调用者的整数。即使一段录音时长为零，它仍占一个合格名额。这个处理正确，不需要再设一个计数变量。

**Python 第 26–36 行**　你用剩余名额控制 `while`，读完输入靠 `break`。这能正确停止。原练习指定收够时执行 `break`，你交换了两种出口的分工。结果与停止时机正确，下面的示范补齐另一种写法。

再看原来的两行，中间省略了跳过分支。

~~~python
if choose_action(extract_evidence(hits[i])) != "answer":
    # 这里原来推进下标并跳过
    ...
results.append((extract_evidence(hits[i]))["source"])
~~~

实际跟踪第一组，提取顺序为 A、A、B、C、C。合格的 A 和 C 各提取了两次。把提取结果存在局部变量里，后面两次都用这个变量。下标也可以在取到记录后统一推进。示范复测为 A、B、C，**提取次数从 5 次变成 3 次**，两版都没有读 D。这是这组输入的函数调用次数，不能据此宣称整套系统快了多少。

<details>
<summary>DAY44 C++ 完整示范　保留你的剩余名额写法，补上四轮调用</summary>

~~~cpp
#include <iostream>
#include <string>
#include <vector>

struct Clip {
    int from_ms;
    int to_ms;
    std::string text;
};

Clip make_clip(int t0, int t1, std::string text) {
    return {t0 * 10, t1 * 10, text};
}

bool can_search(const Clip& clip) {
    return clip.from_ms <= clip.to_ms && !clip.text.empty();
}

int first_duration_ms(const std::vector<Clip>& clips, int limit) {
    if (limit <= 0) {
        return 0;
    }
    int total = 0;
    for (const Clip& clip : clips) {
        if (!can_search(clip)) {
            continue;
        }
        total += clip.to_ms - clip.from_ms;
        limit -= 1;
        if (limit == 0) {
            break;
        }
    }
    return total;
}

int main() {
    Clip a = make_clip(120, 235, "预约去哪办");
    Clip b = make_clip(10, 9, "时间倒置");
    Clip c = make_clip(0, 6001, "周末也能办吗");
    Clip d = make_clip(1, 4, "在几楼");
    std::cout << first_duration_ms({a, b, c, d}, 2) << '\n';
    std::cout << first_duration_ms({b, d}, 3) << '\n';
    std::cout << first_duration_ms({a, c}, 0) << '\n';
    std::cout << first_duration_ms({}, 2) << '\n';
    return 0;
}
~~~

可以像你一样先创建具名向量。示范的花括号临时创建一组输入。四行是 61160、30、0、0。

</details>

<details>
<summary>DAY44 Python 完整示范　每项只提取一次，下标只更新一次</summary>

~~~python
def extract_evidence(hit):
    metadata = hit.get("metadata", {})
    return {
        "content": hit.get("content", ""),
        "source": metadata.get("source", "")
    }


def choose_action(evidence):
    if not evidence["content"]:
        return "no_hit"
    if not evidence["source"]:
        return "check_source"
    return "answer"


def first_sources(hits, limit):
    results = []
    if limit <= 0:
        return results

    i = 0
    while i < len(hits):
        evidence = extract_evidence(hits[i])
        i += 1
        if choose_action(evidence) != "answer":
            continue
        results.append(evidence["source"])
        limit -= 1
        if limit == 0:
            break
    return results


a = {"content": "去一楼服务台", "metadata": {"source": "办理指南"}}
b = {"content": "可在线预约", "metadata": {}}
c = {"content": "周六也开放", "metadata": {"source": "窗口公告"}}
d = {"content": "在三楼领卡", "metadata": {"source": "领卡须知"}}
print(first_sources([a, b, c, d], 2))
print(first_sources([b, d], 3))
print(first_sources([a, c], 0))
print(first_sources([], 2))
~~~

`while` 检查还有没有下一项。`i += 1` 已经为下一轮准备好位置，不影响保存在 `evidence` 里的当前值。`break` 只负责收够退出。输出见上表。两份示范都通过了与原件相同的组合测试。

</details>

<details>
<summary>DAY44 五道概念题　逐题点评与参考答案</summary>

按你的[原回答](../DAY44/课后总结.md)评阅。题干已经改成直接问概念，回答原样保留，不用重答。

1. **遍历循环与条件循环。** 你抓住了“元素耗尽”和“条件不成立”两个自然结束条件。再补一句，两者都可能提前退出。这里的遍历特指范围循环，C++ 普通三段式 for 也能由条件控制。
2. **continue 与 break。** 判断正确，已经完成的修改都保留。跳过后，while 会先重新判断条件，未必一定执行下一轮。break 在循环中退出它所属的那一层。
3. **break 与 return。** 你关于收尾工作的解释成立。“函数后面的代码”容易引起误会。准确地说，return 结束当前函数本次调用，调用者从调用处接着运行。break 后仍可执行循环外、函数内的语句。
4. **模型、工具与智能体。** 分工正确。工具实际访问指定数据源，返回的是该次访问得到的结果。源数据可能过期，工具也可能失败，因此不能保证内容一定真实完备。
5. **根据反馈做决定。** 你准确指出现有信息不足。优先检查最影响结论的缺口，缺用户条件就追问，缺证据就补查，仍不足或已到上限就说明限制。预约和材料可以后续再补。

</details>

| 约定维度 | 这次的判断 |
|---|---|
| 概念理解 25 | 五题核心判断均正确，细化循环的下一步和工具结果的可信边界 |
| 代码正确性 30 | 两门的返回值都通过。Python 的退出分工与练习指定写法有差异，已给对照 |
| 独立分析与调试 20 | 已修正上次打印问题。未记录提示使用与独立用时，不能推断闭卷成绩 |
| 测试与边界 15 | 样例正确，个人文件都缺另外三次调用。教师补测不能抵作个人验证 |
| 表达与记录 10 | 能分别解释三类控制动作与职责。保留简洁写法，补可复现数据即可 |

按现有证据继续新课，独立性和本人换例待周测验证，不编造总分。

<a id="agent"></a>

## 1　AI Agent 第一课　下一步由谁决定

**教材定位**　Roberto Infante，[AI Agents and Applications](<../../Agent开发/AI Agents and Applications With LangChain, LangGraph, and MCP (Roberto Infante) .pdf>)，第 1 章 1.1.1–1.1.3。重点看书内第 7–10 页，即 PDF 第 35–38 页。第 7 页比较预设流程和运行时决策，第 8–9 页看对话，第 10 页图 1.5 看一次工具调用后的反馈。读完下面这段就能开始，不要求先读完整章。

### 1.1 三个概念的判断标准

| 概念 | 定义 | 你手里的医疗助手中可以观察什么 |
|---|---|---|
| 应用引擎与预设工作流 | 开发者预先规定主要步骤。可以有条件分支，也可以调用模型和外部工具 | [知识库查询函数第 38–65 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/.claude/skills/search-knowledge/script/search.py)按固定顺序取得知识库、检索、整理并返回结果 |
| 聊天机器人（Chatbot） | 通过多轮消息与用户交互，利用已有上下文理解后续输入 | [入口第 59–70 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/main.py)负责接收输入和退出。[消息初始化第 315–337 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py)在有会话和记忆时加入历史 |
| 智能体（Agent） | 围绕给定目标，允许模型在运行时选择下一步。程序负责执行获准的动作，把反馈交还模型，直到得到结果或满足停止条件 | [单个智能体的循环第 101–113 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py)调用模型，再依据响应决定走哪个分支 |

这三个概念可以出现在同一套系统里。**聊天描述人怎样与系统交互，智能体描述任务下一步怎样决定。** 一个固定工作流也能查数据库。判断有没有智能体行为，要看系统是否允许模型结合当前信息决定下一步。

### 1.2 同一个项目里的两条执行路径

这里的语言模型（LLM）接收消息和可选工具的说明。它可以返回普通文本，也可以提出一个带名称和参数的工具调用请求。**请求是模型发出的，实际查询由程序执行。** 先看数据，再看语法。

| 步骤 | 路径 A　缺少文档名 | 路径 B　指定文档名 |
|---|---|---|
| 用户提交 | 编号是什么？ | 门诊须知的文档编号是什么？ |
| 第 1 轮模型回复 | 文本“请指定文档。” | 工具请求，名称 `search_knowledge`，参数 `query="门诊须知"` |
| 程序动作 | 本次运行返回这句追问，等用户再次输入 | 执行查询，拿到 1 条结果，文档编号为 M-01 |
| 第 2 轮模型回复 | 本次没有第 2 轮 | 模型收到工具反馈，返回文本“M-01” |
| 计数 | 用户提交 1 次、模型 1 轮、工具 0 次 | 用户提交 1 次、模型 2 轮、工具 1 次 |

**验证范围**　我在本机单独运行了项目的 `AgentLoop.run`、状态管理、查询函数和工具消息构造。两次输入、模型回复、工具适配器和知识库数据由测试程序提供，关闭了可选校验和记忆。M-01 是虚构记录。表中轮数和工具次数来自真实循环的离线运行。它说明两条路径可以怎样走，无法证明线上模型会选对工具。

### 1.3 对着源码把一次请求走完

先认四个动作。`await` 在这里可先读成“等这一步完成并拿回结果”，本课不考异步语法。下面是同一函数的几个独立片段，省略中间逻辑并调整整体缩进，不能直接拼起来运行。

**① 让模型决定下一步。** [agent_loop.py 第 108–113 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py)把已有消息和可选工具说明一起交给模型。`llm_response` 保存本轮模型回复。

~~~python
llm_response: LLMResponse = await agent.llm_client.chat_with_tools(
    messages=messages,
    tools=tools_openai_format,
    tool_choice="auto",
    temperature=agent.config.get('temperature', 0.7)
)
~~~

**② 检查回复里有没有工具请求。** [第 129 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py)判断的是请求。后续还有次数限制与校验。通过检查后，[第 171–174 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py)才执行相应工具。

~~~python
if llm_response.has_tool_calls():
~~~

~~~python
tool_result = await agent.execute_tool(
    tool_name=tool_call.name,
    arguments=tool_call.arguments
)
~~~

**③ 把执行结果交回去。** [第 176–183 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py)把结果追加到消息中，再在第 195 行用昨天学过的 `continue` 重新进入循环判断。模型下次才能看见这份新资料。

~~~python
# 添加结果消息
messages.append(
    agent.llm_client.create_tool_message(
        tool_call_id=tool_call.id,
        tool_name=tool_call.name,
        result=tool_result
    )
)
~~~

**④ 本次运行结束。** 普通文本分支取出回答，完成必要处理后，[第 244–245 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py)保存结果并 `break`，第 304 行返回。路径 A 的追问也是一段文本，当前这次运行可以先结束。

~~~python
state.mark_completed(result)
break
~~~

[入口的循环](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/main.py)等用户的下一句话，[智能体的循环](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py)推进当前这一次任务。路径 B 只有一句用户输入，第二次调用模型时已经多了工具请求和工具结果，这就是反馈改变后续处理的具体位置。教材用框架讲解，本课对应的是项目自写的 Python 循环，无须安装 LangGraph。


<a id="numbers"></a>

## 2　C++ 和 Python 怎样算同一次除法

昨天 C++ 交回 **61160 毫秒**。换成秒，可以说“已经过去了 61 个完整的秒”，也可以说“实际经过 61.16 秒”。两种说法的用途不同。先确定要保留什么信息，再决定用哪种运算。

- **整数**适合保存条数、编号和整数毫秒。C++、Python 都用 `int` 表示整数，下面的小数在 C++ 用 `double`，在 Python 用 `float`。浮点数能表示小数，但许多十进制小数只能近似存储。
- **类型转换**改变数值参与运算时使用的类型。转换时机很重要。整数除法一旦去掉了小数部分，事后转成浮点数也找不回来。
- **比较**产生布尔值。`>` 表示严格大于，`>=` 包含相等。时间边界可以直接比较同单位的整数毫秒，避免提前截断。

| 计算目的 | C++ | Python |
|---|---|---|
| 两个整数直接相除 | `7 / 2` 得整数 3 | `7 / 2` 得浮点数 3.5 |
| 保留小数 | `7 / 2.0` 得 3.5 | `7 / 2` 得 3.5 |
| 只取整份，输入非负 | `7 / 2` 得 3 | `7 // 2` 得 3 |
| 负数时对照取整方向 | `-7 / 2` 得 −3，向零截断 | `-7 // 2` 得 −4，向下取整 |
| 严格大于和大于等于 | 结果类型 `bool`，真值 `true`，假值 `false` | 结果类型 `bool`，真值 `True`，假值 `False` |

今天练习的时间和数量均非负。负数行只为避免记成“这两个操作永远相同”。除法前先确认分母不为零。

<a id="cpp"></a>

## 3　C++　计算结果的类型什么时候确定？

[《C++ Primer Plus》第 6 版](<../../学习资料/C++/C++ Primer Plus, 6th edition (Stephen Prata).pdf>)第 3 章书内第 92–93 页、97–105 页。沿用昨天的变量、函数和输出，新增浮点数、运算时的类型转换和比较。

### 3.1 先看一个独立小程序

~~~cpp
#include <iostream>

int main() {
    int total = 7;
    int groups = 2;
    double late = total / groups;
    double divisor = groups;
    double early = total / divisor;
    bool above = early > 3;
    std::cout << late << ' ' << early << ' ' << above << '\n';
    return 0;
}
~~~

第一行输出 `3 3.5 1`。把 `total` 改为 6，输出 `3 3 0`。

1. `late` 的等号右侧先计算。两个整数相除得到整数 3，再存入 double，只能得到 3.0。默认输出会把 3.0 显示成 3。
2. `double divisor = groups;` 先把 2 转成浮点数 2.0。下一行除法有一个浮点操作数，另一个也会按浮点数参与运算，因此得到 3.5。已知分母固定为 2 时，可以直接写 `total / 2.0`。
3. `early > 3` 交回布尔值。`std::cout` 默认把真打印成 1，把假打印成 0。比较恰好相等时，`>` 为假，`>=` 为真。

### 3.2 回到 Whisper　这里为什么要用整数除法？

看 [common-whisper.cpp 第 182–189 行](../../whisper.cpp-master/examples/common-whisper.cpp)。这是时间戳格式化函数的开头，后续拼接显示文字的部分省略。

~~~cpp
std::string to_timestamp(int64_t t, bool comma) {
    int64_t msec = t * 10;
    int64_t hr = msec / (1000 * 60 * 60);
    msec = msec - hr * (1000 * 60 * 60);
    int64_t min = msec / (1000 * 60);
    msec = msec - min * (1000 * 60);
    int64_t sec = msec / 1000;
    msec = msec - sec * 1000;
~~~

`int64_t` 在这里是一种整数类型。`t` 是原始刻度，一个刻度是 10 毫秒。第 183 行和你之前的 `make_clip` 做了同类换算。后面先算有几个完整小时，再减掉这部分，接着算完整分钟和秒。

| 输入刻度 | 初始毫秒 | 完整分钟 | 剩余的完整秒 | 最后剩余毫秒 |
|---:|---:|---:|---:|---:|
| 99 | 990 | 0 | 0 | 990 |
| 100 | 1000 | 0 | 1 | 0 |
| 101 | 1010 | 0 | 1 | 10 |
| 6116 | 61160 | 1 | 1 | 160 |

我把这几行计算单独编译运行，换成打印三个中间量，得到上表。完整时间戳需要分别保留分钟、秒和毫秒，整数除法恰好能取整份。**你的作业要显示总秒数**，61160 毫秒对应 61.16 秒。不能拿项目里扣掉整分钟之后的 `sec` 当总秒数。

<a id="python"></a>

## 4　Python　平均值、整份数和没有数据

教材对照《Python 编程：从入门到实践》第 3 版第 2、5 章。复用昨天的函数、条件和列表。今天新学两种除法、布尔结果，以及用 `None` 表示当前没有可用数值。

### 4.1 同一个小例子

~~~python
def compare(total, groups):
    if groups <= 0:
        return None
    average = total / groups
    whole = total // groups
    return [average, whole, average > 3]

print(compare(7, 2))
print(compare(6, 2))
print(compare(0, 2))
print(compare(7, 0))
~~~

| 输入 | 输出 | 原因 |
|---|---|---|
| 7 和 2 | `[3.5, 3, True]` | 平均值与整份数不同 |
| 6 和 2 | `[3.0, 3, False]` | 真除法保留浮点类型，相等不满足严格大于 |
| 0 和 2 | `[0.0, 0, False]` | 有两组，总量确实为零 |
| 7 和 0 | `None` | 没有分母可用，提前返回，没有执行除法 |

`None` 是 Python 表示“没有值”的特殊对象。它和数值 0 含义不同。需要区分两者时可以用 `value is None`，它只在这个值确实是 `None` 时成立。若用 `if not value`，零也会进入同一分支。

### 4.2 医疗助手里的真实指标　平均分摊时间

看 [memory/session_summary.py 第 200–216 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/memory/session_summary.py)。先读第 201 行，再看下面循环中的第 215 行。下列片段仅调整共同缩进。

~~~python
total_time = (end_time - start_time).total_seconds()

# 提取 Agent 参与信息
agents_participated = []
for agent_id, contributions in shared_context.agent_contributions.items():
    tool_calls = sum(
        1 for c in contributions
        if c.result.get('success', True)
    )
    agents_participated.append(AgentParticipation(
        agent_id=agent_id,
        role="worker",
        subtasks_handled=[c.subtask_id for c in contributions],
        tool_calls=tool_calls,
        execution_time=total_time / len(shared_context.agent_contributions)
    ))
~~~

- `total_seconds()` 把这次任务从开始到结束的时间差换成秒。`agent_contributions` 在这里按参与者编号组织记录，`len(...)` 数的是参与者条目。
- 暂时跳过统计子任务的几行，只读 `execution_time=...`。它把总秒数平分给每个参与者。我用同一段计算和虚构的 5 秒时间差复测，1 个参与者分到 5.0 秒，2 个各分到 2.5 秒。
- 没有参与者时循环不执行，所以没有生成参与记录，也不会做除零运算。练习里你会把除法抽到单独的函数中，必须自行检查分母。
- 这里给出的是**按人数均摊的估算**。仅凭这行除法无法知道每个智能体实际跑了多久。前面统计的模型轮数、工具次数、这里的参与者数，各自有不同含义。

<a id="work"></a>

## 5　今日作业

同一个要求贯穿两门语言。**先用原始精度判断，再按需要展示整份和小数。** 不需要接入真实模型。保留表中各组调用，不要求截图或把输出抄进理论页。

### 5.1　[C++ 练习](clip.cpp)

从 DAY44 复用头文件、`Clip`、`make_clip`、`can_search`、`first_duration_ms`。不复用旧 `main`。新增以下三个小函数，再写新的入口。每个函数只负责一次计算，函数外显示。

| 接口 | 输入与结果 |
|---|---|
| `int whole_seconds(int total_ms)` | 输入已换算好的非负整数毫秒，交回完整秒数 |
| `double total_seconds(int total_ms)` | 同一输入，交回带小数的总秒数。不提前取整，浮点表示仍有精度限制 |
| `bool over_one_second(int total_ms)` | 判断原时长是否严格超过 1 秒，保留边界精度 |

先让昨天的四条记录和上限 2 产生 61160，**只调用一次**原统计函数，把同一份结果交给三个新函数。其余四组可以直接给毫秒，999 和 1001 是专门测试边界的数值，不需要用 Whisper 的 10 毫秒刻度来构造。

| 输入毫秒 | 完整秒 | 小数秒 | 超过 1 秒 |
|---:|---:|---:|---:|
| 61160 | 61 | 61.16 | 1 |
| 999 | 0 | 0.999 | 0 |
| 1000 | 1 | 1.0 | 0 |
| 1001 | 1 | 1.001 | 1 |
| 0 | 0 | 0.0 | 0 |

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY45
clang++ -std=c++17 -Wall -Wextra -Wpedantic clip.cpp -o /tmp/ccy_day45_clip && /tmp/ccy_day45_clip
~~~

### 5.2　[Python 练习](timing.py)

用医疗助手的均摊公式写一个单独的小函数 `timing_stats(total_ms, agent_count)`。为了和 C++ 比较，本题统一使用整数毫秒。原项目保留秒，不改动原代码。

- 第一个参数是非负整数总毫秒数，第二个是整数参与者数量。人数小于等于 0 时，整个函数直接返回 `None`。
- 否则交回一份新字典。`average_ms` 存带小数的平均毫秒，`whole_ms` 存向下取整的平均毫秒，`over_one_second` 表示平均用时是否严格超过一秒。
- 对照昨天重复提取的问题，平均值算一次，保留这个变量参与比较。不要用已去掉小数的数值作阈值判断。由调用处打印下列五组结果。

| 总毫秒 | 人数 | average_ms | whole_ms | over_one_second |
|---:|---:|---:|---:|---|
| 5000 | 2 | 2500.0 | 2500 | True |
| 2000 | 2 | 1000.0 | 1000 | False |
| 2001 | 2 | 1000.5 | 1000 | True |
| 0 | 2 | 0.0 | 0 | False |
| 5000 | 0 | 整体返回 None | — | — |

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY45
python3 timing.py
~~~

<details>
<summary>卡住 10 分钟时再看　用最小输入定位</summary>

- C++ 的 1001 毫秒被显示成 1，先看除号左右两边在做除法时是什么类型。
- Python 的 2000 和 2001 毫秒在两人均摊时判断相同，先看比较用的是哪个值。总时长为零与人数为零也要各跑一次。
- 每个入口保留全部测试调用即可。可用临时输出排错，交作业时只保留需要核对的结果。

</details>

### 5.3　理论与收尾

[课后总结](课后总结.md)只含今天的六道知识点短答，C++、Python、AI Agent 各两道，无需读例子、背行号或贴代码。

时间很少时，先做 1000 与 1001 毫秒的 C++ 对照、2001 毫秒分给 2 人与 0 人的 Python 对照，再读第 1 节两条路径，其余留待复测。下一课把多条记录放到序列里，Agent 从这些消息中分清用户、助手和工具的角色。

[本周](../2027第一周学习计划.md#d3) · [月计划](../2027第一个月学习计划.md#w1) · [总方案](../2027实习与校招准备方案.md#book) · [总约定](../学习与授课总约定.md)
