# Text to speech in Rust

Speak English text with Kokoro-82M and write a WAV file, in Rust: no Python, no PyTorch,
no espeak-ng, no ONNX Runtime.

```bash
cd rust-text-to-speech
cargo run --release
cargo run --release -- --voice bm_george "Good evening. The train to Edinburgh leaves from platform 4 at 6:45."
```

```
kjˈɑɹnɪ ɹˈʌnz tɹænsfˈɔɹməɹ mˈɑdᵊlz ˌɔn jʊɹ ˈOn məʃˈin.
ðˌɪs vˈYs wʌz mˌAd bI kˈɑkəɹO, wɪð nˈO pˈIθˌɑn ænd nˈO nˈɛtwˌɜɹk ˈæftəɹ ðə fˈɜɹst dˈWnlˌOd.
af_heart: 9.2 s of speech in 3.1 s, written to speech.wav
```

The text becomes the phonemes Kokoro was trained on, misaki's, through its English
dictionaries; numbers, prices, times and dates are read out, and a word the dictionaries
lack, such as "Kjarni", goes to byt5-g2p. Each line above is a sentence's phonemes; Kokoro
then speaks them at 24 kHz in the voice you pick. Voices starting with `a` are American
and `b` British: `af_heart` (the default), `af_bella`, `am_michael`, `bf_emma`,
`bm_george` and more, listed in [VOICES.md](https://huggingface.co/kjarni-ai/Kokoro-82M/blob/main/VOICES.md).

Kokoro (`kokoro-82m`, 355 MB) and byt5-g2p (1.2 GB) download on first use. The first
build compiles the engine and takes a few minutes. Kokoro runs on the CPU: on an Intel
Core i7-13700 it speaks the 9 seconds above in about 3.

Kokoro is in Kjarni's main branch and not yet in a release, so `Cargo.toml` takes the
crates from GitHub. The command line, Python, C#, C++ and Go come with
[kjarni-ai/kjarni#397](https://github.com/kjarni-ai/kjarni/issues/397).

**Model:** [Kokoro-82M for Kjarni](https://huggingface.co/kjarni-ai/Kokoro-82M)
