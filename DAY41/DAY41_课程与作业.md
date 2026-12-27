# DAY41｜录音里哪一句，回答依据哪份资料？

**第一周 · 第一天　90 分钟**　[时间标签](#cpp) · [来源开关](#py) · [Agent 实验](#agent) · [换输入复测](#retest) · [课后总结](课后总结.md) · [DAY40 讲评与答案](#day40-answers)

有人用语音问“预约去哪办”。助手回答“去一楼服务台”。用户紧接着问了一句，“你说的这句话，能让我回去核对一下吗？”

你有两种核对方法。想听清用户说了什么，需要定位**录音时间**。想知道助手凭什么这样回答，需要定位**资料出处**。今天让两段程序分别提供这两样信息。

~~~text
C++       [1200-2350 ms]    ← 录音里提问的时间段
Python    去一楼服务台 [办理指南]    ← 答复和它的来源
~~~

上面的箭头和说明不用打印。资料是虚构的。今天用固定的转写刻度和检索记录，两份程序分别运行。无需麦克风、模型权重、数据库、API 密钥，也不用把两个程序接在一起。

| 用时 | 做什么 | 到这一步就停 |
|---|---|---|
| 0–5 分钟 | 打开两份原码，认清输入 | 能分清时间和出处 |
| 5–30 分钟 | C++ 学字符串返回值，读 Whisper 的两种时间表示 | 在 [draft.cpp](draft.cpp) 跑出一个时间标签 |
| 30–55 分钟 | Python 主学仅限关键字参数，读资料工具 | 在 [evidence.py](evidence.py) 跑出带来源的答复 |
| 55–70 分钟 | 换资料名，比较原工具和你的输出 | 找到来源在哪一步消失 |
| 70–80 分钟 | 在原文件里换输入 | 关掉显示开关，确认数值和正文没变 |
| 80–90 分钟 | [完成五个短答](课后总结.md) | 每题一两句，保留真实输出 |

<a id="review"></a>

## 1　开课先接回你已经会的东西

你在 [DAY40 的 main.cpp 第 14–18 行](../DAY40/C++练习/main.cpp) 已经写过先接住函数返回的结果，再决定打印什么。原件复跑得到 `0 3` 和 `2 2`。其中 `3` 来自构造参数，`0` 来自本次实际结果。今天把这个习惯带过来，先看手里拿到了什么，再看最后显示了什么。

同样的数字在不同位置有不同含义。15 个元素的最后一个下标是 14，而今天的 `t = 15` 表示 15 个时间刻度，直接换算，**不减 1**。其余旧题放在文末，今天不再写图像程序。

先在编辑器里打开两个入口，各看一眼标出的字段。暂时跳过外层循环和模型代码。

- [Whisper 的 cli.cpp 第 741–750 行](../../whisper.cpp-master/examples/cli/cli.cpp)　同一个片段有 `text`、`t0` 和 `t1`，分别代表文字、起点和终点。
- [医疗助手的 search.py 第 49–57 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/.claude/skills/search-knowledge/script/search.py)　同一条检索结果有 `content` 和 `source`，分别代表正文和出处。

打开终端，先进入今天的目录。下文命令都在这里执行，代码直接写入两个留白文件。

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY41
~~~

<a id="cpp"></a>

## 2　C++　怎样让函数交回一段可以继续用的文字

### 先学一个小例子

沿用[《C++ Primer Plus》第 6 版](<../../学习资料/C++/C++ Primer Plus, 6th edition (Stephen Prata).pdf>)第 7 章的字符串参数与返回值、第 8 章的默认参数。你在 [DAY29](../DAY29/03_C++应用_重载与默认参数.cpp) 写过默认值，今天主要学 **`std::to_string` 和字符串拼接**。

假设要在界面显示一共有几段录音。下面是老师的例子，和你的作业用不同的输入与输出。看懂后合上例子，再写自己的函数。

~~~cpp
#include <iostream>
#include <string>

std::string segment_count(int count) {
    std::string digits = std::to_string(count);
    return "共" + digits + "段";
}

int main() {
    std::string label = segment_count(12);
    std::cout << label << '\n';
    std::cout << segment_count(0) << '\n';
}
~~~

| 代码里的动作 | 传入 12 时发生什么 | 换成 0 时 |
|---|---|---|
| `std::string segment_count(int count)` | 收一个整数，约定交回字符串 | 仍然交回字符串 |
| `std::to_string(count)` | 把整数 12 写成两个字符 `"12"`，原数字仍是 12 | 得到 `"0"` |
| `"共" + digits + "段"` | `digits` 是字符串对象，`+` 把三段文字接成 `"共12段"` | 拼成 `"共0段"` |
| `return` 和 `std::cout` | 函数把文字交回 `main`，`main` 再打印 `共12段` | 打印 `共0段` |

`<string>` 提供字符串和转换函数，`<iostream>` 提供屏幕输出。`std::` 指明这些名字取自标准库。`'\n'` 让下一次输出换行。

**易错点**　整数 `12 + 3` 得到 15，`std::to_string(12) + std::to_string(3)` 得到 `"123"`。先把需要的数算完，再转成文字。不要直接写 `"共" + count`，C++ 在这里不会自动把整数变成数字字符。

### 再回到 Whisper，看一个时间怎么走到输出文件

**第一站，函数声明。** [common-whisper.h 第 26 行](../../whisper.cpp-master/examples/common-whisper.h) 给出了调用方式。

~~~cpp
std::string to_timestamp(int64_t t, bool comma = false);
~~~

从左到右看，返回的是字符串，`t` 是保存时间刻度的 64 位整数，`comma` 是布尔开关。省略第二个实参时使用 `false`。[cli.cpp 第 498 行](../../whisper.cpp-master/examples/cli/cli.cpp) 只传 `t0`，[第 517 行](../../whisper.cpp-master/examples/cli/cli.cpp) 传了 `t0, true`。这两个调用都用了同一个函数。

**第二站，函数实现。** [common-whisper.cpp 第 182–195 行](../../whisper.cpp-master/examples/common-whisper.cpp) 的开头和末尾如下，中间拆分时、分、秒的部分今天跳过。

~~~cpp
std::string to_timestamp(int64_t t, bool comma) {
    int64_t msec = t * 10;
    // 这里略去原函数拆分时间并将文字写入 buf 的几行
    return std::string(buf);
}
~~~

上面是阅读用摘录，`buf` 的定义在省略的原文里。`t = 125` 时，125 个刻度乘 10 得到 1250 毫秒，即 1 秒 250 毫秒。`buf` 暂存排好格式的文字，最后一行把它变成可以返回的 `std::string`。默认值在声明处已经写过，定义处不再写第二遍。

**第三站，写出两种表示。** [cli.cpp 第 699–707 行](../../whisper.cpp-master/examples/cli/cli.cpp) 里的 `times_o` 接收同一对起止刻度，在 JSON 结果中写入两组字段。

~~~cpp
start_obj("timestamps");
value_s("from", to_timestamp(t0, true).c_str(), false);
value_s("to", to_timestamp(t1, true).c_str(), true);
end_obj(false);
start_obj("offsets");
value_i("from", t0 * 10, false);
value_i("to", t1 * 10, true);
~~~

`value_s` 写文字，`value_i` 写整数。`.c_str()` 在这里把字符串交给接收字符指针的函数，今天不需要自己用。注意同一行的两个开关，`to_timestamp(t0, true)` 的 `true` 控制小数分隔符，最外层的 `false` 则给 [JSON 写入函数（第 670–685 行）](../../whisper.cpp-master/examples/cli/cli.cpp)使用，控制这一项后面还要不要写逗号。

| 同一个起点 | 实际含义 | 结果 |
|---|---|---|
| `to_timestamp(125)` | 默认分隔符 | `00:00:01.250` |
| `to_timestamp(125, true)` | 用逗号分隔毫秒 | `00:00:01,250` |
| `offsets.from` | 数值型的起点，单位为毫秒 | `1250` |

如果将来 Python 拿到的是 `offsets.from = 1250`，它已经是毫秒，再乘一次 10 就会把回放位置从 1.25 秒推到 12.5 秒。今天给你的输入是原始刻度。

<details>
<summary>可选实跑　用本机原函数核对 125 这个例子，无需构建整个 Whisper</summary>

这段是老师准备的终端命令，在 DAY41 目录整段执行即可。它从你本机读取声明和原实现，搭一个只有两次调用的小程序，产物写入临时目录。无需学习这里的 Shell 写法。

~~~sh
(
  work=$(mktemp -d) || exit 1
  {
    echo '#include <iostream>'
    echo '#include <cstdio>'
    echo '#include "common-whisper.h"'
    sed -n '182,195p' ../../whisper.cpp-master/examples/common-whisper.cpp
    printf '%s\n' 'int main() { std::cout << to_timestamp(125) << "\n" << to_timestamp(125, true) << "\n"; }'
  } | clang++ -std=c++17 -I../../whisper.cpp-master/examples -x c++ - -o "$work/original" &&
  "$work/original"
)
~~~

</details>

<a id="practice"></a>

### 现在你写　给一段话贴时间标签

打开 [draft.cpp](draft.cpp)。把老师的 `segment_count` 例子收起来。今天自己的接口名为 `time_tag`，这是新加的简短格式，Whisper 原项目并没有这个同名函数。

| 接口约定 | 要求 |
|---|---|
| 输入 | 前两个参数 `t0`、`t1` 是整数刻度，范围 0 至 60000，起点不晚于终点。本机用 `int` 即可。直接在 `main` 传入，不读键盘 |
| 开关 | 第三个参数是 `bool with_unit`，默认 `true`。它只控制是否出现空格和 `ms`，不改变数值 |
| 输出 | 返回一个 `std::string`，两端有方括号，两个毫秒数中间用一个短横线。函数内部不打印 |
| 复用 | 用已有的函数、`if`、默认参数。自己写 `main` 接收并打印结果。今天一个源文件足够 |

先跑 `time_tag(120, 235)`，期望看到 **`[1200-2350 ms]`**。只需要这一个正常例就可以进入 Python，开关的另一种取值留到最后复测。

~~~sh
clang++ -std=c++17 -Wall -Wextra -Wpedantic draft.cpp -o /tmp/ccy_day41_draft &&
/tmp/ccy_day41_draft
~~~

<details>
<summary>卡住十分钟再看　遇到加号报错，先把问题缩小到一个数字</summary>

先单独检查能不能把整数 7 变成 `"7"`，再试让它显示为 `"第7段"`。拼接时确保参与当前加法的一边已经是 `std::string`。如果结果只有两串数字连在一起，检查连接符到底放在了哪两段之间。不要用前一天的图像类，也不需要 `snprintf`。

</details>

<a id="py"></a>

## 3　Python　让调用者明确说出要关掉什么

### 先看函数的调用方式

沿着《Python 编程：从入门到实践》第 8 章的函数参数学习。今天新学的是参数表里的单独一个 `*`，对应[Python 教程的特殊参数](https://docs.python.org/zh-cn/3/tutorial/controlflow.html#special-parameters)。

想象有个文本预览函数，有时保留首尾空格，有时去掉。如果写 `preview("  取号  ", False)`，过一周再读，很难一眼知道 `False` 关掉了什么。下面这份接口要求调用者把开关名写出来。

~~~python
def preview(text, *, compact=True):
    if compact:
        return text.strip()
    return text

print(preview("  取号  "))
print(preview("  取号  ", compact=False))
~~~

- `text` 是要处理的文本。第一行调用直接把字符串交给它。
- `*` 在参数表里单独占一个位置，是分界线。它后面的参数如果要传，必须带上名字。这叫**仅限关键字参数**。
- `compact=True` 说明可以省略，省略时函数采用 `True`。能省略由默认值决定，需要写名字由 `*` 决定。
- `text.strip()` 返回去掉首尾空白的字符串。`"  取号  "` 变成 `"取号"`，`"一 楼"` 中间的空格仍然保留。开关关闭时返回原文字。

| 你怎样调用 | Python 怎样处理 |
|---|---|
| `preview("  取号  ")` | 使用默认值，返回 `"取号"` |
| `preview("  取号  ", compact=False)` | 明确关掉处理，返回 `"  取号  "` |
| `preview("  取号  ", False)` | 传了两个位置实参，接口只允许一个。Python 在进入函数体前报 `TypeError` |

回头看 C++ 的 `to_timestamp(125, true)`，它用参数所处的位置区分含义。今天的 Python 函数会让第二个参数的用途直接出现在调用行上。你能决定一次调用的写法，这也是设计工具接口的一部分。

### 再去医疗助手找正文和出处

这段代码在 [search-knowledge 的 search.py](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/.claude/skills/search-knowledge/script/search.py)。它放在隐藏目录 `.claude` 下，可以直接点链接。先找第 21 行 `search_knowledge`，它接收查询词和默认值为 5 的 `max_results`。原函数没有给这个参数加 `*`。`async` 表示它是异步函数，今天不用实现或调用异步服务。

**第一次出现的 `doc`，是检索器交来的原始记录。** 看第 49–57 行。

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

只跟两行。`content` 从原记录直接拿，`source` 要到 `metadata` 里面找。`metadata` 就是随正文保存的附加信息。整理之后，这两个字段在同一层。下图省略了其他字段。

~~~text
原始记录     {"content": "去一楼服务台", "metadata": {"source": "办理指南"}}
整理后一条   {"content": "去一楼服务台", "source": "办理指南"}
~~~

**展示函数里的 `doc`，是从整理后的列表中取出的一条。** 看 [第 74 行的 `format_results` 和第 87–99 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/.claude/skills/search-knowledge/script/search.py)。这段摘录只去掉了中间的注释和空行。

~~~python
output = []
for i, doc in enumerate(results, 1):
    output.append(f"【结果 {i}】")
    output.append(doc.get("content", "无内容"))
    score = doc.get("score", 0)
    if score > 0:
        output.append(f"相关度: {score:.2%}")
    output.append("")
return "\n".join(output)
~~~

两个函数里恰好都把变量叫作 `doc`，看清它们各自是从哪里取值的。`enumerate(results, 1)` 给展示结果从 1 开始编号。`append` 把一行文字放进列表，最后 `"\n".join(output)` 用换行把这些行连成一个字符串。`f"【结果 {i}】"` 中的 `i` 为 1 时得到 `"【结果 1】"`。同理，设 `name = "东区"`，`f"地点为{name}"` 得到 `"地点为东区"`。

**只复习一个字典细节。** `.get` 的第二项在键不存在时才用。原函数有时会给来源填通用名字。将来需要能追到具体文档时，这个名字本身不能证明查到了哪份文件。

| 试验 | 得到什么 |
|---|---|
| `{"room": "A"}.get("room", "待定")` | `"A"` |
| `{}.get("room", "待定")` | `"待定"` |
| `{"room": ""}.get("room", "待定")` | 空字符串 `""`，这个键存在。用 `if room:` 判断时，空字符串会走不成立的一边 |

### 先复现一次原行为，再自己写

下面是老师准备的命令。它用 `sed` 只取出本机第 74–99 行定义的原函数，把两条记录**分别**交给它。无需安装日志库或启动知识库。先猜第二次输出哪一行会变，再在 DAY41 目录运行。这里只运行老师给的命令，不把它抄进作业。

~~~sh
{
  sed -n '74,99p' '../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/.claude/skills/search-knowledge/script/search.py'
  cat <<'PY'
a = {"content": "去一楼服务台", "source": "办理指南"}
b = {"content": "去一楼服务台", "source": "服务手册"}
print(format_results([a]))
print(format_results([b]))
PY
} | python3
~~~

两次都只出现 `【结果 1】` 和 `去一楼服务台`。样本省略分数时它按 0 处理，不打印相关度。两份资料的名称在哪里丢掉的，等你写完自己的版本再沿调用链确认。

### 现在你写　给答复加上可选的出处

打开 [evidence.py](evidence.py)。 你负责一条记录的展示。原函数负责整个列表，今天不用重写循环。

| 接口约定 | 要求 |
|---|---|
| 函数 | `format_hit(doc, *, show_source=True)`。`hit` 指检索命中的一条记录，`*` 是你新加的接口限制 |
| 输入 | 扁平字典，`content` 保证有非空正文。`source` 可能是非空名字、空字符串或缺少这个键。无需访问 `metadata` |
| 开启来源 | 返回 `正文 [资料名]`。正文和左方括号之间有一个空格。缺来源或来源为空时返回 `正文 [来源待核]` |
| 关闭来源 | 只返回正文。没有来源时也一样。两种模式都保持输入字典不变 |
| 怎么验证 | 在函数外自己构造第一条记录、调用、打印返回值。后面的对照实验继续用这份文件 |

先用 `{"content": "去一楼服务台", "source": "办理指南"}`，省略显示开关，期望得到 **`去一楼服务台 [办理指南]`**。

~~~sh
python3 evidence.py
~~~

<details>
<summary>遇到报错或与样例不一致时，只读对应一条</summary>

| 现象 | 先检查哪里 |
|---|---|
| `KeyError: 'metadata'` | 看一眼你手上的字典，今天的输入已经整理过，来源就在正文旁边 |
| 显示正文后又打印 `None` | 检查是谁负责打印，谁负责交回字符串。只在函数里打印，调用者拿不到那段文字 |
| 缺键能通过，空来源却显示 `[]` | 用上面 `room` 的三个例子区分键不存在和键里存着空字符串 |
| 传 `False` 报 `TypeError` | 先查实参有没有写开关名。若是下面的故意错调，这是预期现象 |

</details>

<a id="agent"></a>

## 4　Agent 实验　模型为什么分不清这两份资料？

现在你有了自己的展示函数。用它依次展示刚才的 A、B 两条输入，只换资料名。**关键观察是，保持正文不变，只改变出处，输出是否也跟着变了。**

在这个项目里，Agent 可以发出“请查资料”的请求。程序调用一个具体工具，也就是这里的 Skill。模型下一轮能用到的是程序放进工具消息里的内容。我们只查这一条返回路径。

**第一处**　[search.py 第 60–65 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/.claude/skills/search-knowledge/script/search.py) 把什么还给了调用方？

~~~python
if formatted_results:
    return {
        "answer": format_results(formatted_results),
        "total_found": len(formatted_results),
        "query": query
    }
~~~

**第二处**　[agent_loop.py 第 171–183 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py) 取到 `tool_result`，将它传给 `create_tool_message`。跟到 [llm_client.py 第 228–233 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/llm_client.py)。

~~~python
return {
    "role": "tool",
    "tool_call_id": tool_call_id,
    "name": tool_name,
    "content": json.dumps(result, ensure_ascii=False)
}
~~~

这里的 `content` 指整条工具消息里的内容。`json.dumps` 把工具返回的字典写成一段文本，`ensure_ascii=False` 让中文字直接可读。它只能使用传进来的字段。**同一个单词 `content` 在不同层的含义也会变。**

<details>
<summary>先自己沿箭头找一次，再展开核对老师的实测结果</summary>

我用“预约去哪办”作为相同的查询，固定调用编号和分数 0，分别提供两份虚构的原始检索记录。实跑原 `search_knowledge`、`format_results` 和 `create_tool_message`，用固定输入代替知识库，调用消息函数时手动传入工具结果。没有启动模型或整个 Agent 循环。

| 观察点 | A | B |
|---|---|---|
| 原记录 `metadata.source` | 办理指南 | 服务手册 |
| 整理后的 `formatted_results[0]["source"]` | 办理指南 | 服务手册 |
| `format_results` 返回的文字 | 结果 1，去一楼服务台 | 结果 1，去一楼服务台 |
| 工具返回的字段 | `answer、total_found、query` | `answer、total_found、query` |
| 这一条工具消息能否区分 A、B | 不能 | 不能 |

这里最后一个仍能区分 A、B 的对象是 `formatted_results`。展示函数没有把 `source` 拼进答复，外层也没有单独返回这些记录。仅凭这条消息，模型就无法可靠还原资料名。把模型提示改成“务必写出来源”，仍然没有补上那条数据。

今天你在个人函数里让人能看到来源。该函数还没有接入师兄的系统。周五会进一步让工具把可核对的证据单独交回去，即使界面暂时不展示来源，程序仍然能查到它。

</details>

<a id="retest"></a>

## 5　课后代码题　只改输入，复用刚才的两个函数

把下面几次调用保留在原来的两个练习文件里，不需要额外建文件。先预测，再运行。沿用上面的编译及 Python 命令。

| 复测 | 你换什么 | 应看到什么 |
|---|---|---|
| C++ 开关 | 仍传 120 和 235，第三项改为 `false` | `[1200-2350]` |
| C++ 新边界 | `time_tag(0, 5, false)` | `[0-50]` |
| Python 换来源 | 第二份资料名“服务手册”，正文不变 | `去一楼服务台 [服务手册]` |
| Python 开关 | 同一记录，`show_source=False` | `去一楼服务台` |
| Python 缺来源 | 另给一条没有 `source` 键的记录，再构造一个 `source` 是空字符串的样本，保持默认开关 | 两次均为 `去一楼服务台 [来源待核]` |

最后，临时把正确的 `format_hit(doc, show_source=False)` 改成 `format_hit(doc, False)`，其中 `doc` 换成你给记录起的变量名。看终端最后一行，再恢复正确调用，确保两个文件都能正常跑完。这个有意的错调用来证实接口起作用了。

**交付**　[draft.cpp](draft.cpp)、[evidence.py](evidence.py)、[课后总结.md](课后总结.md)。代码里保留正常与换例调用，短答集中写在总结里。今天不交额外报告。复测输出由你亲自运行，示范答案在你交作业后给。

**只有 25 分钟时**　先用 7 分钟写出一组时间标签，7 分钟写出一条带来源的答复，6 分钟比较 A、B，最后 5 分钟在总结里留下实际结果与卡点。没完成的记为待验。

**下一课**　今天的函数要保留到明天。假如想在展示时把录音里的 `<pause>` 换成空格，同时还要保留原始转写，就得弄清楚你改的是原件还是副本。DAY42 会从这里接到 C++ 引用和 Python 元数据复制。

[第一周安排](../2027第一周学习计划.md#d1) · [第一个月](../2027第一个月学习计划.md#w1) · [总方案](../2027实习与校招准备方案.md#method) · [授课约定](../学习与授课总约定.md)

---

<a id="day40-answers"></a>

## 备查｜DAY40 示范答案与逐题评语

这部分只用来对照昨天的作业，不用抄进今天的总结。你已经写对的部分保留。示范与自己写法不同，只要能解释、换输入仍正确，就不必统一格式。

<details>
<summary>展开看实测和五项评价。指定五组都通过，另有一个尺寸顺序问题</summary>

这里的输出由老师在临时目录里调用你提交的函数得到。你的 [DAY40 课后总结](../DAY40/课后总结.md) 第 1 题“我的回答”后面目前没有文字，我没有把下面的输出当成你的个人记录。

| 8×2 的像素数 | 第一个对象的设置 | 第一行 | 第二行，设置固定为 2 | 结果 |
|---:|---:|---|---|---|
| 17 | 4 | `0 4` | `0 2` | 通过 |
| 16 | 4 | `4 4` | `2 2` | 通过 |
| 15 | 4 | `0 4` | `0 2` | 通过 |
| 16 | 0 | `0 0` | `2 2` | 通过 |
| 16 | 3 | `0 3` | `2 2` | 通过 |

- 宽 1–12、高 1–3，逐一取每个宽度的全部正因数作为块数，共 105 组。逐组核对张数、宽高、每个像素、原图保持和配置，全部通过。
- 额外测了负块数、0 或负尺寸、块数大于宽、默认四块入口，表现符合约定。宽或高单独取 4096、另一边取 1 时，合法输入能切。换成 4097 且提供足够像素时能拒绝。6×2 分三块，12 个数返回 3 张，13 个数返回 0 张。
- 极大尺寸只传宽高和空列表，没有分配大图片。对原件开启溢出检查后，宽、高各 50000 时在第 21 行报告了有符号整数溢出。两个乘数均为 `int`，赋给 `std::size_t` 前就已发生乘法。文末修正版本复测了同一批输入，超大尺寸也返回空。

| [总约定的评价项](../学习与授课总约定.md) | 这次能确认什么 |
|---|---|
| 概念理解（25） | 第 2 题正确。第 3 题把两个下标说反，第 4 题对取余的解释有误。第 5 题结果正确，判断条件未写 |
| 代码正确性（30） | 常用输入和指定五组通过。宽高乘法应移到尺寸检查之后 |
| 独立分析与调试（20） | 能看到改动和最后一组输入。是否独立定位、用过哪些提示尚未验证 |
| 测试、边界与复杂度（15） | 有长度不等、不能均分等判断。第 1 题未见前后输出。老师加测与本人验证分开记录，原题没要求复杂度分析 |
| Git 记录与表达（10） | 有 `ff78e16 DAY40_Finish` 提交。第 2 题表达清楚。末尾仍保留测试配置 3 |

**本次结论**　指定用例通过，边界解释需要短练，独立性和总分待验。后三道题是自选，主动回答暴露出的误解正好用来决定今天练什么。按部分提交处理，不把空白当作答错。DAY40 没布置 Python，本次不评 Python。

</details>

<details>
<summary>代码示范一。只换昨天的两参数 split_views，其他实现沿用原件</summary>

头文件直接使用你交的 [frame_input.h](../DAY40/C++练习/frame_input.h)。在 [frame_input.cpp](../DAY40/C++练习/frame_input.cpp) 里保留 `#include <cstddef>`、`crop_colum`、单参数重载和三个成员函数。只把第 19–37 行的两参数版本换成下面这一段，就组成复测过的完整实现。

~~~cpp
std::vector<Image> split_views(const Image& source, int num_views) {
    if (num_views <= 0 ||
        source.width <= 0 || source.width > 4096 ||
        source.height <= 0 || source.height > 4096) {
        return {};
    }

    if (source.width % num_views != 0) {
        return {};
    }

    const std::size_t expected_pixels = source.width * source.height;
    if (source.pixels.size() != expected_pixels) {
        return {};
    }

    const int crop_width = source.width / num_views;
    std::vector<Image> views(num_views);
    for (int i = 0; i < num_views; ++i) {
        const int start_col = i * crop_width;
        views[i] = crop_colum(source, start_col, crop_width);
    }
    return views;
}
~~~

**为什么这样排。** 第一个判断只做数值比较，先保证块数为正，宽高在约定范围内。第二个判断才取余。第三个判断才用乘积检查实际像素数。你的长条件里先检查块数再取余，已经正确。真正要移动的是原先早于检查执行的乘法。分成三段便于解释，并非必须写成三个 `if`。

**为什么可以保留你的列表写法。** 你注释里提到 `views.reserve(num_views)`。当前的 `std::vector<Image> views(num_views)` 已经建立了对应数量的图，随后可以按下标赋值。若只创建空列表再 `reserve(4)`，只是提前留出空间，`size()` 仍是 0，不能直接写 `views[0]`。你实际用的版本正确，这一行可以继续保持注释。

**用什么反例验证顺序。** 宽、高各 50000，像素列表为空，块数 4。修正后在第一个判断就返回空，开启和原件相同的溢出检查也没有报错。原先 105 组正常图仍逐像素一致。这个输入只用来解释顺序，不要求你再做一次大尺寸实验。

</details>

<details>
<summary>代码示范二。DAY40 结束时的 main 和五组复核方法</summary>

~~~cpp
#include "frame_input.h"
#include <iostream>

int main() {
    const Image source{8, 2, {10,11,20,21,30,31,40,41,
                              12,13,22,23,32,33,42,43}};
    const ImageSplitter four(4);
    const ImageSplitter two(2);

    const std::vector<Image> four_image = four.split(source);
    const std::vector<Image> two_image = two.split(source);
    std::cout << four_image.size() << ' ' << four.view_count() << '\n';
    std::cout << two_image.size() << ' ' << two.view_count() << '\n';
}
~~~

这里展示的是昨天的主程序。`const` 表示这轮调用期间不改原图和配置。你写的非 `const` 局部变量也能正确完成昨天的任务。老师示范的最终输出是 `4 4` 和 `2 2`。

从这个初始版本出发，只改原图的末尾或第一个对象的构造参数。加上 99、原样、去掉 43、分 0 块、分 3 块，分别核对上方“实测和五项评价”的表格。后两组都先恢复完整的 16 个数。**同一轮只改变一个条件**，才能判断是数量还是块数导致拒绝。

</details>

<details>
<summary>理论示范。DAY40 第 1–5 题的参考回答和评语</summary>

**1．第 17 个数。当前作答处留白。**

参考回答　固定 8×2、设置 4，在末尾加 99。修改前第一行 `4 4`，修改后 `0 4`。旧程序只读取下标 0–15，额外的 99 没有被用到。新程序发现实际 17 个，预期 16 个，提前返回空列表。拆图器的设置没改。

两行分别来自老师对 DAY39 和 DAY40 的复测。你当前原件打印的 `0 3` 来自另一个输入条件，不能用它证明第 17 个数被拒绝。

**2．`0 4` 和下标。正确。**

参考回答　0 来自 `four_image.size()`，4 来自 `four.view_count()`。列表里一张也没有，不能取 `four_image[0]`。你已说对来源和能否访问。这项已能解释，不用再补写旧工程。

**3．15 个数。两个下标写反了。**

参考回答　实际最后能读的是 14，旧代码最后试图读的是 15。下标从 0 开始，列表只提供 0–14。程序按 8×2 计算位置，所以最后一次访问已经超出范围。程序不会自动把 15 改成 14。

**4．为什么先判断块数。代码顺序正确，理由需要改。**

参考回答　任何整数对 0 取余在 C++ 中都是未定义行为，不能拿它的结果和 0 比较。因为使用 `||`，当 `num_views <= 0` 成立时，后面的取余表达式被跳过。`8 % 3` 有余数 2，`8 % 0` 没有规定的结果。

**5．6×2 分 3 块。两个结果正确，少说明一个条件。**

参考回答　先检查块数是正数、尺寸合法。6 可以整分成 3 份，每块宽 2。预期需要 12 个像素，正好给 12 个能返回 3 张，给 13 个就返回 0 张。题里只要求举一个先检查的条件，写“我先看 3 是否大于 0”就够了。

</details>
