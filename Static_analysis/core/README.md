# 迭代式伪代码危险函数识别系统 v2.2

基于分层架构重构的迭代式伪代码危险函数识别系统，保持原有功能不变。

## 项目结构

```
refactored_project/
├── __init__.py              # 项目说明
├── main.py                   # 主程序入口
├── requirements.txt          # 依赖包列表
├── README.md                 # 项目文档
│
├── models/                   # 数据模型层
│   ├── __init__.py
│   ├── enums.py             # 枚举类型定义
│   └── data_models.py       # 数据类定义
│
├── context_builder/          # 上下文构建器层
│   ├── __init__.py
│   └── dynamic_context_builder.py
│
├── guided_questions/        # 引导问题层
│   ├── __init__.py
│   └── guided_question_analyzer.py
│
├── analyzer/                 # 分析器层
│   ├── __init__.py
│   └── iterative_pseudo_analyzer.py
│
└── report_generator/        # 报告生成器层
    ├── __init__.py
    └── analysis_report_generator.py
```

## 功能特性

- **分层架构**: 采用清晰的分层设计，提高代码可维护性
- **功能保持**: 完全保持原analyze_3.py的所有功能
- **模块化**: 各层职责明确，便于扩展和测试
- **类型安全**: 使用数据类和枚举确保类型安全

## 使用方法

### 命令行使用

```bash
cd refactored_project
python main.py --pseudo-dir ./pseudo --filename main.c --functions strcpy
```

### 参数说明

- `--pseudo-dir`: 伪代码/源代码目录
- `--filename`: 目标文件名
- `--functions`: 危险函数列表（可多个）
- `--target-line`: 目标行号（可选）
- `--context-csv`: context.csv路径（可选）
- `--db-path`: SQLite数据库路径（可选）
- `--output`: 输出JSON文件路径（可选）
- `--model`: LLM模型（默认：deepseek-ai/DeepSeek-R1-Distill-Qwen-32B）
- `--max-iterations`: 最大迭代次数（默认：5）

### 示例

```bash
# 基本用法
python main.py --pseudo-dir ./pseudo --filename main.c --functions strcpy memcpy

# 指定行号
python main.py --pseudo-dir ./pseudo --filename explore@0x401208.c --functions read --target-line 15

# 保存结果
python main.py --pseudo-dir ./pseudo --filename main.c --functions strcpy --output result.json
```

## 依赖安装

```bash
pip install -r requirements.txt
```

## 各层说明

### 1. 数据模型层 (models)
- **enums.py**: 定义判定结果和上下文请求类型的枚举
- **data_models.py**: 定义函数上下文、分析上下文和结果的数据类

### 2. 上下文构建器层 (context_builder)
- **dynamic_context_builder.py**: 动态构建函数调用上下文

### 3. 引导问题层 (guided_questions)
- **guided_question_analyzer.py**: 定义引导问题和构建审计提示词

### 4. 分析器层 (analyzer)
- **iterative_pseudo_analyzer.py**: 迭代式分析主逻辑

### 5. 报告生成器层 (report_generator)
- **analysis_report_generator.py**: 生成和保存分析报告

## 版本信息

- **版本**: v2.2
- **重构日期**: 2024年
- **作者**: 重构自analyze_3.py

## 注意事项

1. 确保已配置正确的环境变量（如LLM API密钥）
2. 伪代码目录结构应与原系统保持一致
3. 如需使用SQLite功能，请确保数据库文件存在且结构正确