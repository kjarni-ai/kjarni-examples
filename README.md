# Kjarni examples

Runnable examples for [Kjarni](https://github.com/kjarni-ai/kjarni), a native engine
that runs transformer models inside your own process: embeddings, search, classification,
image search, speech to text, text to speech and local LLM chat, from C#, C++, Python,
Go, Rust and the browser. Everything
runs on your machine and works offline once a model has downloaded.

| Example | What it does | Language |
|---|---|---|
| [python-semantic-search](python-semantic-search/) | Match text by meaning, no PyTorch | Python |
| [python-image-search](python-image-search/) | Search a photo folder by description with CLIP | Python |
| [python-speech-to-text](python-speech-to-text/) | Transcribe a recording and write subtitles with Whisper | Python |
| [python-live-transcription](python-live-transcription/) | Live speech to text from the microphone with Kyutai STT | Python |
| [python-local-llm](python-local-llm/) | Chat with Qwen 2.5 in-process, no Ollama, no API key | Python |
| [python-document-qa](python-document-qa/) | Ask questions about a folder of documents (RAG), offline | Python |
| [openai-compatible-server](openai-compatible-server/) | The OpenAI client against local models: chat, embeddings, speech | CLI + Python |
| [semantic-search-csharp](semantic-search-csharp/) | Match text by meaning with sentence embeddings | C# |
| [image-search-csharp](image-search-csharp/) | Search a photo folder by description with CLIP | C# |
| [local-llm-csharp](local-llm-csharp/) | Chat with Llama 3.2 in-process, no Ollama, no API key | C# |
| [sentiment-analysis-csharp](sentiment-analysis-csharp/) | Sentiment and emotion with transformer models | C# |
| [csharp-speech-to-text](csharp-speech-to-text/) | Transcribe a recording and write subtitles with Whisper | C# |
| [cpp-semantic-search](cpp-semantic-search/) | Semantic search without libtorch or ONNX Runtime | C++ |
| [qt-local-llm-chat](qt-local-llm-chat/) | An offline LLM chat app in Qt 6 / QML | C++ / Qt |
| [qt-record-transcribe](qt-record-transcribe/) | Record audio in Qt 6 and transcribe it offline, or live | C++ / Qt |
| [go-semantic-search](go-semantic-search/) | Match text by meaning, no cgo | Go |
| [rust-semantic-search](rust-semantic-search/) | Match text by meaning | Rust |
| [rust-text-to-speech](rust-text-to-speech/) | Speak English text with Kokoro, no Python or espeak | Rust |
| [browser-semantic-search](browser-semantic-search/) | Match text by meaning in a web page, via WebAssembly | JavaScript |
| [cli-semantic-search](cli-semantic-search/) | Match text by meaning from a shell script | CLI |

Each folder has a README with the commands to run it and the output it prints. The
semantic search examples use the same five sentences and the same model, so their scores
can be compared: every native binding prints identical numbers. Models download on first
use and are cached.

Every example except the Qt apps and the browser page is built and run in CI against the
published packages; the live transcription example runs there on a file, with `--file`,
and the text to speech example against Kjarni's main branch until Kokoro is released.

## Links

- [kjarni.ai](https://kjarni.ai): install, [documentation](https://kjarni.ai/docs/) and the
  [list of supported models](https://kjarni.ai/docs/models/)
- [The Kjarni blog](https://kjarni.ai/blog/): each example walked through in detail, such as
  [speech to text in Python](https://kjarni.ai/blog/speech-to-text-python/),
  [Kyutai live transcription](https://kjarni.ai/blog/kyutai-stt-without-pytorch/),
  [semantic search in Python](https://kjarni.ai/blog/semanticsearchpython/),
  [RAG in C#](https://kjarni.ai/blog/ragincsharp/) and
  [a local MCP server for your files](https://kjarni.ai/blog/local-mcp-server-search-files/)
- [Models on Hugging Face](https://huggingface.co/kjarni-ai): model cards with a usage
  example in every language
- [The Kjarni engine on GitHub](https://github.com/kjarni-ai/kjarni)

MIT licensed.
