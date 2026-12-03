import sys
from pathlib import Path

from kjarni import Transcriber

audio = sys.argv[1] if len(sys.argv) > 1 else "asr_en.wav"
model = sys.argv[2] if len(sys.argv) > 2 else "whisper-small"

transcriber = Transcriber(model, quiet=True)
result = transcriber.transcribe_file(audio)

print(f"{model}, language {result.language}, {result.duration_secs:.1f} s of audio")
for seg in result.segments:
    print(f"[{seg.start:6.2f} -> {seg.end:6.2f}] {seg.text.strip()}")

srt = Path(audio).with_suffix(".srt")
srt.write_text(result.to_srt(), encoding="utf-8")
print(f"subtitles written to {srt}")
