# TestLogAnalyzer - 测试日志分析工具

一个用C++编写的命令行测试日志分析工具，可以解析测试日志文件、统计测试数据、生成文本报告。

## 功能特性

- ✅ 支持多种日志格式自动解析（正则表达式匹配）
- ✅ 统计测试通过率、失败率、错误率
- ✅ 识别失败和耗时最长的测试用例
- ✅ 生成文本格式测试报告
- ✅ 导出CSV格式数据
- ✅ 命令行工具，支持批量处理

## 技术栈

- **C++11** - 标准C++实现
- **STL** - vector, map, regex, fstream等
- **正则表达式** - 日志解析

## 项目结构

```
test-log-analyzer/
├── main.cpp           # 主程序（约350行）
├── Makefile           # 构建配置
├── README.md          # 项目文档
├── sample_test.log    # 示例日志文件
└── .gitignore         # Git忽略文件
```

## 编译与运行

### 编译

```bash
make
```

### 运行

```bash
# 基本用法
./log_analyzer sample_test.log

# 生成文本报告
./log_analyzer sample_test.log -o report.txt

# 导出CSV数据
./log_analyzer sample_test.log -c data.csv

# 同时生成报告和CSV
./log_analyzer sample_test.log -o report.txt -c data.csv

# 查看帮助
./log_analyzer -h
```

### 清理

```bash
make clean
```

## 支持的日志格式

工具支持以下三种常见的测试日志格式：

**格式1：**
```
test_name [PASS] 1.23s
test_name [FAIL] 2.45s
```

**格式2：**
```
test_name: PASS (1.23s)
test_name: FAIL (2.45s)
```

**格式3：**
```
Test: test_name Status: PASS Time: 1.23s
Test: test_name Status: FAIL Time: 2.45s
```

## 输出示例

### 命令行输出

```
正在分析日志文件: sample_test.log

================================================================================
测试统计报告
================================================================================

基本统计:
  总测试数: 20
  通过: 15 (75.0%)
  失败: 3 (15.0%)
  错误: 2 (10.0%)

时间统计:
  总耗时: 20.45s
  平均耗时: 1.02s
  最长耗时: 3.21s
  最短耗时: 0.29s
================================================================================

失败的测试 (5):
--------------------------------------------------------------------------------
测试名称                             状态        耗时
--------------------------------------------------------------------------------
test_register                        FAIL      1.23s
test_delete_account                  ERROR     2.15s
test_search_users                    FAIL      0.98s
test_comment_post                    FAIL      1.12s

耗时最长的测试 (Top 5):
--------------------------------------------------------------------------------
测试名称                             状态        耗时
--------------------------------------------------------------------------------
test_export_data                     PASS      3.21s
test_admin_dashboard                 PASS      2.34s
test_delete_account                  ERROR     2.15s
test_upload_avatar                   PASS      1.87s
test_user_analytics                  PASS      1.76s
```

## 核心功能说明

### TestResult结构体
存储单个测试结果：
- `testName` - 测试名称
- `status` - 测试状态（PASS/FAIL/ERROR）
- `duration` - 测试耗时（秒）

### TestLogAnalyzer类

主要方法：

1. **parseLog()** - 解析日志文件
   - 使用正则表达式匹配多种日志格式
   - 提取测试名称、状态、耗时信息
   - 自动识别日志格式

2. **calculateStatistics()** - 计算统计数据
   - 统计各状态的测试数量
   - 计算总耗时、平均耗时、最大/最小耗时
   - 使用map存储状态计数

3. **printStatistics()** - 打印统计信息
   - 格式化输出基本统计和时间统计
   - 使用iomanip库实现对齐和精度控制

4. **printFailedTests()** - 打印失败的测试
   - 筛选出FAIL和ERROR状态的测试
   - 表格形式展示

5. **printSlowestTests()** - 打印最慢的测试
   - 使用lambda表达式排序
   - 默认显示Top 5

6. **generateTextReport()** - 生成文本报告
   - 完整的文本格式报告
   - 包含时间戳和所有统计信息

7. **exportToCSV()** - 导出CSV数据
   - 标准CSV格式
   - 便于Excel或其他工具处理

## 技术要点

### C++11特性使用

- **正则表达式** - `<regex>` 库进行模式匹配
- **Lambda表达式** - 用于自定义排序
- **auto关键字** - 简化迭代器声明
- **范围for循环** - 遍历容器

### STL容器

- **vector** - 存储测试结果
- **map** - 统计状态计数
- **string** - 字符串处理

### 文件I/O

- **ifstream** - 读取日志文件
- **ofstream** - 写入报告和CSV

### 格式化输出

- **iomanip** - setw、setprecision、fixed等
- **string** - 字符串重复生成分隔线

## 使用场景

1. **自动化测试后的结果分析** - 快速了解测试执行情况
2. **持续集成(CI)流程** - 集成到CI/CD管道中
3. **测试报告归档** - 生成可保存的文本报告
4. **性能优化** - 识别慢速测试用例
5. **问题追踪** - 快速定位失败的测试

## 项目亮点

1. **多格式支持** - 自动识别三种常见测试日志格式
2. **纯C++实现** - 不依赖第三方库，仅使用STL
3. **命令行友好** - 简单的参数设计，易于集成
4. **代码简洁** - 约350行代码实现完整功能
5. **性能优秀** - C++实现，处理大文件速度快
6. **可扩展** - 易于添加新的日志格式或统计维度

## 扩展建议

- 添加更多日志格式支持
- 支持JSON格式输出
- 添加图表生成功能（需要第三方库）
- 支持实时日志监控
- 添加配置文件支持

## 作者

张君浪

## 许可

MIT License
