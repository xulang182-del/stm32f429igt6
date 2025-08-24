import yaml
import os
from pathlib import Path
from img_convert.c_img_convert import process
os.chdir("./tool")

def process_files(config_path, file_dir=""):
    # 加载YAML配置
    with open(config_path, 'r') as f:
        config = yaml.safe_load(f)

    # 处理每条规则
    for rule in config['rules']:
        file_path = file_dir + rule['file']

        # 检查文件是否存在
        if not Path(file_path).exists():
            print(f"警告: 文件 {file_path} 不存在，跳过")
            continue

        # 读取文件内容
        with open(file_path, 'r') as f:
            content = f.read()

        # 应用所有插入操作
        updated = False
        new_content = content
        for insertion in rule.get('insertions', []):
            after_str = insertion['after']
            add_content = insertion['content']

            # 处理每行尾部的换行符
            if not after_str.endswith('\n'):
                after_str += '\n'

            if after_str in new_content:
                # 替换：在匹配字符串后插入内容
                new_content = new_content.replace(
                    after_str, after_str + add_content + '\n')
                updated = True
            else:
                print(f"警告: 在 {file_path} 中未找到字符串: {after_str!r}")

        # 如果有修改，保存文件
        if updated:
            # 创建备份
            # backup_path = file_path + '.bak'
            # if Path(backup_path).exists():
            #     Path(backup_path).unlink()
            # Path(file_path).rename(backup_path)

            # 写入新内容
            with open(file_path, 'w') as f:
                f.write(new_content)
            print(f"文件 {file_path} 已更新")
        else:
            print(f"文件 {file_path} 无变化")


if __name__ == "__main__":
    config_path = "replace_code.yaml"  # 指定YAML配置文件路径
    print(os.path.abspath("."))
    process_files(config_path, r"..\Gui\generated\\")
    os.chdir("..")
    process()
    print("处理完成!")
    
