# DAY46｜批量数据与原下标 · 对话上下文与消息角色

[DAY45 讲评和答案](#review) · [两种序列](#compare) · [C++ 与 Whisper](#cpp) · [Python 与医疗助手](#python) · [Agent](#agent) · [双语作业](#work) · [六道理论题](课后总结.md)

第一周第 4 天，按计划为 12 月 31 日。今天把昨天入口处的一次调用变成一批。**数据筛选以后，哪些信息要保留？** C++ 保留片段在原录音中的编号，Python 保留消息的说话者和原先顺序。最后回到医疗助手，看模型收到的历史和存下来的历史有什么区别。

| 学科 | 今天的主干 | 你已经能复用的内容 |
|---|---|---|
| C++ | 普通数组、vector、下标、按位置与按元素遍历 | 昨天的毫秒比较，之前练过的向量和范围 for |
| Python | 列表与元组、解包、切片 | 字典取值、循环、条件、追加元素 |
| AI Agent | 对话历史、本次上下文、消息角色 | DAY45 的工具请求、执行和反馈 |

**90 分钟安排**　讲评 5 分钟，双语对照 10 分钟，C++ 讲解和手写 20 分钟，Python 讲解和手写 20 分钟，Agent 15 分钟，换例 10 分钟，理论题 10 分钟。示范答案折叠放在开头，按需要展开。只交文末两份程序和一页概念题。

<a id="review"></a>

## 0　DAY45 讲评

**两门程序的计算都正确，可以学下一组知识。** 你已经会在原始毫秒上判断阈值，也会先检查分母。现在要补的是给自己留下能反复运行的边界测试，以及把理论中的三个相近概念说准确。

### 0.1　核验原件

- [clip.cpp 第 41–52、62–67 行](../DAY45/clip.cpp)　原入口打印 `61160 61 61.16 1`。你只计算了一次累计时长，三个函数拿到相同的毫秒数。第 46 行使用 `1000.0`，第 51 行用整数毫秒直接比较，都值得保留。
- [timing.py 第 3–19 行](../DAY45/timing.py)　原入口打印 `{'average_ms': 1000.5, 'whole_ms': 1000, 'over_one_second': True}`。这是最容易把平均值提前取整而出错的一组，你判断正确。第 10–13 行的分支合法，比较表达式本身已经产生布尔值，也可以直接使用它。
- 两个文件都只保留了 [原题五组输入](../DAY45/DAY45_课程与作业.md#work) 中的一组。以下是我直接调用原函数的复测。教师加测和你自己保留的用例分开记录。

| C++ 毫秒 | 完整秒 | 总秒数 | 严格超过 1 秒 |
|---:|---:|---:|---:|
| 61160 | 61 | 61.16 | 1 |
| 999 | 0 | 0.999 | 0 |
| 1000 | 1 | 1.0 | 0 |
| 1001 | 1 | 1.001 | 1 |
| 0 | 0 | 0.0 | 0 |

| Python 总毫秒、人数 | 平均毫秒 | 整毫秒 | 严格超过 1 秒 |
|---|---:|---:|---|
| 5000，2 | 2500.0 | 2500 | True |
| 2000，2 | 1000.0 | 1000 | False |
| 2001，2 | 1000.5 | 1000 | True |
| 0，2 | 0.0 | 0 | False |
| 5000，0 | 整体为 None | — | — |

C++ 默认把 1.0 显示为 1，返回类型仍是 double。C++ 另加 12 组，含 1999、2000、2001、600000 等，合计 **17/17** 组通过。Python 另加 13 组，含负人数、三人均分和零总量，合计 **18/18** 组通过。两边也核对了返回类型。示范程序通过同样的测试。

### 0.2　这三个区别先看清楚

| 表述 | 校正 | 最小对照 |
|---|---|---|
| “向零可以说成向上” | 向零截断就是去掉商的小数部分。正商向较小的整数靠，负商向较大的整数靠 | C++ 中 `7 / 2` 是 3，向上取整会得 4。`-7 / 2` 是 −3，这一次才和向上取整相同 |
| “除法前后转换都可能影响结果” | 先转换操作数会改变这次除法的运算类型。整数相除结束后再转成 double，只能改变已有结果的表示，找不回丢掉的小数 | `double a = 7 / 2;` 得 3.0，`double b = 7 / 2.0;` 得 3.5 |
| “None 的布尔值就是 0” | 布尔转换得到 `False`。`None` 表示没有值，0 是数值。两者判假，含义不同 | `bool(None)` 和 `bool(0)` 都是 `False`。`None == 0` 是 `False`。判断是否缺值用 `is None` |

<details>
<summary>DAY45 C++ 完整示范　保留你的三个函数，把五个输入放进普通数组</summary>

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
    int total = 0;
    if (limit <= 0) {
        return total;
    }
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

int whole_seconds(int total_ms) {
    return total_ms / 1000;
}

double total_seconds(int total_ms) {
    return total_ms / 1000.0;
}

bool over_one_second(int total_ms) {
    return total_ms > 1000;
}

int main() {
    Clip a = make_clip(120, 235, "预约去哪办");
    Clip b = make_clip(10, 9, "时间倒置");
    Clip c = make_clip(0, 6001, "周末也能办吗");
    Clip d = make_clip(1, 4, "在几楼");
    int total_ms = first_duration_ms({a, b, c, d}, 2);
    int cases[] = {total_ms, 999, 1000, 1001, 0};
    for (int ms : cases) {
        std::cout << ms << ' ' << whole_seconds(ms) << ' '
                  << total_seconds(ms) << ' ' << over_one_second(ms) << '\n';
    }
    return 0;
}
~~~

唯一要重点看的变化在 `main` 末尾。`total_ms` 仍然只求一次，随后它和四个边界值组成一批。五次输出只写一套调用。下文会讲空方括号为什么能这样用。

</details>

<details>
<summary>DAY45 Python 完整示范　一组输入包含两个数，循环时把它们拆开</summary>

~~~python
def timing_stats(total_ms, agent_count):
    if agent_count <= 0:
        return None

    average_ms = total_ms / agent_count
    return {
        "average_ms": average_ms,
        "whole_ms": total_ms // agent_count,
        "over_one_second": average_ms > 1000
    }


cases = [(5000, 2), (2000, 2), (2001, 2), (0, 2), (5000, 0)]
for total_ms, agent_count in cases:
    print(timing_stats(total_ms, agent_count))
~~~

每个小括号里是一次调用的两个参数。中间那行循环每次取出一对，再依次给两个变量赋值。你的 `dic` 中间变量也可以保留。

</details>

<details>
<summary>DAY45 理论题逐题评语与示范答案</summary>

按[你写下的六个回答](../DAY45/课后总结.md)逐项核对。下面给出可以直接复述的版本。

1. **C++ 除法，前半正确，取整方向需改。** 对本课的内置数值类型，两个操作数都是整数时执行整数除法，商向零截断。至少一个操作数为浮点数时执行浮点除法。除数必须有效。
2. **类型转换，已知道精度会丢失，时机还要说清。** 运算前把一个整数转为浮点数能让除法保留小数。整数商算完后再转为浮点数，原先的余数已经丢失。严格大于的比较要保留阈值两侧的差别。
3. **Python 除法，正确。** 两个整数参与真除法时结果是 float，即使能整除也一样。向下取整除法取不大于精确商的最大整数，两个整数的结果是 int。“小数商”可以换成“浮点商”，因为浮点表示有时只能近似。
4. **无值与零，含义基本正确，类型需要纠正。** None 表示没有可用的值，0 是能参加数值计算的值。二者布尔转换后都为 False，因此只看真假无法区分。需要识别缺失时单独判断是否为 None。
5. **工作流和智能体，核心正确。** 预设工作流由开发者规定主要步骤和转移条件。智能体允许模型根据当前目标和反馈，在授权动作内参与选择下一步。多轮交流描述交互能力，不能单独证明决策自主性，也不能保证所有历史都被保留。
6. **工具反馈，分工正确，换掉“重新教给模型”。** 模型提出请求，程序执行工具，把结果作为新消息放入后续输入，供模型继续判断。这是改变本次可见信息，不涉及更新模型参数。一次用户提问可能需要多次模型调用，但直接回答也可以只用一次。

</details>

| 按总约定评价 | 本次证据 |
|---|---|
| 概念理解 25 | 6 题均已回答。第 1、2、4 题最值得订正，第 6 题注意区分上下文与训练 |
| 代码正确性 30 | 两门函数均通过原题和额外测试，前一天重复提取的问题已经避免 |
| 独立分析与调试 20 | 已能在计算前保护零分母。没有独立用时与提示记录，闭卷能力待验 |
| 测试与边界 15 | 你选的单组输入有代表性，两份入口各缺 4 组。今天用批量输入解决重复调用的负担 |
| 表达与记录 10 | 函数分工清楚。术语精度可再提高，Git 操作不凭文件内容推断 |

**结论**　继续 DAY46，先做上面的短对照。代码未保留全部要求的调用，独立性也待验证，暂不折算百分制总分。不要求重抄 DAY45。

<a id="compare"></a>

## 1　从一个值到一批数据

昨天你写的是“给一个输入，得到一个回答”。今天先把输入组织好，函数就能反复使用。两门语言面对同一个选择。

| 需要表达的东西 | C++ | Python |
|---|---|---|
| 一批固定的测试值 | 普通数组，元素同类型，长度固定 | 列表可以装一批测试记录 |
| 数量要随筛选结果变化 | vector，可以逐项追加 | list，可以逐项追加 |
| 同一条记录中有几个相关字段 | 已学的 Clip 结构体，字段有名字 | 今天用 tuple 把两个字段按顺序放成一对 |
| 想同时知道位置和值 | 用下标访问 | 用 enumerate 取得位置和值 |

**两条要一直分开的信息是“原来在哪里”和“这个位置存了什么”。** 一批时长依次为 61160、999、1000、1001、0。相同规则筛选后会得到三种不同的描述。

| 原下标 | 0 | 1 | 2 | 3 | 4 |
|---|---:|---:|---:|---:|---:|
| 时长，毫秒 | 61160 | 999 | 1000 | 1001 | 0 |
| 是否严格超过 1 秒 | 是 | 否 | 否 | 是 | 否 |

通过的**值**是 61160 和 1001。它们的**原下标**是 0 和 3。如果把这两个下标放进新容器，新容器里的位置又从 0、1 开始。第二个合格片段的原下标依然是 3。


<a id="cpp"></a>

## 2　C++　普通数组和 vector 怎样配合

教材对照 [《C++ Primer Plus》第 6 版](<../../学习资料/C++/C++ Primer Plus, 6th edition (Stephen Prata).pdf>)第 4 章书内第 116–119 页、186–189 页，第 5 章第 196、233–234 页。你在 [DAY40](../DAY40/C++练习/frame_input.cpp) 已经用过 `push_back`，今天重点看它与下标写入有什么区别。

### 2.1　先跑通一个短例子

~~~cpp
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    int batch[] = {40, 15, 40};
    std::vector<int> values;
    for (int x : batch) {
        values.push_back(x);
    }

    std::cout << values.size() << '\n';
    for (std::size_t i = 0; i < values.size(); ++i) {
        std::cout << i << ' ' << values[i] << '\n';
    }
    return 0;
}
~~~

运行结果如下。

~~~text
3
0 40
1 15
2 40
~~~

1. `int batch[] = {40, 15, 40};` 让编译器按初始值推断数组长度为 3。它能改已有元素，例如 `batch[1] = 18;`，但本身没有追加操作。两次出现的 40 占两个位置。
2. `std::vector<int> values;` 创建空向量。`values.push_back(x)` 把 x 放到末尾，长度增加一。这个调用没有返回值。第一次追加 40 后长度是 1，再追加 15 后长度是 2。
3. `for (int x : batch)` 读作“依次把每个整数取给 x”。这里只要值，范围遍历最直接。`x` 是本轮取出的副本，改它不会改数组。
4. `values.size()` 返回已有元素数，空向量为 0。`std::size_t` 是适合表示长度和下标的无符号整数类型，由 `<cstddef>` 提供。这里用它来配合 `size()`。`std::vector<std::size_t>` 就是一批下标组成的向量。例如，先写 `std::vector<std::size_t> ids;`，再写 `ids.push_back(4);`，此时 `ids.size()` 为 1，`ids[0]` 是 4。
5. 普通 `for` 从 0 开始，进入每轮之前检查 `i < values.size()`，本轮结束后 `++i` 使下标加一。`values[i]` 才是该位置的值。换成只含 8 的数组，打印长度 1 和一行 `0 8`。向量为空时循环体一次也不执行。

| 写法 | 执行后的状态 | 典型误解 |
|---|---|---|
| `std::vector<int> v;` | 长度 0 | 还没有第 0 项，直接写 `v[0]` 会越界 |
| `std::vector<int> v(3);` | 已有三个整数 0 | 再追加 8 会得到四项，前三项仍是 0 |
| `std::vector<int> v{3};` | 已有一个整数 3 | 和上行的圆括号含义不同 |
| `v[1] = 8;` | 仅当已有下标为 1 的元素时可用，长度不变 | 下标赋值不能让向量自动变长 |

**安全边界**　长度为 n 时，合法下标满足 `0 <= i < n`。下标 n 已经越界。空向量也不要用 `size() - 1` 判断末尾，这里的长度类型是无符号的。今天只用小于长度的正向循环。

### 2.2　Whisper 的两处真实用法

**预先知道数量，按位置填写。** [whisper.cpp 第 3063–3069 行](../../whisper.cpp-master/src/whisper.cpp)中的表长来自 [whisper.h 第 34 行](../../whisper.cpp-master/include/whisper.h)，这个版本是 400。看两处短摘录。

~~~cpp
float sin_vals[SIN_COS_N_COUNT];
float cos_vals[SIN_COS_N_COUNT];
~~~

[whisper.cpp 第 3081–3087 行](../../whisper.cpp-master/src/whisper.cpp)逐项填表。

~~~cpp
void fill_sin_cos_table() {
    for (int i = 0; i < SIN_COS_N_COUNT; i++) {
        double theta = (2 * M_PI * i) / SIN_COS_N_COUNT;
        sin_vals[i] = sinf(theta);
        cos_vals[i] = cosf(theta);
    }
}
~~~

这里的表是给后续音频计算预存数值的。今天不考三角函数。只看两个事实，数组有 400 项，循环实际填写 0 到 399 的位置。两个数组用相同的 i，便能找到同一角度的两个结果。最后一次填写时 i 为 399。

**输入数量由运行时决定，遇到一个就追加一个。** [cli.cpp 第 102 行](../../whisper.cpp-master/examples/cli/cli.cpp)先准备一个存文件名的向量。

~~~cpp
std::vector<std::string> fname_inp = {};
~~~

[cli.cpp 第 138–149 行](../../whisper.cpp-master/examples/cli/cli.cpp)从启动参数中收集文件名。摘录到第二个分支结束，外层循环下方还有处理其他选项的代码。

~~~cpp
for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];

    if (arg == "-"){
        params.fname_inp.push_back(arg);
        continue;
    }

    if (arg[0] != '-') {
        params.fname_inp.push_back(arg);
        continue;
    }
