import argparse

from kjarni import Transcriber

parser = argparse.ArgumentParser(description="Live speech to text with Kyutai STT")
parser.add_argument("--file", help="feed a recording through the live session instead of the microphone")
parser.add_argument("--gpu", action="store_true", help="run the model on the GPU")
args = parser.parse_args()

transcriber = Transcriber("kyutai-stt-1b-en-fr", device="gpu" if args.gpu else "cpu", quiet=True)


def show(words):
    for word in words:
        print(word.text, end=" ", flush=True)


if args.file:
    import soundfile as sf

    audio, rate = sf.read(args.file, dtype="float32", always_2d=True)
    step = rate // 10  # 0.1 s at a time, as a microphone would deliver it
    with transcriber.live(rate) as live:
        for i in range(0, len(audio), step):
            show(live.push(audio[i : i + step, 0]))
        show(live.finish())
else:
    import sounddevice as sd

    rate = int(sd.query_devices(kind="input")["default_samplerate"])
    with transcriber.live(rate) as live, sd.InputStream(samplerate=rate, channels=1, dtype="float32") as mic:
        print("Listening, Ctrl-C to stop", flush=True)
        try:
            while True:
                block, _ = mic.read(rate // 10)
                show(live.push(block[:, 0]))
        except KeyboardInterrupt:
            show(live.finish())
print()
