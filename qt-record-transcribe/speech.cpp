#include "speech.h"

#include <kjarni.hpp>

#include <QAudioDevice>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QMediaDevices>
#include <QMediaFormat>
#include <QStandardPaths>
#include <QtConcurrent>

namespace {

QAudioDevice inputAt(int index) {
    const auto all = QMediaDevices::audioInputs();
    return index >= 0 && index < all.size() ? all[index] : QMediaDevices::defaultAudioInput();
}

QString describe(const kjarni::Error& e) { return QString::fromStdString(e.message()); }

}  // namespace

Speech::Speech(QObject* parent) : QObject(parent) {
    refreshInputs();
    connect(new QMediaDevices(this), &QMediaDevices::audioInputsChanged, this, &Speech::refreshInputs);

    m_session.setAudioInput(&m_audioInput);
    m_session.setRecorder(&m_recorder);
    connect(&m_recorder, &QMediaRecorder::recorderStateChanged, this, [this](auto state) {
        emit stateChanged();
        if (state == QMediaRecorder::StoppedState && !m_recorder.actualLocation().isEmpty()) {
            transcribeFile(m_recorder.actualLocation());
        }
    });
    connect(&m_recorder, &QMediaRecorder::durationChanged, this, [this](qint64 ms) {
        setStatus(QString("Recording %1 s").arg(ms / 1000));
    });
    connect(&m_recorder, &QMediaRecorder::errorOccurred, this,
            [this](auto, const QString& message) { setStatus("Recording failed: " + message); });
}

Speech::~Speech() {
    stopLive();
    m_cancel.request_stop();
    m_work.waitForFinished();
}

void Speech::refreshInputs() {
    const auto all = QMediaDevices::audioInputs();
    const auto fallback = QMediaDevices::defaultAudioInput();
    m_inputNames.clear();
    m_inputIndex = 0;
    for (int i = 0; i < all.size(); ++i) {
        m_inputNames << all[i].description();
        if (all[i].id() == fallback.id()) m_inputIndex = i;
    }
    emit inputsChanged();
}

void Speech::setInputIndex(int index) {
    if (index == m_inputIndex) return;
    m_inputIndex = index;
    emit inputsChanged();
}

bool Speech::selectInput(const QString& part) {
    for (int i = 0; i < m_inputNames.size(); ++i) {
        if (m_inputNames[i].contains(part, Qt::CaseInsensitive)) {
            setInputIndex(i);
            return true;
        }
    }
    return false;
}

void Speech::setStatus(const QString& status) {
    m_status = status;
    emit stateChanged();
}

void Speech::setBusy(bool busy) {
    m_busy = busy;
    emit stateChanged();
}

// ---- Recording a file with QMediaRecorder ---------------------------------

void Speech::startRecording() {
    if (m_busy || live() || recording()) return;
    m_audioInput.setDevice(inputAt(m_inputIndex));

    // WAV where the platform can write it; Kjarni reads AAC (.m4a) just as well.
    QMediaFormat format(QMediaFormat::Wave);
    format.setAudioCodec(QMediaFormat::AudioCodec::Wave);
    QString extension = "wav";
    if (!format.isSupported(QMediaFormat::Encode)) {
        format = QMediaFormat(QMediaFormat::Mpeg4Audio);
        format.setAudioCodec(QMediaFormat::AudioCodec::AAC);
        extension = "m4a";
    }
    m_recorder.setMediaFormat(format);
    m_recorder.setQuality(QMediaRecorder::HighQuality);

    const QString dir = QStandardPaths::writableLocation(QStandardPaths::MusicLocation);
    QDir().mkpath(dir);
    const QString name = QDateTime::currentDateTime().toString("'recording-'yyyyMMdd-HHmmss.") + extension;
    m_recorder.setOutputLocation(QUrl::fromLocalFile(QDir(dir).filePath(name)));
    m_recorder.record();
}

void Speech::stopRecording() { m_recorder.stop(); }

// ---- Transcribing a file with Whisper -------------------------------------

void Speech::transcribeFile(const QUrl& file) {
    if (m_busy) return;
    const std::string path = (file.isLocalFile() ? file.toLocalFile() : file.toString()).toStdString();
    setBusy(true);
    m_progress = 0;
    emit progressChanged();
    m_cancel = std::stop_source{};

    m_work = QtConcurrent::run([this, path, stop = m_cancel.get_token()] {
        auto post = [this](auto f) { QMetaObject::invokeMethod(this, f, Qt::QueuedConnection); };

        if (!m_whisper) {
            post([this] { setStatus("Loading whisper-small (920 MB the first time)..."); });
            kjarni::TranscriberOptions options;
            options.model = "whisper-small";
            auto loaded = kjarni::Transcriber::create(options);
            if (!loaded) {
                post([this, e = describe(loaded.error())] {
                    setStatus("Could not load Whisper: " + e);
                    setBusy(false);
                    emit transcribed(false);
                });
                return;
            }
            m_whisper = std::make_shared<kjarni::Transcriber>(std::move(*loaded));
        }

        post([this] { setStatus("Transcribing..."); });
        QElapsedTimer timer;
        timer.start();
        auto result = m_whisper->transcribe_file(
            path,
            [this](const kjarni::TranscriptionProgress& p) {
                if (p.stage != KJARNI_TRANSCRIPTION_STAGE_DECODING || p.total == 0) return;
                const double done = double(p.current) / double(p.total);
                QMetaObject::invokeMethod(this, [this, done] {
                    m_progress = done;
                    emit progressChanged();
                }, Qt::QueuedConnection);
            },
            stop);
        const double seconds = timer.elapsed() / 1000.0;

        if (!result) {
            const bool cancelled = result.error().code() == KJARNI_ERROR_CODE_CANCELLED;
            post([this, cancelled, e = describe(result.error())] {
                setStatus(cancelled ? "Cancelled" : "Transcription failed: " + e);
                setBusy(false);
                emit transcribed(false);
            });
            return;
        }
        auto srt = kjarni::to_srt(result->segments);
        post([this, text = QString::fromStdString(result->text).trimmed(),
              srt = QString::fromStdString(srt.value_or("")), language = QString::fromStdString(result->language),
              audio = result->duration_secs, seconds] {
            m_transcript = text;
            m_srt = srt;
            m_progress = 1;
            emit transcriptChanged();
            emit progressChanged();
            setStatus(QString("%1 s of audio (%2) in %3 s").arg(audio, 0, 'f', 1).arg(language).arg(seconds, 0, 'f', 1));
            setBusy(false);
            emit transcribed(true);
        });
    });
}

