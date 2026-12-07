#include "speech.h"

#include <QCommandLineParser>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QTextStream>
#include <QTimer>

#include <cstdio>

// With no options this opens the window. The options run the same Speech
// object without one, which is how the example is tested:
//   --transcribe FILE       transcribe a file and print the text
//   --record SECONDS        record, then transcribe the recording
//   --live SECONDS          print words as they are heard
//   --input NAME            the microphone whose name contains NAME
int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    app.setApplicationName("Kjarni Speech");

    QCommandLineParser parser;
    parser.addHelpOption();
    QCommandLineOption fileOpt("transcribe", "Transcribe FILE and print the text.", "FILE");
    QCommandLineOption recordOpt("record", "Record for SECONDS, then transcribe.", "SECONDS");
    QCommandLineOption liveOpt("live", "Transcribe the microphone live for SECONDS.", "SECONDS");
    QCommandLineOption inputOpt("input", "Use the input whose name contains NAME.", "NAME");
    parser.addOptions({fileOpt, recordOpt, liveOpt, inputOpt});
    parser.process(app);

    const bool headless = parser.isSet(fileOpt) || parser.isSet(recordOpt) || parser.isSet(liveOpt);
    if (!headless) {
        QQmlApplicationEngine engine;
        QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app,
                         [] { QCoreApplication::exit(1); }, Qt::QueuedConnection);
        engine.loadFromModule("KjarniSpeech", "Main");
        return app.exec();
    }

    Speech speech;
    QTextStream out(stdout);
    if (parser.isSet(inputOpt) && !speech.selectInput(parser.value(inputOpt))) {
        out << "No input matches \"" << parser.value(inputOpt) << "\". Inputs:\n";
        for (const auto& name : speech.inputs()) out << "  " << name << "\n";
        return 1;
    }
    QString lastStatus;
    QObject::connect(&speech, &Speech::stateChanged, [&] {
        if (speech.status() == lastStatus) return;
        lastStatus = speech.status();
        std::fprintf(stderr, "%s\n", qPrintable(lastStatus));
    });
    QObject::connect(&speech, &Speech::transcribed, [&](bool ok) {
        out << speech.transcript() << "\n";
        out.flush();
        QCoreApplication::exit(ok ? 0 : 1);
    });

    if (parser.isSet(fileOpt)) {
        speech.transcribeFile(QUrl::fromLocalFile(parser.value(fileOpt)));
    } else if (parser.isSet(recordOpt)) {
        speech.startRecording();
        QTimer::singleShot(parser.value(recordOpt).toDouble() * 1000, &speech, &Speech::stopRecording);
    } else {
        QObject::connect(&speech, &Speech::heard, [&](const QString& words) {
            out << words;
            out.flush();
        });
        speech.startLive();
        QTimer::singleShot(parser.value(liveOpt).toDouble() * 1000, &speech, [&] {
            speech.stopLive();
            out << "\n";
            QCoreApplication::exit(0);
        });
    }
    return app.exec();
}
