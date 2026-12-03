# Speech to text in Python without PyTorch

Transcribe a recording with Whisper and write subtitles, from `pip install kjarni` and
nothing else: no PyTorch, no `transformers`, no ffmpeg.

```bash
cd python-speech-to-text
pip install kjarni
curl -LO https://qianwen-res.oss-cn-beijing.aliyuncs.com/Qwen3-ASR-Repo/asr_en.wav
python transcribe.py
```

```
whisper-small, language en, 15.1 s of audio
[  0.00 ->   6.48] Oh yeah, yeah, he wasn't even that big when I started listening to him.
[  6.48 ->  13.60] But his solo music didn't do overly well, but he did very well when he started writing
[ 13.60 ->  14.60] for other people.
subtitles written to asr_en.srt
```

Pass your own file, and a model if you want another one:

```bash
python transcribe.py meeting.m4a
python transcribe.py interview.mp3 whisper-large-v3
python transcribe.py lecture.flac qwen3-asr-0.6b
```

WAV, MP3, FLAC, Ogg Vorbis, M4A, MP4 and AAC are read directly. The language is detected;
`Transcriber(model, language="de")` fixes it, and `translate=True` writes English from any
language Whisper knows. `device="gpu"` runs on any GPU through Vulkan, Metal or DirectX 12.
whisper-small is about 1.5 GB and downloads on first use.

**Model:** [whisper-small](https://huggingface.co/openai/whisper-small), or [Qwen3-ASR 0.6B for Kjarni](https://huggingface.co/kjarni-ai/Qwen3-ASR-0.6B) for 30 languages

**Write-up:** [Speech to Text in Python without PyTorch](https://kjarni.ai/blog/speech-to-text-python/).
For 30 languages detected for you, see [Qwen3-ASR in Python](https://kjarni.ai/blog/qwen3-asr-python-cpu/).
