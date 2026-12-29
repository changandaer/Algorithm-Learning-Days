# DAY42｜函数之间到底应该传什么？

**第一周 · 第二天 · 90 分钟**　[上次讲评](#review) · [C++](#cpp) · [Python](#python) · [Agent 实验](#agent) · [复测](#tests) · [课后短答](课后总结.md)

假设一份指南写着“去一楼服务台”。手机屏幕窄，你暂时关掉了资料名。再过一秒，用户点击“查看出处”。**程序手里还有没有这份指南的名字？** 如果在第一步就只留下“去一楼服务台”这几个字，后面的函数再聪明也找不回来。

今天的主干是函数分工和返回值。**把一件工作拆给两个函数。第一个函数交回一条可继续处理的记录，第二个函数拿着它作判断，最外层才打印。**

~~~text
                 整理数据               再根据数据作决定
C++    原始片段 ── make_clip ───────→ Clip ──────→ can_search ─────→ 可否进入查询
Python 原始命中 ── extract_evidence → 证据字典 ───→ choose_action ──→ 可以引用 / 待核 / 无内容
~~~

**交付**　[clip.cpp](clip.cpp) 和 [evidence.py](evidence.py) 各写两个短函数及调用，再完成 [五个短答](课后总结.md)。两个程序分别运行，中间用同一个问题手动对照。今天不重写昨天的显示函数，不学新的拼接技巧，不装依赖。

<a id="review"></a>

## 先看 DAY41 的讲评　5 分钟

你在 [draft.cpp 第 10–14 行](../DAY41/draft.cpp) 能用 `main` 接住函数交回的结果，在 [evidence.py 第 2–7 行](../DAY41/evidence.py) 能读出正文与出处。**最值得保留的是你已经会让调用者拿到结果。** 今天把调用者从“打印机”换成“还要做一次判断的函数”。

我用 C++17 编译运行了原程序，用 Python 3 运行了原脚本，又在临时副本中直接调用两个函数，检查了 10 组合法时间输入和开关组合、8 组资料输入和开关组合，另做了一次错误调用。老师的加测和你本人留下的验证记录分开看。下面挑最能解释问题的几组。

| 输入 | 你的实际返回 | DAY41 要求 | 从哪里查 |
|---|---|---|---|
| `time_tag(120, 235)` | `[120-235 ms]` | `[1200-2350 ms]` | 第 22–23 行把原刻度直接转成文字，少了数值换算 |
| `time_tag(0, 5, false)` | `warning` | `[0-50]` | 第 21 行把显示选项和合法性放进了同一个条件 |
| `time_tag(10, 10)` | `warning` | `[100-100 ms]` | 题目允许起止相等，严格大于挡住了等号 |
| 给“办理指南”，开关默认 | `去一楼服务台[办理指南]` | `去一楼服务台 [办理指南]` | 输出会随资料名变化，读字段这一步对了。方括号前少一个空格只是格式问题 |
| 同一条记录，`show_source=False` | `去一楼服务台[办理指南]` | `去一楼服务台` | 函数接到了开关，函数体从未根据它作选择 |
| 来源键省略 / 值为空串 | `去一楼服务台[来源待核]` / `去一楼服务台[]` | 都是 `去一楼服务台 [来源待核]` | `get` 的默认值只补缺键，无法替换已有的空字符串 |

**一个对照就能抓住两处开关错误。** 固定一条有效输入，只把开关从开切到关。C++ 的时间仍然有效，Python 的来源仍保存在输入字典里。两者都只该改变呈现方式。如果需要再解析屏幕上的文字才能知道有没有来源，说明下一步拿到的数据还不够。

<details>
<summary>DAY41 · C++ 示范答案和评语</summary>

~~~cpp
#include <iostream>
#include <string>

std::string time_tag(int t0, int t1, bool with_unit = true) {
    if (t0 < 0 || t1 < t0 || t1 > 60000) {
        return "warning";
    }

    const int from_ms = t0 * 10;
    const int to_ms = t1 * 10;
    std::string label = "[" + std::to_string(from_ms) + "-" + std::to_string(to_ms);
    if (with_unit) {
        label += " ms";
    }
    return label + "]";
}

int main() {
    std::cout << time_tag(120, 235) << '\n';
    std::cout << time_tag(120, 235, false) << '\n';
    std::cout << time_tag(0, 5, false) << '\n';
    std::cout << time_tag(10, 10) << '\n';
    return 0;
}
~~~

先排除不合法的范围，再把原始刻度换为毫秒，再决定标签长什么样。`t0` 非负、`t0 <= t1`、`t1 <= 60000` 三个条件一起就能约束两个端点。`warning` 是为保留你原来超范围处理方式的扩展，DAY41 原题只考合法输入。`+=` 在这里把文字接到字符串末尾。`<string>` 显式提供字符串接口。

用你习惯的 `std::cin` 也可以，输入方式不扣分。如果继续从键盘读，先确认读到了两个整数再调用。你的 `main` 只走默认值，所以我额外直接调用了显式 `false` 分支。示范中的四次调用依次输出 `[1200-2350 ms]`、`[1200-2350]`、`[0-50]`、`[100-100 ms]`。

</details>

<details>
<summary>DAY41 · Python 示范答案和评语</summary>

~~~python
def format_hit(doc, *, show_source=True):
    content = doc["content"]
    if not show_source:
        return content

    source = doc.get("source", "")
    if not source:
        source = "来源待核"
    return f"{content} [{source}]"


a = {"content": "去一楼服务台", "source": "办理指南"}
b = {"content": "去一楼服务台", "source": "服务手册"}
print(format_hit(a))
print(format_hit(b))
print(format_hit(a, show_source=False))
print(format_hit({"content": "去一楼服务台"}))
print(format_hit({"content": "去一楼服务台", "source": ""}))
~~~

你正确地写出了仅限关键字的参数，换“服务手册”也能跟着改，八次加测都没有改动输入字典。正文是题目保证的必填字段，来源才可能缺失，不能用“来源待核”替代正文。这里让关闭展示时直接交回正文。若打开，再把缺来源和空来源归到同一个展示分支。

这两份示范我都另行编译或运行过。10 个 C++ 返回值、8 个 Python 返回值和输入保持检查均符合原约定。今天不要求重抄。

</details>

<details>
<summary>DAY41 · 五道理论题的参考回答与五项评价</summary>

[原短答页](../DAY41/课后总结.md)的五个位置都还空着。以下是老师的参考，不冒充你的作答，不需要补抄。

1. `125` 是刻度，换算为 1250 毫秒。`offsets.from` 已经是毫秒，不能再乘 10。你原函数接收 `0,5,false` 实测返回 `warning`，修正后才是 `[0-50]`。
2. `std::string result = time_tag(t_0, t_1);` 把结果交给 `main`。它可以把原文接在后面，也可以交给别的函数。只向终端打印，调用者拿不到这段返回文字。
3. 默认值由函数定义中的 `show_source=True` 决定。原件省略开关与显式关掉都显示 `去一楼服务台[办理指南]`。修正后分别为 `去一楼服务台 [办理指南]` 与 `去一楼服务台`。
4. 我在本机实测得到 `TypeError: format_hit() takes 1 positional argument but 2 were given`。参数匹配时就失败了，函数体没有运行。`*` 后的参数如果传入，必须写出名字。
5. 你的 `format_hit` 会随来源改变。原 `format_results` 在两次输入时都只写结果编号和正文。`formatted_results` 里的每条记录仍有来源，但 `answer` 没带上，工具也没有把原列表单独交回。模型只看这条工具消息无法分辨两份资料。

| 评价项 | 目前的证据 |
|---|---|
| 概念理解 25 | 能定义函数、接住结果。单位、判断与显示的职责需要再练，理论口述待验 |
| 代码正确性 30 | 两个入口能跑。上表的单位与开关错误影响结果。空格单列为格式问题 |
| 独立分析与调试 20 | 没有提示使用或自主排错记录，保留待验 |
| 测试、边界与复杂度 15 | 原入口各留了一类调用。老师的换例不足以证明已独立覆盖。原题没有要求额外复杂度报告 |
| Git 记录与表达 10 | 能看出函数边界，尚未见这次短答或复测说明。无需为评分另开报告 |

本次按部分提交记录，暂不给总分。你已具备学习下一步的基础。DAY42 在新的任务里检验这些薄弱点。

</details>

<a id="cpp"></a>

## 1　C++　用一条记录返回多个相关的值　25 分钟

### 从你写过的代码接过来

[DAY40 的 `split_views`](../DAY40/C++练习/frame_input.cpp) 把多张图交回去，`main` 再取实际张数。你已经用过结构体和返回值。现在把这两个动作连起来，再多走一步，让**另一个函数**负责检查第一步交回的东西。这对应[《C++ Primer Plus》第 6 版](<../../学习资料/C++/C++ Primer Plus, 6th edition (Stephen Prata).pdf>)第 7 章结构体参数与返回值、第 8 章引用参数。

### 老师的例子　一间教室还剩多少座位

如果第一个函数只交回 `"还剩2座"`，下一个函数判断能否坐下 3 个人，就得从文字里重新抠数字。先把容量和已坐人数一起保存，事情会简单得多。

~~~cpp
#include <iostream>

struct Room {
    int capacity;
    int occupied;
};

Room read_room(int total, int used) {
    return Room{total, used};
}

int seats_left(const Room& room) {
    return room.capacity - room.occupied;
}

int main() {
    Room a = read_room(30, 28);
    int free_seats = seats_left(a);
    std::cout << free_seats << '\n';
}
~~~

| 执行到哪里 | 这时能拿到什么 |
|---|---|
| `read_room(30, 28)` | `total` 是 30，`used` 是 28 |
| `return Room{total, used};` | 按成员声明顺序构造一份 `Room`。容量 30，已坐 28。返回的是一个对象，里面装着两个整数 |
| `Room a = …` | 第一个函数结束，调用方的 `a` 仍然有效。它接住了返回的对象 |
| `seats_left(a)` | `const Room& room` 表示借用调用方的对象，通过这个参数只读。`room.capacity` 取容量，`room.occupied` 取已坐人数 |
| `return …` | 第二个函数交回整数 2。若换成 `read_room(30, 30)`，就交回 0 |

注意两个函数前面写的类型不同。第一个要给下游保留一份记录，所以交回 `Room`。第二个只负责算剩余数，所以交回 `int`。以后设计一个函数，先想**调用它的人下一步要干什么**。

### 真实项目　Whisper 内部保留了什么

**看记录。** [src/whisper.cpp 第 442–452 行](../../whisper.cpp-master/src/whisper.cpp) 定义了一段转写的内部结构。

~~~cpp
struct whisper_segment {
    int64_t t0;
    int64_t t1;

    std::string text;
    float no_speech_prob;

    std::vector<whisper_token_data> tokens;

    bool speaker_turn_next;
};
~~~

今天用前三个成员。`t0` 和 `t1` 记录起止刻度，`text` 存原文。这让“取哪段去回放”和“提取哪句话去检索”可以共用一份记录。后面是概率、词元和说话人信息，暂时跳过。

**看消费者。** [cli.cpp 741-750](../../whisper.cpp-master/examples/cli/cli.cpp) 中，命令行程序用同一编号 `i` 通过公开接口取回这段的信息。下面摘取三次读取及随后写出的调用。

~~~cpp
const char * text = whisper_full_get_segment_text(ctx, i);

const int64_t t0 = whisper_full_get_segment_t0(ctx, i);
const int64_t t1 = whisper_full_get_segment_t1(ctx, i);

start_obj(nullptr);
times_o(t0, t1, false);
value_s("text", text, !params.diarize && !params.tinydiarize && !full);
~~~

这里 `ctx` 可以先理解成保存这次识别结果的对象，`i` 选中其中一段。`times_o` 处理时间，`value_s` 单独保存原文。今天不用手写指针、模型接口或 JSON。继续跟到 [cli.cpp 699-707](../../whisper.cpp-master/examples/cli/cli.cpp)，其中两行负责把数字交给输出文件。

~~~cpp
value_i("from", t0 * 10, false);
value_i("to", t1 * 10, true);
~~~

我提取了你这份源码里的时间函数和 JSON 输出片段，传入 `120, 235`，得到了下面两组值。这里没有做语音识别。

~~~text
timestamps    from = 00:00:01,200    to = 00:00:02,350
offsets       from = 1200            to = 2350
~~~

**今天你自己定的边界**　Whisper 内部保留刻度。你的程序在建立 `Clip` 时换算为毫秒，字段名明确写出 `_ms`。后面的函数直接用这些数字，不再换算。`can_search` 是个人练习新增的判断，Whisper 原库不替你的资料助手决定是否检索。

### 合上示范，打开 [clip.cpp](clip.cpp)

直接用 `<iostream>` 和 `<string>`，样本写在 `main`，无须键盘解析。在本课的输入范围内用 `int` 即可。

| 谁负责 | 自己写的接口与结果 |
|---|---|
| 保存记录 | 定义 `Clip`，依次含两个整数 `from_ms`、`to_ms` 和字符串 `text`。三者属于同一段录音 |
| 整理 | `Clip make_clip(int t0, int t1, std::string text)`。两个输入都是 0–60000 的原始刻度，可能前后颠倒。保留原文与换算后的两个值，哪怕输入倒置也不偷偷交换它们 |
| 判断 | `bool can_search(const Clip& clip)`。起点不晚于终点且文字非空，才允许把问题送到下一步。相等允许。今天只考空串 `""`，不处理全空格。`clip.text.empty()` 在空串时为真，`!` 取反 |
| 调用 | `main` 里接住第一步交回的对象，把这个对象传给第二步，再打印起点、终点、文字和判断。`std::cout` 默认把布尔真、假打印成 1、0 |

**先跑一组。** 传入 `120, 235, "预约去哪办"`。应观察到 `1200 2350 预约去哪办 1`。看到它后进入 Python。重点是下一个函数确实拿到了前一个函数的结果。仅在屏幕上打印相同答案而没有传对象，数据传递这一项仍待验。

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY42
clang++ -std=c++17 -Wall -Wextra -Wpedantic clip.cpp -o /tmp/ccy_day42_clip &&
/tmp/ccy_day42_clip
~~~

<details>
<summary>卡住再看　C++ 只定位到你出问题的那一步</summary>

先让 `main` 只打印第一步交回的两个数字。若仍是 120 和 235，先检查转换函数。若已经是 1200 和 2350，判断结果却错了，就只看第二个函数。`Room` 例子里的 `a` 与 `room` 是同一次调用中调用者和参数各自使用的名字，不需要相同。

</details>

<a id="python"></a>

## 2　Python　同一份记录可以支持几个不同的决定　25 分钟

### 沿着同一个例子，再多走一步

接着《Python 编程：从入门到实践》第 8 章的函数返回值。你已经能用字典读字段。现在把它当成两个函数之间的约定。第一个函数要保证交回哪些字段，第二个函数才不必重新了解原始输入？

~~~python
def room_from(row):
    return {"capacity": row["total"], "occupied": row["used"]}

def admission(room, group_size):
    free_seats = room["capacity"] - room["occupied"]
    if free_seats >= group_size:
        return "可以进入"
    return "需要等候"

a = room_from({"total": 30, "used": 28})
print(admission(a, 2))
print(admission(a, 3))
~~~

第一次返回 `可以进入`，第二次返回 `需要等候`。同一份 `a` 给两个调用使用。以后教务系统把 `used` 改名，只需调整读取原记录的那个函数。只要交出的记录仍有 `capacity` 和 `occupied`，做判断的函数不必跟着改。

### 真实项目　医疗助手的工具在哪一步改变了数据形状

找到医疗助手的 [search.py 第 42–57 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/.claude/skills/search-knowledge/script/search.py)。`kb.search` 返回检索结果列表。先盯住其中一条。下面保留了真实的整理代码。

~~~python
formatted_results = []
for doc in results:
    formatted_results.append({
        "title": f"关于{doc['metadata'].get('disease', query)}的医学信息",
        "content": doc["content"],
        "source": doc["metadata"].get("source", "医学知识库"),
        "score": doc["score"],
        "type": doc["metadata"].get("type")
    })
~~~

先用手指沿 `source` 这一行走。原文档把附加信息放在 `metadata` 里。上一课的 `format_hit` 收到的已经是整理后的记录。今天再往上游走一步，**让你自己完成这次整理**。

~~~text
原始命中   {"content": "去一楼服务台", "metadata": {"source": "办理指南"}}
                                   ↓ 提取
一条证据   {"content": "去一楼服务台", "source": "办理指南"}
                                   ↓ 判断
动作       answer
~~~

这里为教学省去了标题、分数和类型。`metadata` 也是一个字典。举个不同的例子，`row = {"info": {"floor": 2}}` 时，`row["info"]` 得到内层字典，继续读取 `["floor"]` 才得到 2。对于可能缺失的内层字典，可以用 `row.get("info", {})`。若 `row` 是空字典，这一步得到 `{}`，仍可继续用 `.get`。本课约定出现的嵌套字段一定是字典。

看原工具如何交付结果。[search.py 59-65](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/.claude/skills/search-knowledge/script/search.py) 中有下面这一段。

~~~python
if formatted_results:
    return {
        "answer": format_results(formatted_results),
        "total_found": len(formatted_results),
        "query": query
    }
~~~

这里有两层返回。`format_results` 交回一段文字。外层 `search_knowledge` 把这段文字、条数、问题放进新字典。内层列表中即使保留了具体来源，外层调用者也拿不到那份列表。你昨天的展示函数能让人看见来源。今天让**程序也能单独检查来源**。

### 合上示范，打开 [evidence.py](evidence.py)

只接一条模拟记录。输入是下表给出的字典，不调用真实数据库。`{}` 在这个小程序里代表零条命中。实际项目中检索器返回列表，零命中是 `[]`，这部分明天再接。

| 谁负责 | 自己写的接口与结果 |
|---|---|
| 整理 | `extract_evidence(hit)` 接收上述原始命中，交回一个**新字典**。总有 `content` 和 `source` 两个键，缺失的值用空串。正文和来源如果提供，都是字符串。原输入保持不变 |
| 判断 | `choose_action(evidence)` 只读第一步交回的两个字段。没有正文，交回 `"no_hit"`。有正文但没有具体来源，交回 `"check_source"`。两者都有，交回 `"answer"` |
| 调用 | 在函数外接住整理后的记录，打印这份记录，再把它交给判断函数并打印动作。今天不写格式化开关，不要求使用某种特定的字典写法 |

**先跑一组。** 按上图传入“办理指南”的记录，检查返回的两个字段与动作。字典的键顺序和引号样式不计分。假如原记录没有具体来源，今天先留下空串，别提前填“来源待核”或“医学知识库”。它们都是非空文字，会让后续的简单检查误认为已拿到出处。

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY42
python3 evidence.py
~~~

<details>
<summary>卡住再看　Python 先把两个函数分开测</summary>

如果出现 `KeyError: 'metadata'`，看看输入是否就是空字典。若判断意外变成 `answer`，先打印判断函数接到的来源值。有时它已被上游写成了一个非空提示。还可以把上图中间那份字典直接交给第二个函数，区分出错的是整理还是判断。

</details>

<a id="agent"></a>

## 3　Agent 实验　相同的问题，什么时候可以继续？　15 分钟

在整个助手里，你今天做的两次决定分别发生在检索前和检索后。

~~~text
转写结果 → 能否作为问题？ → 人工确认 → Agent 请求工具 → 取回证据 → 该怎样回应？
   C++       can_search                   固定回放           Python choose_action
~~~

原项目 [agent_loop.py 171-183](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py) 先调用工具，接住 `tool_result`，再把它交给消息构造函数。这和你刚写的两个程序用了相同的组织方式。

~~~python
tool_result = await agent.execute_tool(
    tool_name=tool_call.name,
    arguments=tool_call.arguments
)
~~~

紧接着在同一段中，可以看见第二个函数的调用。

~~~python
agent.llm_client.create_tool_message(
    tool_call_id=tool_call.id,
    tool_name=tool_call.name,
    result=tool_result
)
~~~

`await` 暂时读成“等工具执行完，拿到结果”。只看最后的 `result=tool_result`。左边是下一个函数约定的参数名，右边是上一步实际拿到的对象。这一行把两步连起来。[llm_client.py 228-233](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/llm_client.py) 最后把 `result` 序列化为消息内容。要让消息带上独立的证据字段，前一层就得把证据交回来。

### 用一条请求做四次实验

打开两个终端，或在同一终端依次运行。第一轮先用 C++ 的有效输出，人工确认问题文字是“预约去哪办”。然后在 Python 中分别给出下面的三份模拟结果。最后只改变 C++ 文字，观察这一次是否还需要检索。

| 轮次 | C++ 输入 | Python 拿到的原始记录 | 预期行为 |
|---|---|---|---|
| A | `120, 235, "预约去哪办"` | `{"content":"去一楼服务台","metadata":{"source":"办理指南"}}` | 可提交，返回 `answer` |
| B | 和 A 相同 | `{"content":"去一楼服务台","metadata":{}}` | 正文仍在，来源为空，返回 `check_source` |
| C | 和 A 相同 | `{}` | 提问本身有效，工具没有命中，返回 `no_hit` |
| D | `120, 235, ""` | 这轮不传数据 | `can_search` 为假，流程在请求工具前就停下 |

**最值得对照的是 C 和 D。** C 发出过请求，D 连有效问题都没有。如果两个界面最后都只显示“没有答案”，下次排查时就要回到中间结果，找到执行到了哪一步。今天通过手动顺序演示，不要求 C++ 自动启动 Python。

<details>
<summary>做完再对照　师兄项目现在如何处理这几种情况</summary>

我在独立测试中运行了原版 `search_knowledge`、`format_results` 与 `create_tool_message`，用固定检索结果替代知识库，手动传递工具返回值，没有启动模型。给相同的正文和 0 分，来源分别用“办理指南”“服务手册”和缺键三种输入。原函数整理后分别存着两个不同的名字和默认的“医学知识库”，但三次交给消息构造函数的答复都是同一句，其他字段也一样。若检索器交回空列表，工具才走零命中的处理。

今天的三种动作是为练习新设计的规则，原项目没有这三个同名状态。`answer` 只表示具备演示所要求的两个字段。真实应用还要核对资料与问题是否相关、原文是否支持回答、资料是否可信。一个非空来源名无法验证这些事。

</details>

<a id="tests"></a>

## 4　课后代码题　改输入，不换程序　10 分钟

今天没有第三个新工程。保留 A–D 的调用证据，再各做下面的一组对照。只在原来的两个文件里新增测试调用。

| 文件 | 不变的部分 | 换一次输入 | 应观察到的结果 |
|---|---|---|---|
| [clip.cpp](clip.cpp) | 文字均是“在哪里”，起点刻度为 10 | 终点先给 10，再给 9 | 前者的两个字段都是 100 毫秒，可以查。后者是 100、90，不可查，两个数字保持原顺序 |
| [evidence.py](evidence.py) | 正文均为“去一楼服务台” | 先让 `metadata` 里有空字符串来源，再给一条完全没有 `metadata` 的记录 | 两次都能保留正文，都返回 `check_source`，原输入未被改写 |

**怎么自查**　想象把最外层打印语句先拿掉。若剩下的函数仍然能把一份记录交给下一步，并能用新数据跑出不同决定，今天的主干就练到了。若只能看到最后一句话，把每个函数刚返回时的对象各打印一次，定位首次变化。格式不用完全一样。

## 5　收尾　10 分钟

[打开课后总结，完成五个短答](课后总结.md)。只留实际输出和最短解释。不要求另建报告。提交时保留两份代码、正常与换例调用、短答。一天只做了一部分也可以按现状交，我会把代码正确性、目标覆盖和独立验证分开看。

**只剩 25 分钟时**　各用 8 分钟写出一门语言的一次函数接力，用 6 分钟跑 A、B 两组，3 分钟留下一个真实输出和卡点。其余部分保留待验。今天能清楚解释“前一个函数交了什么、下一个函数用它做了什么”就有进展。

**下一次接着用。** 一次录音有三段，第一段为空，后两段正常。DAY43 会复用今天的判断函数，学习在一批数据中如何保留每条记录原来的编号，不再从头背列表和向量。

[第一周计划](../2027第一周学习计划.md#d2) · [月计划](../2027第一个月学习计划.md#w1) · [主干与枝干](../2027实习与校招准备方案.md#tree) · [学习与授课总约定](../学习与授课总约定.md)
