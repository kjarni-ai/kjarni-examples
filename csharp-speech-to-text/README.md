# Speech to text in C# with Whisper, offline

Transcribe a recording and write subtitles from a .NET console app. Whisper runs inside
your process from the `Kjarni` NuGet package: no Python, no ffmpeg, no cloud API.

```bash
cd csharp-speech-to-text
curl -LO https://qianwen-res.oss-cn-beijing.aliyuncs.com/Qwen3-ASR-Repo/asr_en.wav
dotnet run
```

```
whisper-small, language en, 15.1 s of audio
[  0.00 ->   6.48] Oh yeah, yeah, he wasn't even that big when I started listening to him.
[  6.48 ->  13.60] But his solo music didn't do overly well, but he did very well when he started writing
[ 13.60 ->  14.60] for other people.
subtitles written to asr_en.srt
```

`dotnet run -- meeting.m4a` transcribes your own file, and
`dotnet run -- interview.mp3 whisper-large-v3` picks another model. WAV, MP3, FLAC,
Ogg Vorbis, M4A, MP4 and AAC are read directly. The transcript is the same as the Python
example's, word for word: both call the same native library.

`new Transcriber(model, language: "de")` fixes the language, `translate: true` writes
English, and `device: "gpu"` runs on any GPU. `transcriber.Live(rate)` transcribes a
microphone as you speak, with the `kyutai-stt-1b-en-fr` model.

**Model:** [whisper-small](https://huggingface.co/openai/whisper-small)

**Write-up:** [Speech to Text in C#](https://kjarni.ai/blog/speech-to-text-csharp/)

Requires the [.NET 8 SDK](https://dotnet.microsoft.com/download).
