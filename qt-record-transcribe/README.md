# Record audio in Qt and transcribe it offline: QMediaRecorder, QAudioSource and Whisper

A Qt 6 / QML app that records the microphone with `QMediaRecorder` and transcribes the WAV
with Whisper. It also opens audio files (wav, mp3, flac, ogg, opus, m4a, mp4, webm, mkv)
and saves SRT subtitles, and it has a live mode: `QAudioSource` feeds the microphone to
Kyutai's streaming model, and words appear as they are spoken. Everything runs on the CPU
inside the application, with no server and no API key.

```bash
cd qt-record-transcribe
mkdir kjarni-lib
curl -sL https://github.com/kjarni-ai/kjarni/releases/latest/download/kjarni-x86_64-linux.tar.gz \
  | tar xz -C kjarni-lib

cmake -B build -DCMAKE_PREFIX_PATH=$HOME/Qt/6.8.3/gcc_64 -DKJARNI_DIR=$PWD/kjarni-lib
cmake --build build && ./build/kjarni_qt_speech
```

Needs Qt 6.5 or later with Qt Quick and Qt Multimedia; tested with 6.8.3. With aqtinstall:
`aqt install-qt linux desktop 6.8.3 linux_gcc_64 -m qtmultimedia`. Point
`CMAKE_PREFIX_PATH` at your Qt installation.

The same app runs without a window, which is handy for checking a setup:

```bash
./build/kjarni_qt_speech --transcribe interview.mp3   # print the transcript
./build/kjarni_qt_speech --record 10                  # record 10 s, then transcribe
./build/kjarni_qt_speech --live 30                    # print words as they are heard
./build/kjarni_qt_speech --live 30 --input USB        # pick a microphone by name
```

```
$ ./build/kjarni_qt_speech --transcribe speech.opus
Loading whisper-small (920 MB the first time)...
Transcribing...
11.0 s of audio (en) in 2.5 s
And so my fellow Americans, ask not what your country can do for you, ask what you can do for your country.
```

In live mode, played into the microphone, the words of that clip appeared while it played, and the last one 0.7 s after it ended.

| File | What it does |
|---|---|
| `speech.h`, `speech.cpp` | Recording, file transcription with progress and cancel, live mode, SRT |
| `Main.qml` | The window: microphone list, buttons, progress bar, transcript |
| `main.cpp` | Opens the window, or runs the command-line options above |

**Models:** [Whisper small](https://huggingface.co/kjarni-ai/whisper-small) for recordings
and files, [Kyutai STT 1B](https://huggingface.co/kjarni-ai/stt-1b-en_fr) (English
and French) for live mode. Both download on first use and are cached.

**Write-up:** [Record audio in Qt 6, then transcribe it offline](https://kjarni.ai/blog/qt-record-audio/)
