# DAY40｜8 × 2 的图，多给一个数会怎样？

**今天只改一处。** 让你已经写好的拆图函数在动手切图之前，先看看收到的像素个数对不对。能自己让同一段程序在 16 个数时返回 4 张，在 17、15 个数时都返回 0 张，就可以收工。

按[准备方案的第一次学习](../2027实习与校招准备方案.md#ten)给今天 **60 分钟**。沿用[授课总约定](../学习与授课总约定.md)的顺序，先跑旧代码，看一个小例子，读三行真实工程，自己动手。今天不用重写类、补一个月的课、刷题、装库或看开源报告。

**如果今天只能坐下 15 分钟**，完成下面前两节，能复现“17 个数照样返回 4 张”就停。下次直接从[为什么程序没发现](#why)接上。此时完成的是复现，修复留到下一次。

## 1. 先看自己已经会的部分　0–10 分钟

打开 Mac 的终端，把下面三行一起粘贴运行。这里的 `cd` 进入旧目录，`clang++` 把两个源文件编成一个临时程序，`&&` 表示前一步成功才做下一步。不会改动 DAY39。

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY39/C++练习 &&
clang++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp frame_input.cpp -o /tmp/ccy_day39 &&
/tmp/ccy_day39
~~~

先看前三行。你原来的程序确实打印了这些内容。

~~~text
4 4
2 2
2*2像素10 11 12 13
~~~

把原图用竖线分组，每块取相邻的两列。

~~~text
第 0 行     10 11 | 20 21 | 30 31 | 40 41
第 1 行     12 13 | 22 23 | 32 33 | 42 43
              ↑
          第一块宽 2 高 2
~~~

第一块按行读就是 `10 11 12 13`。回到你的 [main.cpp 第 17 行](../DAY39/C++练习/main.cpp)，两个 4 各有来历。

~~~cpp
std::cout << four_image.size() << ' ' << four.view_count() << '\n';
~~~

- 左边问 `four_image` 这个结果列表，“你这一次里面有几张图？”
- 右边问 `four` 这个拆图器，“当初创建你的时候，设的是几块？”

目前这两个数碰巧相等。今天会亲手让它们不同。

<details>
<summary>DAY39 实际评阅。想知道自己哪些地方做对了，再展开看</summary>

| 看到的证据 | 我的判断 |
|---|---|
| [你的实现](../DAY39/C++练习/frame_input.cpp)第 9、17、20–24 行 | 下标公式对了。已经用余数判断均分，先给列表建好元素，又按块数循环。DAY38 的这几处错误已经修好 |
| 重新编译旧代码，另用宽 1–12、高 1–3、块数取宽的所有正因数，共 105 组 | 结果张数、尺寸、每一格像素、原图像素保持和配置读取都通过。用只读对象也能调用。块数 0、−1 和 8 列分 3 块会被拒绝 |
| 8×2 给 17 个数仍返回 4 张。宽 1、高 4097，给足 4097 个数，分 1 块也仍然返回 1 张 | 还缺数量和原题上限检查。旧版少一个像素可能越界，我没有拿它直接跑这个输入 |
| [你写的主程序](../DAY39/C++练习/main.cpp)只展示了正常的 4、2 两种配置 | 调用者仍按配置次数读列表。今天先不读列表里的图，下一课再让调用者处理好图和坏图 |
| [模型文件](../DAY39/04_模型实践_多输入模型与训练.py)只有题目注释，[六道短答](../DAY39/课后总结.md)还没有作答 | 没有证据判断多输入训练和闭卷解释。编译器实验和额外输入是我补测的，不算你已独立完成。今天不补交，也不据此打总分 |

</details>

## 2. 给自己的程序一个意外输入　10–20 分钟

**先做一次副本。** 三个练习文件只留了题目注释。用编辑器复制自己写过的内容即可。始终从左边复制到右边，今天只在右边保存。已经做过这一步就跳过，避免盖掉自己的改动。

| 从 DAY39 取 | 放进 DAY40 | 复制哪一段 |
|---|---|---|
| [frame_input.h](../DAY39/C++练习/frame_input.h) | [frame_input.h](C++练习/frame_input.h) | 第 2 行到末尾，头文件今天不改 |
| [frame_input.cpp](../DAY39/C++练习/frame_input.cpp) | [frame_input.cpp](C++练习/frame_input.cpp) | 第 2 行到末尾，保留原有函数和类 |
| [main.cpp](../DAY39/C++练习/main.cpp) | [main.cpp](C++练习/main.cpp) | **只复制第 2–18 行，两句打印结束就停。最后另起一行补一个 `}` 结束 main** |

为什么暂时拿掉第 21–37 行的两段循环？如果返回了空列表，`four.view_count()` 可能仍是 4。循环一进来就会读不存在的第 0 张。**这节只看长度，不取下标。**

以后每改一次都先保存，再用下面三行编译和运行 **DAY40**。

~~~sh
cd /Users/chen/CCY/Algorithm-Learning-Days/DAY40/C++练习 &&
clang++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp frame_input.cpp -o /tmp/ccy_day40 &&
/tmp/ccy_day40
~~~

1. 原封不动运行一次。只出现 `4 4`、`2 2` 两行就准备好了。如果还有整屏像素，先核对复制的行数和当前目录。
2. 在新 `main.cpp` 里找到末尾的 `41` 下方那一行，把 `42,43}};` 改成 `42,43,99}};`。宽高仍是 8 和 2。先猜左边的数，再运行同一条命令。

<details>
<summary>已经跑过，再点这里核对第 17 个数</summary>

还是 `4 4` 和 `2 2`。这一步能复现就够了。若没看到变化，很可能你正好发现了要修的地方。先把 99 留着，改完还要用它。

</details>

<a id="why"></a>

## 3. 为什么程序没发现？怎样让它停下来？　20–40 分钟

### 先算最后一个下标

你在 `crop_colum` 里写过 `i * source.width + start_col + j`。第四块从第 6 列开始，最后一行 `i=1`，这块最后一列 `j=1`。代进去就是 `1 × 8 + 6 + 1 = 15`。

| 实际有几个数 | 能读哪些下标 | 旧程序要读下标 15 时 |
|---:|---|---|
| 16 | 0 到 15 | 正好读到 43 |
| 17 | 0 到 16 | 仍读到 43，多出来的 99 根本没被看见 |
| 15 | 0 到 14 | 下标 15 不存在，结果无法保证。**检查写好前不要跑这组** |

所以要在开始裁剪前比一比“应该有几个”和“实际有几个”。空列表检查也不够，15 和 17 都不为空。

### 教材小例子，先看三张票够不够

[《C++ Primer Plus》第 6 版第 6 章](<../../学习资料/C++/C++ Primer Plus, 6th edition (Stephen Prata).pdf>)，书内第 254 页讲 `if`，260–261 页讲逻辑或及短路，对应 PDF 页序 269、275–276。你已用过 `vector`、`size()`、`if`、`return`。今天用它们决定“该不该继续”。下面是按课本思路写的独立例子，读懂即可，无需抄入练习。

~~~cpp
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    const std::vector<int> tickets{21, 22, 23};
    const std::size_t seats = 4;
    if (tickets.size() != seats) {
        std::cout << "数量不对\n";
        return 0;
    }
    std::cout << "可以入场\n";
}
~~~

1. `tickets` 放三个票号，`tickets.size()` 得到 3，和最后一个票号 23 没关系。`std::size_t` 是 C++ 常用的非负计数类型，来自 `<cstddef>`。用它放座位数，就能和列表长度用同类的数比较。这里 `const` 表示这次不改它。
2. `!=` 读作“不等于”。3 和 4 不等，进入花括号，打印“数量不对”。`return 0;` 结束这个 `main`，下面一句不会执行。把座位改成 3，条件为假，才打印“可以入场”。
3. 你的 `split_views` 返回的是图像列表。已经写过的 `return {};` 在这里就是“返回一个没有任何图的列表，马上结束这次函数调用”。回到 `main` 后还可以打印结果长度。
4. 你原先的 `num_views <= 0 || source.width % num_views != 0` 可以读作“块数不合法，或者不能均分”。`||` 从左往右看，左边成立就不再算右边。因此块数为 0 时不会去做 `8 % 0`。顺序要保留。

### 再看你实习里接触过的 D2SLAM，只读三行

[opticaltrack_utils.cpp 第 44–51 行](../../学习资料/C++/OmniNxt_具备全向视觉感知能力的紧凑型空中机器人/D2SLAM-main/d2frontend/src/opticaltrack_utils.cpp) 的 `opticalflowTrack` 要在当前画面里找上一幅画面中的同一批点。跟踪之前它先做了这个判断。

~~~cpp
if (prev_pts.size() == 0) {
    return std::vector<cv::Point2f>();
}
~~~

`prev_pts` 是上一帧要追踪的点组成的列表。`cv::Point2f` 可以先理解成带横纵坐标的一个点。没有起点，就返回一份空的点列表，后续跟踪不执行。换到今天的函数，**允许继续的条件变成了数据量与尺寸相符**。你只借用“先判断，再决定要不要继续”的写法。

### 动手，只改两参数的 split_views

回到 [DAY40 的 frame_input.cpp](C++练习/frame_input.cpp)。找到带 `int num_views` 的版本。它接收一张图和块数，交回图像列表。你的目标是在创建 `Image_views` 和调用 `crop_colum` 之前，按顺序完成这件事。

- **先挡住范围错误。** 保留已有条件，补上宽或高超过 4096 就拒绝。1 到 4096 含两端，是这道练习的尺寸约定。
- **再算应该有几个数。** 宽和高都合法后才能相乘。你这台 Mac 上，最大是 4096 × 4096，能用当前的 `int` 算。可仿照票的例子，在文件开头加入 `#include <cstddef>`，用 `const std::size_t` 保存这个乘积。
- **用实际个数做决定。** 只要和预期不相等，就交回空列表。相等时让原来拆图的代码继续运行。一次检查同时覆盖多和少。

保持你原来的 `pixles` 和 `crop_colum` 拼写。今天只写新判断，不动循环、类和两个函数的调用关系。

<details>
<summary>卡住 5 分钟再看。只提示一个位置</summary>

先把光标放到原来第一个 `if` 的右花括号之后、创建结果列表之前。找出图中存放全部数字的那个成员，它也能像 `tickets` 一样调用 `.size()`。先拿 17 个数试，确认两个返回长度都变成 0，再去看 15 个数。

</details>

## 4. 今天的作业就是刚才的改动和这五次运行　40–55 分钟

每行从原始 16 个数和 `four(4)` 出发，只按该行改变输入。`two(2)` 一直不动。每次保存后用第二节的 DAY40 命令运行。表中左列输出来自第一句打印，右列来自第二句。

| 输入 | 在 main 里怎样改 | 第一行 | 第二行 |
|---|---|---|---|
| 17 个，分 4 块 | 先保留新添的 99，检查改动有没有生效 | `0 4` | `0 2` |
| 16 个，分 4 块 | 只去掉末尾的 `,99` | `4 4` | `2 2` |
| 15 个，分 4 块 | 先确认写的是“不相等就返回”，再去掉末尾的 `,43` | `0 4` | `0 2` |
| 16 个，分 0 块 | 恢复 43，把 `four(4)` 换成 `four(0)` | `0 0` | `2 2` |
| 16 个，分 3 块 | 把 `four(0)` 换成 `four(3)` | `0 3` | `2 2` |

最后恢复 `four(4)` 和 16 个数，保存。现在再看 `0 4`，左边是本次没有图可以交回，右边是对象仍记着原来的设置。旧主程序如果只看右边，就会去取根本不存在的图。

<details>
<summary>和表不一样时，挑自己的情况看一条</summary>

- 17 个仍有 4 张。先看编译命令指向的目录和改过的文件有没有保存。再确认 `99` 放在像素列表里，改的是带块数的函数。
- 16 个也被拦住。手算一次 `8 % 4` 与 `8 * 2`，看哪一个判断把合格输入拒绝了。
- 编译器说找不到 `pixles` 对应的成员。看你头文件里的原拼写，三个文件要一致。
- 终端报错或程序意外退出。退回 16 个，确认主程序末尾没有两个打印循环。记录首行错误，先不加下一个测试。

</details>

## 5. 留下能接回来的两句话　55–60 分钟

去 [课后总结](课后总结.md) 写前两题，贴一行自己的实际输出就够了。没完成也可以写停在哪个输入，下次从它开始。后面三题自选。**正文到这里结束。**

DAY41 继续用现在的 `four`，让它依次接到好图、坏图、好图，练习怎样按返回结果取图。再下一次让 Python 把三次成败变成一条记录。将来 [端侧助手](../../端侧AI/开源项目分析报告.md#own) 回答“到底成功处理了几张”时，正好需要这条记录。DAY39 的多输入模型留在[复学第 8–10 次](../2027实习与校招准备方案.md#ten)，分前向、更新一步、完整训练三次接回。

---

<a id="day39-answers"></a>

## 备查｜DAY39 示范与短答，今天不用看

<details>
<summary>① DAY39 的 C++。保留已经写对的类，再补一段可运行的验证</summary>

你的 [头文件](../DAY39/C++练习/frame_input.h) 和 [源文件](../DAY39/C++练习/frame_input.cpp) 已经实现了类。下面是等价的三个定义，供你核对 `::`、对象里的块数和参数。原构造函数在函数体里赋值可以保留。

~~~cpp
ImageSplitter::ImageSplitter(int parts) {
    num_views = parts;
}

int ImageSplitter::view_count() const {
    return num_views;
}

std::vector<Image> ImageSplitter::split(const Image& source) const {
    return split_views(source, num_views);
}
~~~

以下是独立的验证用 `main.cpp`，和 DAY39 现成的 `frame_input.cpp`、`frame_input.h` 配合，在临时目录测试即可，别覆盖旧作业。它只测试旧代码可以处理的场景。缺像素和额外像素的验证就是今天的练习。

~~~cpp
#include "frame_input.h"
#include <cassert>
#include <iostream>

int main() {
    const Image img{8, 2, {10,11,20,21,30,31,40,41,
                           12,13,22,23,32,33,42,43}};
    const ImageSplitter four(4), two(2), zero(0);
    const auto a = four.split(img);
    const auto b = two.split(img);
    assert(a.size() == 4 && b.size() == 2);
    assert(a[0].width == 2 && a[0].height == 2);
    assert((a[0].pixles == std::vector<int>{10,11,12,13}));
    assert(b[1].width == 4 && b[1].height == 2);
    assert((b[1].pixles == std::vector<int>{30,31,40,41,32,33,42,43}));
    assert(zero.split(img).size() == 0);
    assert(split_views(img, 3).size() == 0);
    assert(split_views(img).size() == 4);
    const Image other{12, 3, std::vector<int>(36, 7)};
    const auto c = four.split(other);
    assert(c.size() == 4);
    assert(c[3].width == 3 && c[3].height == 3);
    assert(c[3].pixles == std::vector<int>(9, 7));
    assert(four.view_count() == 4 && two.view_count() == 2);
    std::cout << "DAY39 C++ OK\n";
}
~~~

`auto` 让编译器由右边推断类型，这里的三个结果都是图像列表。`assert` 用来核对预期，先查张数再读下标。测试最后改用一张 12×3 的新图，才能检查有没有把旧图的尺寸写死。你自己的两个正常用例有效，空结果时的读取问题单独留给下一课。

</details>

<details>
<summary>② DAY39 多输入模型。等复学第 8–10 次再按需核对</summary>

复用 [DAY38 的类](../DAY38/04_模型实践_从逐条损失理解验证.py)，在临时副本的**同一文件末尾**添加下面的示范，这样 `Trainer.train` 调用的是新的 `batch_gradient`。这里训练集非空，损失沿用半平方误差。第一个变化是一次预测要接收一排数，第二个是每个权重都得拿到自己的梯度。无需重抄评价器。

~~~python
class MultiInputNeuron:
    def __init__(self, weights, bias):
        assert len(weights) > 0
        self.weights = weights.copy()
        self.bias = bias

    def forward(self, features):
        assert len(features) == len(self.weights)
        result = self.bias
        for j in range(len(features)):
            result += self.weights[j] * features[j]
        return result


def batch_gradient(model, data):
    n = data.size()
    assert n > 0
    dw = [0.0] * len(model.weights)
    db = 0.0
    for i in range(n):
        x, y = data.get_item(i)
        error = model.forward(x) - y
        for j in range(len(dw)):
            dw[j] += error * x[j]
        db += error
    return [v / n for v in dw], db / n


class VectorGradientDescent:
    def __init__(self, learning_rate):
        self.learning_rate = learning_rate

    def step(self, model, g_weights, g_bias):
        assert len(g_weights) == len(model.weights)
        for j in range(len(g_weights)):
            model.weights[j] -= self.learning_rate * g_weights[j]
        model.bias -= self.learning_rate * g_bias


probe = MultiInputNeuron([2, -1], 1)
assert probe.forward([1, -1]) == 4
assert probe.forward([1, 1]) == 2
assert MultiInputNeuron([1, 2, -1], 0.5).forward([2, 3, 4]) == 4.5

data = RegressionDataset([[-1,-1], [-1,1], [1,-1], [1,1]], [0,-2,4,2])
loss = SquaredLoss()
opt = VectorGradientDescent(0.1)
one = MultiInputNeuron([0, 0], 0)
assert batch_gradient(one, data) == ([-2, 1], -1)
first = Trainer(one, data, loss, opt).fit(1)
assert len(first) == 2 and first[0] == 3 and abs(first[1] - 2.43) < 1e-10
print(first, one.weights, one.bias)

model = MultiInputNeuron([0, 0], 0)
history = Trainer(model, data, loss, opt).fit(100)
assert len(history) == 101 and history[-1] < 1e-6
print(history[-1], model.weights, model.bias)
before = (model.weights.copy(), model.bias)
val = RegressionDataset([[0,0], [1,0], [0,1]], [1,3,0])
test = RegressionDataset([[0.5,-0.5], [-0.5,0.5]], [2.5,-0.5])
for group in [val, test]:
    print(LossEvaluator(group, loss).evaluate(model))
    for i in range(group.size()):
        x, y = group.get_item(i)
        prediction = model.forward(x)
        assert abs(prediction - y) < 0.01
        print(x, prediction)
assert before == (model.weights, model.bias)
~~~

把训练样本 `[1,-1]` 和目标 4 拿出来看。初始预测 0，误差 −4。它对两项权重梯度的贡献分别是 −4 和 4，对偏置的贡献是 −4。四条都算完才取平均。外层 `i` 选样本，内层 `j` 选特征。若把更新写进取样循环，就不能再用这里的一步批量更新结果核对。

</details>

<details>
<summary>③ DAY39 的六道短答和阶段核验参考</summary>

1. `8/4` 是 2。DAY38 把商不为零写成拒绝条件，结果正常图也返回空，随后取下标就出错。均分要看余数。即使条件修好，空容器也没有位置可按下标赋值。DAY39 先建好所需元素，第一块是 `10 11 12 13`。
2. `ImageSplitter::` 说明这个定义属于哪个类。`four` 保存自己的 4，`two` 保存自己的 2。`source` 是这次传进来的图。`private` 限制谁能直接访问成员，每个对象仍各有自己的数据。
3. `const Image&` 约束通过这份引用对图的操作。末尾 `const` 约束方法对当前对象普通成员的修改。只去掉源文件定义末尾的 `const`，我在临时副本实测提示 `out-of-line definition of 'split' does not match any declaration in 'ImageSplitter'`。头文件声明的是只读版本。
4. [getOdometry() 的定义](../../学习资料/C++/OmniNxt_具备全向视觉感知能力的紧凑型空中机器人/D2SLAM-main/d2vins/src/estimator/d2estimator.cpp)用当前对象保存的无人机编号 `self_id` 调用带编号的重载。`estimator->getMotionPredict(stamp)` 可以读成“通过 estimator 找到它指向的对象，调用该对象的方法，传入时间戳”。
5. `2×1 + (−1)×(−1) + 1 = 4`。第二个特征改成 1，结果变 2。权重列表沿同一条样本的特征数，数据集外层沿样本条数。
6. 四个误差依次为 `0, 2, -4, -2`。平均梯度为 `[-2,1]` 和 `-1`。学习率 0.1，更新一次得到 `[0.2,-0.1]` 和 `0.1`。从零另跑 100 次，参考末损失约 `2.12e-9`，测试预测约 `2.49993` 和 `-0.49999`。数据集、损失、评价器和训练器都能复用。

以上是老师给出的核对依据。DAY39 阶段核验的独立写成员函数、换输入解释下标、两特征训练和测试，均保留为待独立核验。今天不用补写这些内容。

</details>
