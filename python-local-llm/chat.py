import sys

from kjarni import Chat

model = sys.argv[1] if len(sys.argv) > 1 else "qwen2.5-1.5b-instruct"

# Downloads the model on first use, then runs offline.
chat = Chat(model, system_prompt="You are a helpful assistant. Keep answers short.", quiet=True)
convo = chat.conversation()

print(f"Chat with {model}. An empty line quits.")
while True:
    try:
        line = input("\n> ")
    except EOFError:
        break
    if not line.strip():
        break
    convo.stream(line, lambda token: print(token, end="", flush=True))
    print()
