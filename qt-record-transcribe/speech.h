#pragma once

#include <QAudioInput>
#include <QAudioSource>
#include <QElapsedTimer>
#include <QFuture>
#include <QMediaCaptureSession>
#include <QMediaRecorder>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QUrl>
#include <QtQml/qqmlregistration.h>

#include <condition_variable>
#include <deque>
#include <memory>
#include <mutex>
#include <stop_token>
#include <thread>
#include <vector>

namespace kjarni {
class Transcriber;
}

// Records from a microphone, transcribes files with Whisper, and writes speech
// as it is heard with Kyutai. The models run inside the application, on worker
// threads, so the UI never waits for them.
class Speech : public QObject {
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QStringList inputs READ inputs NOTIFY inputsChanged)
    Q_PROPERTY(int inputIndex READ inputIndex WRITE setInputIndex NOTIFY inputsChanged)
    Q_PROPERTY(QString status READ status NOTIFY stateChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY stateChanged)
    Q_PROPERTY(bool recording READ recording NOTIFY stateChanged)
    Q_PROPERTY(bool live READ live NOTIFY stateChanged)
    Q_PROPERTY(double progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(QString transcript READ transcript NOTIFY transcriptChanged)

public:
    explicit Speech(QObject* parent = nullptr);
    ~Speech() override;

    QStringList inputs() const { return m_inputNames; }
    int inputIndex() const { return m_inputIndex; }
    void setInputIndex(int index);
    // Picks the first input whose name contains `part`; false when none does.
    bool selectInput(const QString& part);

    QString status() const { return m_status; }
    bool busy() const { return m_busy; }
    bool recording() const { return m_recorder.recorderState() == QMediaRecorder::RecordingState; }
    bool live() const { return m_liveSource != nullptr; }
    double progress() const { return m_progress; }
    QString transcript() const { return m_transcript; }

    // Records the selected input to a file with QMediaRecorder; stopping
    // transcribes the file.
    Q_INVOKABLE void startRecording();
    Q_INVOKABLE void stopRecording();

    // Transcribes an audio or video file: WAV, MP3, FLAC, Ogg, Opus, M4A,
    // MP4, AAC, WebM or MKV.
    Q_INVOKABLE void transcribeFile(const QUrl& file);
    Q_INVOKABLE void cancel();

    // Streams the selected input to Kyutai and shows words as they are heard.
    Q_INVOKABLE void startLive();
    Q_INVOKABLE void stopLive();

    // The last file transcript as SRT subtitles.
    Q_INVOKABLE bool saveSubtitles(const QUrl& file) const;

signals:
    void inputsChanged();
    void stateChanged();
    void progressChanged();
    void transcriptChanged();
    // A file transcription finished (`ok` false on an error or a cancel).
    void transcribed(bool ok);
    // Live words, as they are recognised.
    void heard(const QString& words);

private:
    void refreshInputs();
    void setStatus(const QString& status);
    void setBusy(bool busy);
    void onAudio();
    void liveLoop(std::stop_token stop);

    // The file model (Whisper) and the live model (Kyutai), each loaded on
    // first use on a worker thread.
    std::shared_ptr<kjarni::Transcriber> m_whisper;
    std::shared_ptr<kjarni::Transcriber> m_kyutai;

    QStringList m_inputNames;
    int m_inputIndex = 0;

    QMediaCaptureSession m_session;
    QAudioInput m_audioInput;
    QMediaRecorder m_recorder;

    std::unique_ptr<QAudioSource> m_liveSource;
    QIODevice* m_liveDevice = nullptr;
    std::mutex m_mutex;
    std::condition_variable_any m_ready;
    QAudioFormat m_liveFormat;
    std::deque<std::vector<float>> m_chunks;
    std::jthread m_liveThread;

    QFuture<void> m_work;
    std::stop_source m_cancel;
    QString m_status = "Ready";
    QString m_transcript;
    QString m_srt;
    bool m_busy = false;
    double m_progress = 0;
};
