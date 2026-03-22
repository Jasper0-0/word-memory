# -*- coding: utf-8 -*-
import os
import sys
from openai import OpenAI

def get_ai_hint(word):
    client = OpenAI(
        api_key=os.environ.get("DASHSCOPE_API_KEY"),
        base_url="https://dashscope.aliyuncs.com/compatible-mode/v1"
    )
    
    response = client.chat.completions.create(
        model="qwen-turbo",
        messages=[
            {
                "role": "user",
                "content": f"帮我记住英语单词 '{word}'。请给我：\n1. 中文释义\n2. 一个生动的例句（中英双语）\n3. 一个有趣的谐音记忆法\n请控制在80字以内，格式简洁。"
            }
        ]
    )
    print(response.choices[0].message.content)

if __name__ == "__main__":
    if len(sys.argv) > 1:
        get_ai_hint(sys.argv[1])
    else:
        print("请提供单词参数")
