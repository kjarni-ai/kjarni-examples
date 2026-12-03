# Live speech to text from the microphone in Python

Words appear about half a second after they are said, with Kyutai's streaming
`stt-1b-en_fr` model running locally. English and French, heard without being told which.
No PyTorch, no CUDA, no cloud API.

```bash
cd python-live-transcription
pip install kjarni sounddevice numpy soundfile
python live.py --gpu
```

```
Listening, Ctrl-C to stop
In the heart of an ancient forest where the trees whispered secrets of the past, there lived a peculiar rabbit named Luna. [...]
```

On Linux, `sounddevice` needs PortAudio: `sudo apt install libportaudio2` on Debian or
Ubuntu. `--gpu` uses any GPU through Vulkan, Metal or DirectX 12. Live input has to keep
up with the speaker, and from Python a CPU may only just manage, so use a GPU when you have
one. The model is 2.4 GB and downloads on first use.

No microphone? `--file` feeds a recording through the same live session, a tenth of a
second at a time, the way a microphone would:

```bash
curl -LO https://raw.githubusercontent.com/kyutai-labs/delayed-streams-modeling/main/audio/bria.mp3
python live.py --file bria.mp3
```

The heart of it is three calls: `transcriber.live(rate)` starts a session at your
microphone's sample rate, `push(samples)` returns the words those samples finish, each
with `.text` and `.start` in seconds, and `finish()` returns the last ones.

The command line does the same with no Python at all: `kjarni listen`.

**Model:** [Kyutai STT 1B (English and French) for Kjarni](https://huggingface.co/kjarni-ai/stt-1b-en_fr)

**Write-up:** [Kyutai Speech to Text without PyTorch or CUDA](https://kjarni.ai/blog/kyutai-stt-without-pytorch/)
