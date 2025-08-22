import re

# 你的数组文本（省略部分内容，实际使用完整文本即可）
text = """
uint8_t _back_RGB565A8_50x42_map[] = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x7f, 0x05, 0xbb, 0x1c, 0xdd, 0x1c, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
"""

# 定义正则表达式模式
pattern = r'_map\[\]\s*=\s*\{\s*(0x[0-9A-Fa-f]{2},\s*)*0x[0-9A-Fa-f]{2}?\s*\};'

# 使用 re.DOTALL 支持多行匹配（空白字符包括换行）
match = re.search(pattern, text, re.DOTALL)

if match:
    print("匹配成功！")
    print("完整匹配内容：\n", match.group(0))  # 输出整个数组定义

    # 提取所有十六进制元素（可选）
    values = re.findall(r'0x[0-9A-Fa-f]{2}', match.group(0))
    print("\n提取的元素列表：")
    print(values[:10])  # 打印前10个元素（避免过长）
else:
    print("未匹配到数组")