use anyhow::Result;
use kjarni_models::models::kokoro::{KokoroModel, Noise};
use kjarni_models::tts::g2p::{byt5::Byt5Fallback, lexicon_file, EnglishG2p};
use kjarni_transformers::models::registry::{get_default_cache_dir, ModelType};

const TEXT: &str = "Kjarni runs transformer models on your own machine. \
                    This voice was made by Kokoro, with no Python and no network after the first download.";

#[tokio::main]
async fn main() -> Result<()> {
    let mut args: Vec<String> = std::env::args().skip(1).collect();
    let voice_name = match args.iter().position(|a| a == "--voice") {
        Some(i) if i + 1 < args.len() => {
            let v = args.remove(i + 1);
            args.remove(i);
            v
        }
        _ => "af_heart".to_string(),
    };
    let text = if args.is_empty() { TEXT.to_string() } else { args.join(" ") };
    // Kokoro's American voices start with "a", its British ones with "b".
    let british = voice_name.starts_with('b');

    let model = KokoroModel::from_registry(ModelType::Kokoro82M, None, false).await?;
    let lexicon = lexicon_file(&ModelType::Kokoro82M.cache_dir(&get_default_cache_dir()))?;
    // Words misaki's dictionaries lack, names mostly, go to byt5-g2p.
    let fallback = Byt5Fallback::from_registry(british, None).await?;
    let g2p = EnglishG2p::from_file(&lexicon, british, Some(Box::new(fallback)))?;
    let voice = model.voice(&voice_name)?;

    // Kokoro reads up to 510 phonemes at once, so it speaks a sentence at a time.
    let start = std::time::Instant::now();
    let mut audio = Vec::new();
    for sentence in text.split_inclusive(['.', '!', '?']).map(str::trim).filter(|s| !s.is_empty()) {
        let phonemes = g2p.phonemize(sentence)?;
        println!("{phonemes}");
        let speech = model.synthesize(&phonemes, &voice, 1.0, Noise::default())?;
        audio.extend(speech.audio);
    }
    let seconds = audio.len() as f64 / model.sample_rate() as f64;
    println!(
        "{voice_name}: {seconds:.1} s of speech in {:.1} s, written to speech.wav",
        start.elapsed().as_secs_f64()
    );

    let spec = hound::WavSpec {
        channels: 1,
        sample_rate: model.sample_rate(),
        bits_per_sample: 16,
        sample_format: hound::SampleFormat::Int,
    };
    let mut wav = hound::WavWriter::create("speech.wav", spec)?;
    for s in audio {
        wav.write_sample((s.clamp(-1.0, 1.0) * 32767.0) as i16)?;
    }
    wav.finalize()?;
    Ok(())
}