~~~

`argv[0]` 是程序名，输入参数从 1 开始。`arg` 是这次读到的一段文本，`arg[0]` 是文本的首字符。`"-"` 是标准输入的特殊记号，普通文件名也可以被追加。这里的 i 是启动参数的位置，追加后的文件顺序由实际收下的项决定。

**本机复测**　我在临时 C++ 程序里分别抽取了原表定义与填表函数、输入参数的两个分支。正弦表长度为 400，第 0 项的两个值分别为 0、1。第二个实验传入 `a.wav b.wav` 收到两个名字，传入 `-` 收到一个记号，不传参数就没有追加。仅验证数据组织，没有解码或识别音频。

现在先写[第 5.1 节 C++ 作业](#cppwork)。今天只复用昨天已经写对的判断函数。

<a id="python"></a>

## 3　Python　用元组保留一条记录，用列表保存一批

教材顺序参考《Python 编程：从入门到实践》第 3 版第 4 章的切片和元组。昨天每次调用 `timing_stats` 需要总毫秒数和参与者数。两者属于同一次统计，一起存起来，取用时就不会错配。

### 3.1　元组、解包、切片放在同一个例子里

~~~python
records = [(5000, 2), (2001, 2), (0, 3)]
total_ms, people = records[1]
print(total_ms, people)
print(records[0:2])
print(records[-2:])

for index, record in enumerate(records):
    ms, count = record
    print(index, ms, count)
~~~

~~~text
2001 2
[(5000, 2), (2001, 2)]
[(2001, 2), (0, 3)]
0 5000 2
1 2001 2
2 0 3
~~~

- 最外层 `[]` 是列表，可以追加、替换和删除元素。里面的 `(2001, 2)` 是一个二元组，用两个固定位置表达同一条记录的两个字段。元组创建后不能对某个位置重新赋值。只含一个元素的元组要写 `(2,)`。
- `records[1]` 取第 1 号位置的**一条**记录。`total_ms, people = records[1]` 把这条记录的两个值按顺序分配给两个名字，这叫解包。项目中常用它表达一对有关联的值。位置数量不匹配会报 `ValueError`，顺序写反有时不报错却会算错。
- `enumerate(records)` 让循环每轮拿到一个位置和一个元素，默认从 0 开始。示例里的 `record` 本身又是一对，所以可以再拆一次。若只关心字段，可以像示范答案那样直接写 `for ms, count in records:`。
- `records[start:stop]` 包含起点，不含终点。对列表切片得到新的外层列表，原列表不变。`records[1]` 返回元组，`records[1:2]` 返回只装一个元组的列表。

| 操作 | 读法 | 本例结果 |
|---|---|---|
| `records[:1]` | 从开头取到下标 1 之前 | `[(5000, 2)]` |
| `records[1:]` | 从下标 1 取到结尾 | `[(2001, 2), (0, 3)]` |
| `records[-1]` | 最后一条记录 | `(0, 3)` |
| `records[-1:]` | 只保留最后一条的列表 | `[(0, 3)]` |
| `records[3:9]` | 起点已在末尾 | `[]`，直接访问 `records[3]` 则越界 |

**怎样把两个字段存成一条记录？**　假设 `rows = []`，执行 `rows.append((5000, 2))` 后列表是 `[(5000, 2)]`。外层括号表示调用方法，内层括号把两个值组成一项。再执行一次 `rows.append((0, 3))`，长度就变成 2。方法本身返回 None。

**从 DAY45 的零值判断接过来。** 你已经知道零与缺失要分开判断。负下标也有一个零边界，`-0` 就是 0，因此 `records[-0:]` 等于 `records[0:]`，会得到全部记录。我实测了[项目的原始历史切片函数](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/memory/short_term.py)，四条记录在上限为零时仍返回四条。若练习规定“取零条就返回空列表”，要在切片之前把这种输入单独处理。

### 3.2　医疗助手怎么给数据编号

在 [milvus_kb.py 第 109–117 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/knowledge/milvus_kb.py)，同一套切片规则作用在字符串上。

~~~python
chunks = []
start = 0
while start < len(text):
    end = start + chunk_size
    chunk = text[start:end]
    chunks.append(chunk)
    start = end - overlap  # 重叠

return chunks
~~~

`text[start:end]` 取出的是一段文本。`overlap` 表示下一段往回重叠多少个字符，今天只看切片。比如文本 `"ABCDE"` 的 `[0:3]` 得到 `"ABC"`，`[2:5]` 得到 `"CDE"`。随后在[第 139–144 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/knowledge/milvus_kb.py)做两件事。

~~~python
chunks = self._chunk_text(doc["content"], chunk_size=chunk_size)
for i, chunk in enumerate(chunks):
    metadata = doc.get("metadata", {}).copy()
    metadata["doc_id"] = doc["id"]
    metadata["chunk_id"] = i
    metadata["total_chunks"] = len(chunks)
~~~

`enumerate(chunks)` 每次交回一个“段号、文本”组合，左侧 `i, chunk` 把它拆开。`doc_id` 保存所属文档的编号，`chunk_id` 保存文档内的段号。后续即使只选出一部分，也能回到原文找到它。

**实际运行**　我用 1400 个字符、每段 1024 个字符、重叠 100 个字符单独运行原切片与编号代码。两段长度分别是 1024 和 476，编号为 0 和 1。第二段从 924 开始，剩余 476 个字符。没有连接向量数据库。

下面把“段号和文本”的配对方式，换成“消息角色和正文”。原项目的消息用字典表达，课堂练习用二元组，目的是专门练习解包。


<a id="agent"></a>

## 4　AI Agent　对话历史怎样变成本次上下文？

**教材定位**　Roberto Infante，[AI Agents and Applications](<../../Agent开发/AI Agents and Applications With LangChain, LangGraph, and MCP (Roberto Infante) .pdf>)，第 1 章 1.1.2 节，重点读书内第 7–8 页，配合第 9 页图 1.4，PDF 第 35–37 页。教材在这里说明对话为什么需要前文，以及上下文窗口的限制。下表的角色名称和实际装配顺序来自你本地的医疗助手。

### 4.1　先分清三个术语

- **对话历史**是系统过去记录下来的消息。每条消息至少需要表示谁发的、说了什么，还可以保存时间等信息。
- **本次上下文**是这次调用模型时实际提供给它的信息。就项目的消息部分而言，它由系统说明、选中的历史和当前问题组成。一次工具执行之后，还可能补入工具请求与结果。
- **上下文窗口**限制一次模型处理能够容纳的信息量，通常按 token 计。保存了多少条历史、选中了几条消息、模型能处理多少 token 是三个不同的量。系统可以只选一部分历史，或者先压缩再提供。今天不计算 token。

**订正第 6 题用词**　昨天你写“把执行结果重新教给模型”。这里发生的变化可以直接观察到，下一次提供的消息变多了。运行这段程序不会训练模型或更新它的参数。

| 角色 role | 在这个项目中代表什么 | 什么时候出现 |
|---|---|---|
| `system` | 系统给出的职责、限制与回答要求 | 组装请求时可放在开头 |
| `user` | 用户提交的内容 | 历史问题和本次问题 |
| `assistant` | 模型给出的内容或工具请求 | 直接回答、提出请求、整理反馈 |
| `tool` | 程序执行工具后交回的结果 | 工具执行之后，供后续模型调用参考 |

### 4.2　沿着医疗助手的三步看

**第一步，存入一条消息。** [memory/short_term.py 第 34–41 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/memory/short_term.py)用一个字典保存角色、正文和时间。

~~~python
def add_message(self, role: str, content: str):
    """添加消息"""
    self.messages.append({
        "role": role,
        "content": content,
        "timestamp": datetime.now().isoformat()
    })
    self.last_updated = datetime.now()
~~~

**第二步，从历史选取一部分。** [第 43–45 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/memory/short_term.py)使用今天的切片。调用处[第 268–277 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/memory/short_term.py)把轮数上限乘以 2，取出最近的消息，再留下两个角色。以下是两处独立的原码。

~~~python
def get_recent_messages(self, limit: int = 50) -> List[Dict[str, str]]:
    """获取最近的消息"""
    return self.messages[-limit:]
~~~

~~~python
messages = self.get_recent_messages(session_id, limit * 2)  # 每轮2条消息

# 转换为 OpenAI 格式（只保留 user 和 assistant 消息）
openai_messages = [
    {"role": msg["role"], "content": msg["content"]}
    for msg in messages
    if msg["role"] in ["user", "assistant"]
]

return openai_messages
~~~

读第二段时，先认出 `for msg in messages` 逐条取消息，`if` 决定是否保留。它用到的列表推导式留到 DAY52 系统讲。`in ["user", "assistant"]` 检查角色是否属于这两种，`"tool"` 检查结果为假。练习可以用普通循环完成。

**第三步，组成下一次请求。** 在 [core/agent_loop.py 第 311–337 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py)，先按需加入系统说明，再读取相应会话的历史，最后加入本轮用户输入。摘出其中连续的历史和用户输入部分。

~~~python
# 加载历史对话（短期记忆）
if self.short_term_memory and session_id:
    history = self.short_term_memory.get_history(session_id, limit=5)  # 最近5轮对话
    if history:
        logger.info(f"Loaded {len(history)} historical messages from short-term memory")
        messages.extend(history)

# 用户输入
user_message = agent.format_user_input(input_data)
messages.append({
    'role': 'user',
    'content': user_message
})

return messages
~~~

`append` 把传入的东西作为**一项**加入末尾，`extend` 把对方的元素**逐项**加入末尾。已有 `["system"]` 时，追加列表 `["user", "assistant"]` 如果用 `append`，将得到 `["system", ["user", "assistant"]]`。用 `extend` 得到 `["system", "user", "assistant"]`。这里已有多条历史，应该逐项放进去。

### 4.3　同一个追问，为什么换个会话就缺信息？

沿用 DAY45 的虚构文档 M-01。我在内存中写入下面四条记录，顺序与昨天的工具路径一致。内容经过简化。

| 原下标 | 角色 | 正文 |
|---:|---|---|
| 0 | user | 门诊须知的编号？ |
| 1 | assistant | 调用工具：search_knowledge |
| 2 | tool | M-01 |
| 3 | assistant | 编号为 M-01。 |

**实验一，区分消息数与轮数。** 直接取最近 2 条，得到下标 2、3。使用 `get_history` 并令轮数上限为 1，项目先按两条消息取回，再过滤角色，最后只留下第 3 号助手消息。一次用户交互实际产生了四条存储记录。按两条消息估算一轮，不能保证每次都取到完整的问答对。这个限制在含工具记录的历史里尤其容易看见。

**实验二，同一句“再报一次编号。”分别放进两个会话。** 我调用了项目的 `_initialize_messages`，保留原来的历史上限 5，系统说明固定为“依据文档回答。”。下表按先后列出实际得到的角色。

| 会话 | 这次送给模型的消息角色，从左到右 | 仍能看到什么 |
|---|---|---|
| 有上述历史 | system → user → assistant → assistant → user | 上次问题、调用说明和带 M-01 的答复都在，原始 tool 消息被过滤 |
| 新会话 | system → user | 只有系统说明和本次追问，缺少先前具体的文档与编号 |

**当轮和下一轮要分开。** [DAY45 学过的第 176–183 行](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py)会把工具结果加入当前任务的消息里。新用户问题到来后，程序走上面的历史读取路径，可能只留下部分记录。两者并不冲突。

以上为本机离线测试，直接运行原项目相关类和函数，使用内存存储，关闭可选去重压缩，使用固定系统说明、输入和历史。核对的是消息列表，没有向模型发送请求，也没有验证模型实际会怎样回答。

<a id="work"></a>

## 5　今天要交的两份程序

两门都从空白写，不改原项目。先完成最重要的一组，再做其余三组。**把四次调用同时留在入口处**，每次运行就能一次看完所有结果。理论页只答概念。

<a id="cppwork"></a>

### 5.1　[C++ 练习](clip.cpp)　留下严格超过一秒的原下标

**只复用** [DAY45 第 50–52 行](../DAY45/clip.cpp)的 `over_one_second`，不用重写 Clip 和时间换算。准备 `<iostream>`、`<vector>`、`<cstddef>`。

| 任务 | 要求 |
|---|---|
| 固定输入 | 在入口把 `61160, 999, 1000, 1001, 0` 放进一个普通整数数组。用一次范围遍历把它们按顺序追加进一个初始为空的整数向量。这一步是课堂对照，实际数据若已是向量则不用再复制 |
| 自己写的新函数 | `std::vector<std::size_t> long_indices(const std::vector<int>& durations_ms)` |
| 函数行为 | 输入为一批非负整数毫秒。用下标遍历，复用已写好的判断函数，收集所有严格超过一秒的**原下标**。下标从 0 开始，按原顺序保留。函数内不打印，也不修改输入 |
| 显示 | 在函数外用范围遍历逐个打印返回的下标。为了让空结果看得见，每组先打印结果长度，再打印各下标，空格分开，每组一行 |

第一组用刚才构造的向量，后三组可以直接传向量，例如 `long_indices({1000})`。表的中间一列是返回值的示意，向量不能直接用 `std::cout` 整体输出。

| 输入毫秒 | 返回的原下标 | 入口最终打印 |
|---|---|---|
| `{61160, 999, 1000, 1001, 0}` | `[0, 3]` | `2 0 3` |
| `{1001, 0, 1001}` | `[0, 2]` | `2 0 2` |
| `{1000}` | `[]` | `0` |
| `{}` | `[]` | `0` |

第一组考原位置，第二组考重复的值能否保留两个位置，第三组检查严格大于，最后一组防止空序列越界。今天不要求排序、去重或生成音频。

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY46
clang++ -std=c++17 -Wall -Wextra -Wpedantic clip.cpp -o /tmp/ccy_day46_clip && /tmp/ccy_day46_clip
~~~

<a id="pywork"></a>

### 5.2　[Python 练习](messages.py)　从最近的原始消息中取出角色与正文

先读第 4 节，再用上面的四条记录。可以把下面的**输入数据**直接复制到自己的入口中。

~~~python
history = [
    {"role": "user", "content": "门诊须知的编号？"},
    {"role": "assistant", "content": "调用工具：search_knowledge"},
    {"role": "tool", "content": "M-01"},
    {"role": "assistant", "content": "编号为 M-01。"},
]
~~~

| 任务 | 要求 |
|---|---|
| 新函数 | `recent_pairs(messages, count)`。每条输入均有字符串字段 `role`、`content`。count 是要看的**原始消息条数**，不乘 2 |
| 范围 | count 小于等于 0 时返回空列表。否则用切片先取最近 count 条，条数不够时自然取全部 |
| 筛选 | 只保留角色为 user 或 assistant 的消息。保持先后次序，不为被过滤的消息向前补位，不改输入 |
| 返回和使用 | 交回新的列表，里面每项是 `(角色, 正文)` 二元组。函数外打印四次返回值，再对第一组用一次循环解包，用两个变量分别打印角色和正文 |

**先切再筛**是本题的核心。这里把项目的历史选取过程缩成一个小函数。原项目的 `get_history` 接收的是轮数估计值，返回字典列表。本题接收条数，交回元组列表，并为零和负数明确规定了行为。

| 调用 | 应得到的返回值 |
|---|---|
| `recent_pairs(history, 3)` | `[("assistant", "调用工具：search_knowledge"), ("assistant", "编号为 M-01。")]` |
| `recent_pairs(history, 0)` | `[]` |
| `recent_pairs([history[0]], 5)` | `[("user", "门诊须知的编号？")]` |
| `recent_pairs([], 2)` | `[]` |

单引号和双引号显示等价。第一组原范围为下标 1、2、3，过滤后留下 1、3。若结果出现第 0 条，检查是不是把“先筛选”和“先取最近几条”交换了。

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY46
python3 messages.py
~~~

<details>
<summary>如果卡住 10 分钟　先找哪一处</summary>

- C++ 结果是 61160、1001，说明保存了时长。若是 0、1，说明保存了新容器的位置。先在临时输出中把 i 和当前位置的值并排看。确认后移除调试输出。
- Python 数量为 0 却返回多条，查看切片实际是从第几项开始。若只出现角色名和字段名，检查自己拆开的是二元组还是字典。直接迭代字典会得到键。
- 第一轮先看单个输入，第二轮把四组调用一起保留。当天未完成的部分原样留下，下次从首个不符处接着讲。

</details>

## 6　收尾与下一课

[课后总结](课后总结.md)只问六个概念问题。今天的自测在程序中完成。下次会分别核对返回值、顺序与边界、是否实际用到本课语法、是否保留了多组输入，以及理论理解。

**时间只剩 30 分钟时**　5 分钟看第 0.2 节和双语对照，10 分钟写 C++ 第一组，10 分钟写 Python 第一组和零条边界，5 分钟看两次会话的区别。其他项目留待验收。

**DAY47**　把一批换成两批，比较内外层循环各自何时停止。Agent 继续教材 1.1.3 节，追踪工具请求、执行反馈与停止之间的关系。

[第一周](../2027第一周学习计划.md#d4) · [首月](../2027第一个月学习计划.md#w1) · [总方案](../2027实习与校招准备方案.md#book) · [学习与授课总约定](../学习与授课总约定.md)
