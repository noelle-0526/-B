# 自习室计费单

姓名：李子诺
学号：202614870308

## 功能

本项目是第四章「自习室计费单」延伸至第六章的扩展实现（C++17）。在保留原有 `Time` 与 `StudySession` 类及计费规则的基础上，新增对象数组、`std::string` 姓名、指针查找与批量统计能力，并完成了 vector 拓展。

- **保留计费规则**：按 30 分钟一段计费，不足 30 分钟按一段计；标准座每段 2 元、安静座每段 3 元，总费用 = 段数 × 单价。记录初始为「使用中」，时长与费用均为 0；仅当结束时间晚于开始时间时 `finish` 返回 `true` 并结算，重复结算或结束时间不晚于开始时间返回 `false`，状态不变。
- **① 对象数组**：用 `StudySession records[]` 保存 3 条不同编号的记录。
- **② string 姓名**：每条记录增加 `std::string name` 成员，并新增 `getId()` / `getName()` / `setName()`，姓名中的空格完整保留（如 `Chen Ming`）。
- **③ 指针查找**：`findById(records, n, id)` 遍历前 n 个元素，匹配编号时返回该元素地址 `&a[i]`，未找到返回 `nullptr`；找到后通过指针 `p->finish(...)` 完成结算。
- **④ 批量统计**：`countFinished` 统计已结束记录数，`totalFee` 累加总费用，并遍历显示全部记录。
- **⑤ 拓展 A（vector）**：用 `std::vector<StudySession>` 作为容器，`push_back` 追加记录后再显示、统计与查找。

## 编译与运行

需要支持 C++17 的编译器（如 g++ / clang++）。在项目目录下执行：

```
g++ -std=c++17 study.cpp extension_vector.cpp main.cpp -o studyroom
./studyroom
```

文件说明：
- `study.h` / `study.cpp`：`Time` 与 `StudySession` 类定义与实现。
- `extension.h` / `extension_vector.cpp`：数组函数 `findById` / `countFinished` / `totalFee` 与 vector 拓展 `runVectorExtension`。
- `main.cpp`：测试用例 1–11、演示数据汇总与拓展调用入口。

## 测试结果摘要

程序内置 `check()` 断言，逐条覆盖任务书第 3 页必做测试，预期全部 PASS：

| 编号 | 场景 | 预期结果 |
|---|---|---|
| 1 | 默认 Time；Time(8,10) | 00:00 / 0min；08:10 / 490min |
| 2 | 新记录未结束 | isFinished=false，时长与费用均为 0 |
| 3 | 标准座55min；安静座91min | 4元；12元 |
| 4 | 标准座30min；31min | 2元；4元 |
| 5 | 结束时间=早于开始，再给合法时间 | 前两次 false，合法结束 true |
| 6 | 再次结束已完成记录 | false，费用与结束时间不变 |
| 7 | 查找首/末/缺失编号 | 101、303 返回对应地址；999 返回 nullptr |
| 8 | 通过 101 号指针结算 | records[0] 已结束，其余不变 |
| 9 | 汇总；n=0 | 已结束 2 条、总费用 16 元；n=0 时两项均为 0 |
| 10 | 复制未结束的 101 为 backup | 原记录 4 元，backup 2 元，互不影响 |
| 11 | 姓名含空格读取显示 | 空格保留，姓名完整 |

演示数据汇总：已结束 2 条、使用中 1 条、总费用 16 元。

## 拓展方向

完成 **A · vector**：将记录容器改为 `std::vector<StudySession>`，用 `push_back` 追加第 4 条记录后再显示与统计，并通过 `vec.data()` 取回底层地址复用 `findById` 查找。

## GitHub
仓库地址：https://github.com/noelle-0526/-B/tree/202614870308
本次提交：（请填写本次提交的 commit 信息 / 记录）
