import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import KjarniSpeech

ApplicationWindow {
    width: 760
    height: 560
    visible: true
    title: "Record and transcribe, offline"

    Speech { id: speech }

    FileDialog {
        id: openDialog
        title: "Transcribe a recording"
        nameFilters: ["Audio and video (*.wav *.mp3 *.flac *.ogg *.opus *.m4a *.mp4 *.aac *.webm *.mkv)",
                      "All files (*)"]
        onAccepted: speech.transcribeFile(selectedFile)
    }

    FileDialog {
        id: saveDialog
        title: "Save subtitles"
        fileMode: FileDialog.SaveFile
        defaultSuffix: "srt"
        nameFilters: ["SubRip subtitles (*.srt)"]
        onAccepted: speech.saveSubtitles(selectedFile)
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 10

        RowLayout {
            Label { text: "Microphone" }
            ComboBox {
                Layout.fillWidth: true
                model: speech.inputs
                currentIndex: speech.inputIndex
                onActivated: (index) => speech.inputIndex = index
                enabled: !speech.recording && !speech.live
            }
        }

        RowLayout {
            spacing: 8
            Button {
                text: speech.recording ? "Stop and transcribe" : "Record"
                enabled: !speech.busy && !speech.live
                onClicked: speech.recording ? speech.stopRecording() : speech.startRecording()
            }
            Button {
                text: "Open a file..."
                enabled: !speech.busy && !speech.recording && !speech.live
                onClicked: openDialog.open()
            }
            Button {
                text: speech.live ? "Stop live" : "Live"
                enabled: !speech.busy && !speech.recording
                onClicked: speech.live ? speech.stopLive() : speech.startLive()
            }
            Item { Layout.fillWidth: true }
            Button {
                text: "Cancel"
                visible: speech.busy
                onClicked: speech.cancel()
            }
            Button {
                text: "Save SRT..."
                enabled: !speech.busy && speech.transcript.length > 0 && !speech.live
                onClicked: saveDialog.open()
            }
        }

        ProgressBar {
            Layout.fillWidth: true
            visible: speech.busy
            value: speech.progress
        }

        Label {
            text: speech.status
            opacity: 0.7
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            TextArea {
                text: speech.transcript
                readOnly: true
                wrapMode: TextEdit.Wrap
                placeholderText: "Record, open a file, or go live. Nothing leaves this computer."
                font.pointSize: 13
            }
        }
    }
}
