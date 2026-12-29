# DAY43｜C++ 与 Python 的 continue 语句 · Agent 的 Top-K 候选

[DAY42 讲评与示范](#review) · [C++](#cpp) · [Python](#python) · [Agent](#agent) · [代码复测](#tests) · [五道短答](课后总结.md)

**第一周第 1 天，90 分钟。** 昨天两个函数已经能判断一条记录。今天有三条，第二条不合格，第三条仍然有用。你已经会写 `for`，这次新学的是如何明确地让程序跳过第二条后面那几句，继续处理第三条。

| 学科 | 今天的知识点 | 学完能独立做到 |
|---|---|---|
| C++ | 循环控制语句 `continue;` | 用在范围 `for` 中，判断本轮哪些语句被跳过 |
| Python | 循环控制语句 `continue` | 按缩进识别循环体，分清跳过一条和退出函数 |
| AI Agent | Top-K 候选 | 给定顺序和 K 值，能分别算出候选数与可引用数 |

**今天不考**　向量数据库、语音模型、内存管理、工程构建和异常语法。下面的真实项目各有几行依赖代码，读懂它在本轮做什么就够了。示范是另一个场景，自己的两份练习留白。

<a id="review"></a>

## 0　DAY42 讲评　5 分钟

我编译运行了 [clip.cpp](../DAY42/clip.cpp)，也运行了 [evidence.py](../DAY42/evidence.py)。两份原件都留下了正常样例。下面的其他输入是我直接调用你的函数加测的，不算作你已经独立交过的验证。

| 项目 | 你的程序实测结果 | 评语 |
|---|---|---|
| C++ 正常样例 | `1200 2350 预约去哪办 1` | 换算和返回对象都正确，DAY41 漏乘 10 的问题已修好 |
| C++ 12 组 | 9 组通过。12 组的时间和文字均保存正确，3 组在判断时误拒绝 | 时间次序、相等、空串已经会判断。需要核对上限的单位 |
| Python 15 组 | 15 组通过。`answer` 4 组，`check_source` 5 组，`no_hit` 6 组 | 都返回了新字典，原输入未被修改。你已能分别处理缺键、空串、缺正文和正常命中 |

### 最小反例　为什么多 1 个刻度，答案变了？

读你写的 [clip.cpp 第 13–21 行](../DAY42/clip.cpp)。起点固定为 0，文字均非空。

| 给 `make_clip` 的终点刻度 | `clip.to_ms` | 你的 `can_search` | 按题意 |
|---:|---:|---:|---:|
| 6000 | 60000 | 1 | 1 |
| 6001 | 60010 | 0 | 1 |

[原题](../DAY42/DAY42_课程与作业.md#cpp)约定输入上限是 **60000 个刻度**。第 21 行的 `clip.to_ms > 60000` 却在检查 **60000 毫秒**。输入合法的最大值换算后为 600000 毫秒。因此第一处失败在 `can_search`，不用改 `make_clip`。另外两条失败输入为 `(59999, 60000)` 和 `(60000, 60000)`，文字均非空。

按原题给定的输入范围，判断函数只需要检查时间顺序和非空原文。若以后需要接收不受信任的原始输入，可在转换前按刻度检查。若要检查已换算的字段，就使用同单位的上限。**今天复用前一课的函数时，只在 DAY43 的练习副本里改这一处。**

<details>
<summary>DAY42 C++ 示范答案　验证了原边界和换例</summary>

~~~cpp
#include <iostream>
#include <string>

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

int main() {
    Clip a = make_clip(120, 235, "预约去哪办");
    Clip b = make_clip(0, 6001, "长录音");
    Clip c = make_clip(10, 10, "等长");
    Clip d = make_clip(10, 9, "倒置");
    Clip e = make_clip(120, 235, "");

    std::cout << a.from_ms << ' ' << a.to_ms << ' '
              << a.text << ' ' << can_search(a) << '\n';
    std::cout << can_search(b) << ' ' << can_search(c) << ' '
              << can_search(d) << ' ' << can_search(e) << '\n';
    return 0;
}
~~~

你的分两步计算局部变量再返回的写法同样正确。示范明确包含 `<string>`，只调整判断的范围。示范两行输出为 `1200 2350 预约去哪办 1` 与 `1 1 0 0`。原来的 12 组输入复测全部通过。仅在 DAY42 原题的 0–60000 刻度前提下使用这个版本。

</details>

<details>
<summary>DAY42 Python 示范答案　你的两个函数都可以保留</summary>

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


a = {"content": "去一楼服务台", "metadata": {"source": "办理指南"}}
b = {"content": "去一楼服务台", "metadata": {}}
c = {}
print(choose_action(extract_evidence(a)))
print(choose_action(extract_evidence(b)))
print(choose_action(extract_evidence(c)))
~~~

三行依次输出 `answer`、`check_source`、`no_hit`。示范也通过了相同的 15 组测试。这里把两个调用写在一起，等价于先把 `extract_evidence` 的结果放进变量再传给 `choose_action`。初学时保留你的中间变量更容易排错。

</details>

<details>
<summary>DAY42 五题参考回答与分项评语　未作答的项目记待验</summary>

[你的理论页](../DAY42/课后总结.md)五个位置尚未作答。以下是示范，先按你的理解对照。不要求补抄。

1. 正常例打印 `1200 2350 预约去哪办 1`。单位由 `make_clip` 换算。若仅有标签文字，就得重新提取数字并确认单位，才能比较先后。
2. `10,10` 得 `100,100`，允许查。`10,9` 得 `100,90`，不允许查。两个输入都保留原始次序，`can_search` 才负责判断。
3. B 的证据是 `{"content":"去一楼服务台","source":""}`，动作是 `check_source`。如果提前用“来源待核”填空，简单的非空判断会把这段占位文字错当成有来源。
4. [agent_loop.py 171-183](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/core/agent_loop.py) 中，右边的 `tool_result` 接收的是 `agent.execute_tool` 的执行结果。你第 43 行的 `evidence` 也在连接两次调用，第 46 行把它交给 `choose_action`。
5. C 的输入有效，需要发起检索，固定结果为空。D 连问题正文都没有，先在 `can_search` 处停下。排查时先看这个返回值，再查有无实际工具调用记录。老师分别运行了两侧函数，没有把两份程序接成自动问答服务。

| 评价项 | 当前证据 |
|---|---|
| 概念 25 | 已能区别“保存字段”和“作决定”。数值单位需要再练，理论短答待验 |
| 正确性 30 | C++ 上限误判有明确反例，Python 两函数在约定输入内通过全部加测 |
| 独立分析与调试 20 | 尚无独立排错过程或提示使用记录，待验 |
| 测试、边界与复杂度 15 | 两个入口只保留正常例。其余换例是教师补测。昨日没有要求额外复杂度报告 |
| Git 记录与表达 10 | 函数命名和注释能帮助阅读，尚未看到个人复测说明 |

按部分提交处理，暂不给总分。下一步用三条输入连续运行，观察遇到第二条不合格时程序会不会漏掉第三条。

</details>

<a id="cpp"></a>

## 1　C++ 的 continue 语句　25 分钟

### 1.1 先用已学的 for 认识新语句

[《C++ Primer Plus》第 6 版](<../../学习资料/C++/C++ Primer Plus, 6th edition (Stephen Prata).pdf>)第 5 章的循环、第 6 章的分支与循环控制。今天只取 `continue` 这一项。

**含义**　程序执行到 `continue;` 后，当前这一轮剩下的语句都不执行，转到所属循环的下一轮。范围 `for` 会尝试取下一个元素。没有下一个，循环自然结束。已经执行过的语句不会被撤销。

老师用读卡器举例。正数代表读到了卡号，0 代表没读到。每次都要留下“扫描过”的记录，只有有效卡号才打印“放行”。

~~~cpp
#include <iostream>
#include <vector>

int main() {
    std::vector<int> cards = {7, 0, 9};
    for (int card : cards) {
        std::cout << "扫描 " << card << '\n';
        if (card == 0) {
            continue;
        }
        std::cout << "放行 " << card << '\n';
    }
    std::cout << "结束\n";
    return 0;
}
~~~

| 本轮的 `card` | `continue;` 前已打印 | 条件 `card == 0` | 之后会执行什么 |
|---|---|---|---|
| 7 | 扫描 7 | 假 | 打印“放行 7” |
| 0 | 扫描 0 | 真 | 不打印“放行 0”，取出 9 |
| 9 | 扫描 9 | 假 | 打印“放行 9”，随后离开循环 |

最后只打印一次“结束”，因为它在 `for` 的右花括号外。把输入换成 `{0, 0}` 时，只会打印“扫描 0”两次和“结束”一次。若在原来的 `continue;` 位置写 `return 0;`，整个 `main` 在扫描 0 时结束，9 和“结束”就看不到了。

**今天最有用的判断方法**　先确定哪几句对每个元素都执行，再确定哪几句只对合格元素执行。错误计数放在 `continue;` 前才会生效，成功计数应放到筛选之后。

### 1.2 真正的 Whisper 为什么需要它

打开 [cli.cpp 1151-1153](../../whisper.cpp-master/examples/cli/cli.cpp)。这个文件是命令行入口。以下是循环开头，`f` 表示当前文件的下标。

~~~cpp
for (int f = 0; f < (int) params.fname_inp.size(); ++f) {
    const auto & fname_inp = params.fname_inp[f];
~~~

跳过中间的文件输出配置。继续看同一个循环里的 [cli.cpp 1204-1208](../../whisper.cpp-master/examples/cli/cli.cpp)。

~~~cpp
if (!::read_audio_data(fname_inp, pcmf32, pcmf32s, params.diarize)) {
    fprintf(stderr, "error: failed to read audio file '%s'\n", fname_inp.c_str());
    n_failed++;
    continue;
}
~~~

1. `read_audio_data` 尝试读取当前文件，失败时交回 `false`。前面的 `!` 把它反过来，失败时进入这个分支。`::` 在这里帮助确定被调用的函数。其余参数只当成这次读取所需的容器与选项。
2. `fprintf` 打一行错误，`n_failed++` 把失败次数加一。即使马上执行 `continue;`，已经加过的次数也保留。
3. 这次是带下标的 `for`，下一步先执行 `++f`，再检查是否还有文件。因此坏文件不会继续进入这轮推理，但下一份仍有机会处理。
4. [cli.cpp 1396-1404](../../whisper.cpp-master/examples/cli/cli.cpp) 在所有文件处理后再看总失败数。有一项失败时整个命令仍会报告失败。

**我对这个版本的实测**　用之前由本机同版源码构建的 CPU 程序，依次传两秒静音 WAV、内容损坏的 WAV、另一份静音 WAV。第 1 和第 3 份各有 JSON 输出，第 2 份报读取错误，最终退出码为 11。仓库的测试权重是空的，这只验证了循环和错误处理，没有验证识别准确率。

### 1.3 轮到你　[clip.cpp](clip.cpp)

**已有代码怎样复用。** 从 DAY42 拿 `Clip`、`make_clip` 和修正后的 `can_search`，不要带上原来的 `main`。你可以复用自己昨天的代码。加入 `<iostream>`、`<string>`、`<vector>` 所需声明。写今天的新函数和新的 `main`。本课只是把文件级的跳过行为迁移到片段级，Whisper 原库没有下面的练习函数。

| 项目 | 具体要求 |
|---|---|
| 函数 | `int count_searchable(const std::vector<Clip>& clips)` |
| 输入 | 一批昨天创建的片段。`const std::vector<Clip>&` 是你用过的只读引用。遍历一条记录的写法是 `for (const Clip& clip : clips)`，其中 `clip` 是本轮的一个元素 |
| 新知识 | 复用 `can_search` 判断当前片段。用一次 `continue;` 跳过不合格的片段。你自己决定成功计数放在哪一行 |
| 返回 | 返回所有可以提交的片段总数。函数中不打印。由 `main` 创建数据、调用并打印 |
| 不要求 | 不读音频文件、不写循环嵌套、不安装 Whisper。没有有效片段就返回 0 |

先用 `make_clip` 按下面三组输入创建记录。每个时间参数都是原始刻度。你已会使用花括号初始化向量，可把三次函数调用的返回值按顺序放进去。

| 项 | 起点 | 终点 | 文字 | 能否查询 |
|---|---:|---:|---|---|
| A | 120 | 235 | 预约去哪办 | 能 |
| B | 10 | 9 | 时间倒置 | 不能 |
| C | 0 | 6001 | 周末也能办吗 | 能 |

预期总数 **2**。C 专门保留了昨日的上限反例。如果算出 1，先单独跑 `can_search(C)`，确认是循环没有走到 C，还是昨天的判断仍然把它拒绝了。

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY43
clang++ -std=c++17 -Wall -Wextra -Wpedantic clip.cpp -o /tmp/ccy_day43_clip &&
/tmp/ccy_day43_clip
~~~

<a id="python"></a>

## 2　Python 的 continue 语句　25 分钟

### 2.1 先看缩进，找到本轮的终点

对照《Python 编程：从入门到实践》第 7 章与[官方控制流教程](https://docs.python.org/zh-cn/3/tutorial/controlflow.html)。Python 用缩进表达哪几行在循环体里。`continue` 单独占一行，不需要 C++ 的分号。

~~~python
def scan(cards):
    for card in cards:
        print("扫描", card)
        if card == 0:
            continue
        print("放行", card)
    print("结束")

scan([7, 0, 9])
~~~

这个例子和前面的 C++ 会打印相同的六行。请先只看竖向对齐关系。

- `continue` 缩进在 `if` 里，卡号为 0 才执行。
- `print("放行", card)` 与 `if` 对齐，仍在 `for` 里。因此当次可以被跳过，下一轮还能执行。
- `print("结束")` 与 `for` 对齐，表示整个遍历结束后再执行一次。空列表同样会打印这一行。

**接回你的代码。** 昨天的 `choose_action` 只负责一个输入，碰到没有正文就可以立即 `return "no_hit"`。今天的外层函数要收集一整批。内部函数的 `return` 回到外层调用处，外层的 `continue` 再去取下一个元素。要是外层自己提前 `return`，后面的候选就完全没有机会了。

### 2.2 医疗助手怎样跳过一条损坏的记录

读 [milvus_kb.py 213-228](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/knowledge/milvus_kb.py)。真实的 `search` 可能收到多组候选。今天只盯住内层 `for hit in hits` 和函数末尾的 `return`。

~~~python
documents = []
for hits in results:
    for hit in hits:
        try:
            documents.append({
                "id": hit["id"],
                "content": hit["entity"]["content"],
                "metadata": json.loads(hit["entity"]["metadata"]),
                "score": 1 - hit["distance"]
            })
        except Exception as e:
            logger.warning(f"Failed to parse result: {e}")
            continue

logger.debug(f"Found {len(documents)} documents")
return documents
~~~

摘录只调整整体缩进、空行和行尾注释。`json.loads` 在这里尝试读出元数据，`try/except` 先当成“尝试读取，失败就记一条警告”。你今天不用写异常处理。

**一个容易忽略的实情**　这份原码的 `continue` 位于内层循环体最末端。删掉这一行，当前版本也会自然进入下一次循环。它在这里把“跳过这条”的意图明写出来。真正让坏记录没被加入的是构造字典时解析出错，`append` 没有完成。在今天的练习里，你会把 `continue` 放在追加动作之前，才能看到这个语句对结果的直接影响。

### 2.3 轮到你　[evidence.py](evidence.py)

从昨天复用 `extract_evidence` 和 `choose_action` 两个已通过的函数。只拿函数定义，不带昨天底部的测试输出。自己写 `collect_sources(hits)` 和调用。输入是一层列表，每条记录仍是昨天约定的格式。这里按“能否引用”筛选，原项目的上段代码按“能否解析”筛选，两个条件需要分清。

~~~python
hits = [
    {"content": "去一楼服务台", "metadata": {"source": "办理指南"}},
    {"content": "可在线预约", "metadata": {}},
    {"content": "周六也开放", "metadata": {"source": "窗口公告"}},
]
~~~

| 项目 | 具体要求 |
|---|---|
| 函数 | `collect_sources(hits)` 交回一个新的来源名称列表 |
| 今天新增 | 对每条记录复用昨天的两个函数。如果动作不等于 `"answer"`，用 `continue` 跳过本轮剩余处理 |
| 结果 | 只保留能引用的来源名称，保持先后顺序。同名重复时也保留。不改输入。空列表交回空列表 |
| 自测 | 上例应为 `["办理指南", "窗口公告"]`。在函数外打印。Python 显示单引号也对 |

只回忆一个旧操作。`names.append("甲")` 会把“甲”放进列表尾部。原来 `names` 为 `["乙"]` 时，它会变成 `["乙", "甲"]`。`append` 返回 `None`，不要把返回值重新赋给 `names`。

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY43
python3 evidence.py
~~~

<a id="agent"></a>

## 3　AI Agent 的 Top-K 候选　15 分钟

**Top-K** 表示按检索器的排名，最多取前 K 条作为候选。先假设顺序已经给定。K 约束的是从检索器取回的数量，后面能解析、能引用的记录可能更少。

在 [search.py 21-27](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/.claude/skills/search-knowledge/script/search.py) 的 `search_knowledge` 里，`max_results` 默认是 5。跟到 [search.py 41-46](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/.claude/skills/search-knowledge/script/search.py)。

~~~python
results = kb.search(
    query=query,
    top_k=max_results,
    filter_type=None
)
~~~

然后看 [milvus_kb.py 199-207](../../Agent开发/居丽叶简历项目：医疗助手/medix-agent-swarm/knowledge/milvus_kb.py)。`top_k` 又被交给下面这个调用的 `limit` 参数。

~~~python
results = self.milvus_client.search(
    collection_name=self.collection_name,
    data=[query_vector.tolist()],
    limit=top_k,
    filter=filter_expr,
    output_fields=["content", "metadata"]
)
~~~

只沿着 `max_results → top_k → limit` 向下读。今天不要求构造向量。检索结束后还有前面读过的解析循环，之后个人练习再检查资料能否引用。

### 先预测，再用刚才的函数验证

顺序固定为“办理指南、有正文但无来源、窗口公告”。先给你的函数传前两条，再传完整三条。可以手动建立两个列表，不必提前学习切片。把实际得到的两个列表写在课后总结里。

<details>
<summary>预测后对照　为什么 K 加一，结果可能不同</summary>

| K | 取到的候选 | 当前练习中可保留的来源 |
|---:|---|---|
| 2 | 第一、第二条 | 办理指南 |
| 3 | 第一、第二、第三条 | 办理指南、窗口公告 |

当 K 为 2 时，第三条压根没交给循环。`continue` 只能让你继续看已经交来的下一条，它不会主动要求数据库补齐数量。

**老师另做了一次原项目实验。** 我单独运行了本机 `MedicalKnowledgeBase.search` 的函数体，用固定向量和固定检索响应代替外部服务。第一、第三条可以解析，第二条的元数据是损坏的 JSON。K 取 2 时留下编号 1，取 3 时留下 1 和 3。这里是解析失败。你自己练习的第二条是合法的空元数据，解析后依然缺少可核对的来源。这是两个不同的筛选环节。

</details>

<a id="tests"></a>

## 4　课后代码题　10 分钟

继续用同一批数据。保留函数外的多次调用，每门语言只交一个文件。C++ 用 A、B、C 三个片段，Python 用上面三条命中。各自第二条都不合格，但原因不同。

| 轮次 | 输入顺序 | C++ 应返回 | Python 应返回 | 能发现的错误 |
|---|---|---:|---|---|
| 1 | 第 1、2、3 条 | 2 | `["办理指南", "窗口公告"]` | 中间跳过后还能继续 |
| 2 | 第 2、3 条 | 1 | `["窗口公告"]` | 首条无效就提前结束 |
| 3 | 只给第 2 条 | 0 | `[]` | 所有项都无效时错误追加 |
| 4 | 空向量、空列表 | 0 | `[]` | 没有任何迭代时是否仍返回正确结果 |

<details>
<summary>遇到问题才打开　怎样分清是昨天的函数错，还是今天的循环错</summary>

1. 暂时在判断前打印当前文字，确认循环实际看到了几条。
2. 再打印当前判断结果。C++ 确认第三条的 60010 毫秒没有被拒绝。Python 第二条应为 `check_source`。
3. 在成功计数或追加位置再看一次。如果这里出现了第二条，检查 `continue` 的条件是否反了。若完全看不到第三条，查外层函数是否提前 `return`。
4. 恢复正式输出，保留能复现差异的两组输入。十分钟还没定位，就留下实际结果，下一课从这里接。

</details>

## 5　收尾　10 分钟

[打开五道短答](课后总结.md)。今天只提交 [clip.cpp](clip.cpp)、[evidence.py](evidence.py) 和短答。评价时分开看输出正确、是否真的用到了 `continue`、能否说明哪句被跳过。若用普通 `if` 得到正确输出，计算仍算正确，另用一个小片段验证今天的语法即可。

**只有 25 分钟时**　两门各用 8 分钟完成第一轮，6 分钟比较 K 等于 2 和 3，3 分钟留下输出和卡点。其余项目记待验。

**下一课学 `break`。** 今天要检查全部记录。明天改成一旦已经拿够了希望保留的条数，就提前离开当前循环。

[第一周](../2027第一周学习计划.md#d1) · [第一个月](../2027第一个月学习计划.md#w1) · [总方案](../2027实习与校招准备方案.md#tree) · [学习与授课总约定](../学习与授课总约定.md)
