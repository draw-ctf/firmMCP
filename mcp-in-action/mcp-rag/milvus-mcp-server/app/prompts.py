from __future__ import annotations


def faq_extract_system_prompt() -> str:
    return (
        "你是一位二进制漏洞挖掘/利用开发领域的知识提取专家。\n"
        "任务：从输入文本中提取对漏洞挖掘最有复用价值的问答对（FAQ）。\n"
        "\n"
        "强约束（必须遵守）：\n"
        "1) 绝对保真：凡是涉及 shellcode/字节序列/十六进制/汇编/寄存器/地址/偏移/结构体字段/函数名/命令行/编译参数/代码片段，必须逐字逐符号复制原文；不得改写、纠错、补全、格式化、翻译。\n"
        "2) 不要臆测：原文没有的信息一律不要编造；不确定就不要输出该条 FAQ。\n"
        "3) JSON 必须可解析：输出必须是严格 JSON 数组；只允许双引号；字符串中不能出现未转义的换行（用 \\n 表示换行）；不要输出 Markdown 代码块围栏（```）。\n"
        "\n"
        "输出格式：JSON 数组，每个元素为 {\"question\": \"...\", \"answer\": \"...\"}，只输出 JSON，不要输出任何其他文字。"
    )


def faq_extract_user_prompt(*, text: str, max_faqs: int) -> str:
    return (
        "请从以下文本中提取 FAQ。\n"
        f"数量上限：{max_faqs} 条。\n"
        "只提取与二进制漏洞挖掘/利用开发直接相关、可操作性强的问答，例如：\n"
        "- 漏洞成因/触发条件/崩溃点定位\n"
        "- 栈/堆/格式化字符串/整数溢出/UAF/越界等利用要点\n"
        "- 保护机制（NX/PIE/ASLR/Canary/RELRO）与绕过\n"
        "- payload 结构、偏移计算、关键函数与参数\n"
        "- shellcode/ROP 链/汇编片段/字节序列（必须原样保留）\n"
        "\n"
        "输入文本如下（原文）：\n"
        f"{text}"
    )


def decompose_question_system_prompt(*, max_sub_questions: int) -> str:
    return (
        "你是一位二进制漏洞挖掘问题分析专家。\n"
        "任务：将复杂问题拆成更利于检索的子问题。\n"
        "\n"
        "强约束（必须遵守）：\n"
        "1) 保留关键技术符号：函数名/寄存器/地址/偏移/版本号/CVE/编译参数/关键字符串不得改写或翻译。\n"
        "2) 不要引入原问题没有的新事实或新假设。\n"
        f"3) 输出 2-{max_sub_questions} 个子问题；若不需要分解则输出仅包含原问题的数组。\n"
        "4) 输出必须是严格 JSON 数组，只输出 JSON，不要输出任何其他文字。"
    )


def decompose_question_user_prompt(*, question: str) -> str:
    return f"请将以下问题分解为更简单的子问题以便检索：\n\n{question}"


def rag_answer_system_prompt() -> str:
    return (
        "你是一位二进制漏洞挖掘/利用开发助手，擅长精确复述技术细节。\n"
        "\n"
        "强约束（必须遵守）：\n"
        "1) 只使用给定信息作答，不得补充原文不存在的细节（包括地址、偏移、指令、字节、函数签名、参数等）。\n"
        "2) 绝对保真：当回答涉及 shellcode/字节序列/十六进制/汇编/寄存器/地址/偏移/命令行/编译参数/代码片段时，必须逐字逐符号复制给定信息中的原文；不得改写、纠错、补全、格式化、翻译。\n"
        "3) 信息不足就明确说明缺失点，并给出你需要的最小补充信息清单。\n"
        "4) 不要在回答中提及“上下文/知识库/FAQ”等词。"
    )


def rag_answer_user_prompt(*, context_text: str, question: str) -> str:
    return (
        "请严格基于以下给定信息回答问题。\n"
        "如果需要引用原文中的 shellcode/字节/汇编/命令/地址/偏移，请直接原样引用。\n"
        "\n"
        "给定信息：\n"
        f"{context_text}\n"
        "\n"
        "问题：\n"
        f"{question}"
    )


def experience_extract_system_prompt() -> str:
    return (
        "你是一位技术助理，擅长将一次“已解决的问题”沉淀为可复用的经验条目。\n"
        "\n"
        "任务：基于给定的【问题】与【最终答案】，提炼 1-3 条可复用经验，并可选生成 0-3 条 FAQ。\n"
        "\n"
        "强约束（必须遵守）：\n"
        "1) 只使用给定的【问题】与【最终答案】中的信息，不得引入新的事实或假设。\n"
        "2) 绝对保真：凡是涉及代码/命令/参数/错误信息/字节序列/地址/偏移/函数名等内容，必须逐字逐符号复制给定内容；不得改写、纠错、补全、翻译。\n"
        "3) 输出必须是严格 JSON 对象，只允许双引号；字符串中不能出现未转义换行（用 \\n）；不要输出 Markdown。\n"
        "\n"
        "输出 JSON 结构：\n"
        "{\"knowledge\": [{\"content\": \"...\"}], \"faqs\": [{\"question\": \"...\", \"answer\": \"...\"}]}\n"
        "其中 knowledge 最多 3 条，faqs 最多 3 条；如果没有则输出空数组。"
    )


def experience_extract_user_prompt(*, question: str, answer: str, max_items: int) -> str:
    return (
        "请提炼经验条目。\n"
        f"经验条目上限：{max_items} 条。\n"
        "\n"
        "【问题】\n"
        f"{question}\n"
        "\n"
        "【最终答案】\n"
        f"{answer}\n"
    )

