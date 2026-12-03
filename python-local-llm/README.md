# Local LLM chat in Python, without Ollama or an API key

Chat with Qwen 2.5 from a Python script. The model runs inside your process: no Ollama
daemon, no server, no API key, no PyTorch, and offline once it has downloaded.

```bash
cd python-local-llm
pip install kjarni
python chat.py
```

```
Chat with qwen2.5-1.5b-instruct. An empty line quits.

> What is the capital of Iceland?
The capital of Iceland is Reykjavík.

> And of Norway?
The capital of Norway is Oslo.
```

Replies stream token by token, and the conversation keeps its history, which is how it
knows what "And of Norway?" means. The first run downloads the model, about 3 GB. Name
another model to use it instead:

```bash
python chat.py qwen2.5-0.5b-instruct    # smaller and faster
python chat.py llama3.2-3b-instruct     # Meta's Llama 3.2, about 6 GB
```

`Chat(model, device="gpu")` runs on any GPU, and `quantized=True` loads 4-bit weights,
a fraction of the memory and several times faster on a CPU. `chat.send(text)` returns a
whole reply without keeping history.

**Model:** [Qwen2.5 1.5B Instruct for Kjarni](https://huggingface.co/kjarni-ai/Qwen2.5-1.5B-Instruct)

**More:** [Structured output from a local LLM with Pydantic](https://kjarni.ai/blog/structured-output-local-llm-pydantic/)
