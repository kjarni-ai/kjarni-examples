using Kjarni;

var audio = args.Length > 0 ? args[0] : "asr_en.wav";
var model = args.Length > 1 ? args[1] : "whisper-small";

// Downloads the model on first use, then runs offline.
using var transcriber = new Transcriber(model, quiet: true);
var result = transcriber.TranscribeFile(audio);

Console.WriteLine($"{model}, language {result.Language}, {result.DurationSecs:F1} s of audio");
foreach (var seg in result.Segments)
    Console.WriteLine($"[{seg.Start,6:F2} -> {seg.End,6:F2}] {seg.Text.Trim()}");

var srt = Path.ChangeExtension(audio, ".srt");
File.WriteAllText(srt, result.ToSrt());
Console.WriteLine($"subtitles written to {srt}");