void Speech::cancel() { m_cancel.request_stop(); }

bool Speech::saveSubtitles(const QUrl& file) const {
    QFile out(file.isLocalFile() ? file.toLocalFile() : file.toString());
    if (m_srt.isEmpty() || !out.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
    return out.write(m_srt.toUtf8()) == m_srt.toUtf8().size();
}

// ---- Live transcription with Kyutai ----------------------------------------

void Speech::startLive() {
    if (m_busy || live() || recording()) return;
    const QAudioDevice device = inputAt(m_inputIndex);

    // Mono float at the device's own rate; Kjarni resamples. Other formats are
    // converted in onAudio.
    QAudioFormat format = device.preferredFormat();
    format.setChannelCount(1);
    format.setSampleFormat(QAudioFormat::Float);
    if (!device.isFormatSupported(format)) format = device.preferredFormat();
    m_liveFormat = format;

    {
        std::lock_guard lock(m_mutex);
        m_chunks.clear();
    }
    m_transcript.clear();
    emit transcriptChanged();

    m_liveSource = std::make_unique<QAudioSource>(device, format);
    m_liveSource->setBufferSize(format.bytesForDuration(200'000));
    m_liveDevice = m_liveSource->start();
    connect(m_liveDevice, &QIODevice::readyRead, this, &Speech::onAudio);
    m_liveThread = std::jthread([this](std::stop_token stop) { liveLoop(stop); });
    emit stateChanged();
}

void Speech::stopLive() {
    if (!m_liveSource) return;
    m_liveSource->stop();
    m_liveSource.reset();
    m_liveDevice = nullptr;
    m_liveThread.request_stop();
    m_ready.notify_all();
    m_liveThread = {};  // joins: the last words arrive before this returns
    emit stateChanged();
}

void Speech::onAudio() {
    if (!m_liveDevice) return;
    const QByteArray bytes = m_liveDevice->readAll();
    const int frameBytes = m_liveFormat.bytesPerFrame();
    const int channels = m_liveFormat.channelCount();
    const int frames = frameBytes > 0 ? int(bytes.size() / frameBytes) : 0;
    if (frames == 0) return;

    // Mix down to mono floats in -1..1, whatever the device delivered.
    std::vector<float> mono(frames);
    const char* data = bytes.constData();
    const int sampleBytes = m_liveFormat.bytesPerSample();
    for (int i = 0; i < frames; ++i) {
        float sum = 0;
        for (int c = 0; c < channels; ++c) {
            sum += m_liveFormat.normalizedSampleValue(data + i * frameBytes + c * sampleBytes);
        }
        mono[i] = sum / channels;
    }
    {
        std::lock_guard lock(m_mutex);
        m_chunks.push_back(std::move(mono));
    }
    m_ready.notify_one();
}

void Speech::liveLoop(std::stop_token stop) {
    auto post = [this](auto f) { QMetaObject::invokeMethod(this, f, Qt::QueuedConnection); };
    auto show = [this, post](const std::vector<kjarni::LiveWord>& words) {
        QString text;
        for (const auto& w : words) {
            const QString word = QString::fromStdString(w.text);
            if (!word.isEmpty() && !word.front().isSpace() && !word.front().isPunct()) text += ' ';
            text += word;
        }
        if (text.isEmpty()) return;
        post([this, text] {
            const bool first = m_transcript.isEmpty();
            m_transcript = (m_transcript + text).trimmed();
            emit transcriptChanged();
            emit heard(first ? text.trimmed() : text);
        });
    };

    if (!m_kyutai) {
        post([this] { setStatus("Loading the live model (Kyutai, 2.4 GB the first time)..."); });
        kjarni::TranscriberOptions options;
        options.model = "kyutai-stt-1b-en-fr";
        auto loaded = kjarni::Transcriber::create(options);
        if (!loaded) {
            post([this, e = describe(loaded.error())] { setStatus("Could not load Kyutai: " + e); });
            return;
        }
        m_kyutai = std::make_shared<kjarni::Transcriber>(std::move(*loaded));
    }
    auto session = m_kyutai->live(m_liveFormat.sampleRate());
    if (!session) {
        post([this, e = describe(session.error())] { setStatus("Live transcription failed: " + e); });
        return;
    }
    post([this] { setStatus("Listening (English or French)..."); });

    while (true) {
        std::vector<float> samples;
        {
            std::unique_lock lock(m_mutex);
            m_ready.wait(lock, stop, [this] { return !m_chunks.empty(); });
            for (auto& chunk : m_chunks) samples.insert(samples.end(), chunk.begin(), chunk.end());
            m_chunks.clear();
        }
        if (!samples.empty()) {
            if (auto words = session->push(samples)) show(*words);
        }
        if (stop.stop_requested()) break;
    }
    if (auto words = session->finish()) show(*words);
    post([this] { setStatus("Stopped listening"); });
}
