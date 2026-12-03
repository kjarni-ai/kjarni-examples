# A local OpenAI-compatible API: chat, embeddings and speech to text

`kjarni serve` answers the OpenAI API on your own machine, so the official `openai`
client, and the tools built on it, work with local models by changing one URL. One
binary, no Python on the server, no GPU required.

Install the CLI and start the server:

```bash
curl -fsSL https://kjarni.ai/install.sh | sh
kjarni serve
```

On Windows, in PowerShell: `irm https://kjarni.ai/install.ps1 | iex`. Then, in another
terminal:

```bash
cd openai-compatible-server
pip install openai
curl -LO https://qianwen-res.oss-cn-beijing.aliyuncs.com/Qwen3-ASR-Repo/asr_en.wav
python client.py
```

```
chat: Reykjavik
stream: Waves crash on shore,
Ocean whispers secrets deep—
Salt air fills my lungs.
embeddings: 384 dimensions, cosine 0.5942
transcription: Oh yeah, yeah, he wasn't even that big when I started listening to him. But his solo music didn't do overly well, but he did very well when he started writing for other people.
```

Each model loads on its first request and downloads the first time it is used. The
`model` names are Kjarni's: `kjarni model list` shows them all. `kjarni serve --gpu`
runs them on any GPU; `--host 0.0.0.0 --api-key KEY` serves other machines.

Besides the OpenAI endpoints, the server does reranking, classification, named entities,
translation, summaries, and live speech to text over a WebSocket.

**Models:** [Qwen2.5 1.5B Instruct](https://huggingface.co/kjarni-ai/Qwen2.5-1.5B-Instruct), [all-MiniLM-L6-v2](https://huggingface.co/sentence-transformers/all-MiniLM-L6-v2) and [whisper-small](https://huggingface.co/openai/whisper-small); every model Kjarni runs is listed on [kjarni.ai/docs/models](https://kjarni.ai/docs/models/)

**Docs:** [The REST API](https://kjarni.ai/docs/server/), every endpoint with a request
and its response.
