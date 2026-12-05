import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Window 2.15

ApplicationWindow {
    id: root
    visible: true
    visibility: Window.FullScreen
    color: "#070B16"
    title: "NOVA OS"

    property bool launcherOpen: false
    property bool settingsOpen: false
    property bool welcomeOpen: true
    property string clockText: Qt.formatDateTime(new Date(), "ddd, dd MMM  •  hh:mm")

    function openApplication(name) {
        if (name === "settings") {
            settingsOpen = true
        } else {
            Nova.launch(name)
        }
    }

    Timer {
        interval: 1000
        running: true
        repeat: true
        onTriggered: root.clockText = Qt.formatDateTime(new Date(), "ddd, dd MMM  •  hh:mm")
    }

    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#101B35" }
            GradientStop { position: 0.48; color: "#090F20" }
            GradientStop { position: 1.0; color: "#050812" }
        }
    }

    Rectangle {
        width: parent.width * 0.48
        height: parent.height * 0.58
        radius: width / 2
        x: parent.width * 0.35
        y: parent.height * 0.05
        opacity: 0.24
        rotation: -18
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#536EFF" }
            GradientStop { position: 1.0; color: "#A34DFF" }
        }
    }

    Rectangle {
        width: parent.width * 0.34
        height: parent.height * 0.42
        radius: width / 2
        x: parent.width * 0.08
        y: parent.height * 0.48
        opacity: 0.16
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#37B8D8" }
            GradientStop { position: 1.0; color: "#364BBD" }
        }
    }

    Repeater {
        model: 48
        Rectangle {
            required property int index
            width: (index % 4 === 0) ? 3 : 2
            height: width
            radius: width
            x: (index * 137 + 29) % Math.max(1, root.width)
            y: (index * 83 + 17) % Math.max(1, root.height)
            color: "#C9D7FF"
            opacity: 0.12 + ((index * 7) % 6) / 20
        }
    }

    Row {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 34
        spacing: 12

        Rectangle {
            width: 42
            height: 42
            radius: 14
            gradient: Gradient {
                GradientStop { position: 0.0; color: "#7790FF" }
                GradientStop { position: 1.0; color: "#A45CFF" }
            }
            Text {
                anchors.centerIn: parent
                text: "✦"
                color: "white"
                font.pixelSize: 25
            }
        }

        Column {
            spacing: 1
            Text {
                text: "NOVA"
                color: "#F2F5FF"
                font.pixelSize: 19
                font.bold: true
                font.letterSpacing: 3
            }
            Text {
                text: "BEYOND COMPUTING."
                color: "#9EABD0"
                font.pixelSize: 8
                font.letterSpacing: 1.8
            }
        }

        Item { width: 1; height: 1 }

        Text {
            anchors.verticalCenter: parent.verticalCenter
            text: "DEBIAN STABLE  •  LIVE ALPHA"
            color: "#8795B9"
            font.pixelSize: 10
            font.letterSpacing: 1.2
        }

        Item { width: 12; height: 1 }

        Text {
            anchors.verticalCenter: parent.verticalCenter
            text: root.clockText
            color: "#DCE4FF"
            font.pixelSize: 12
        }
    }

    Column {
        visible: root.welcomeOpen
        anchors.centerIn: parent
        spacing: 14
        width: Math.min(parent.width * 0.78, 760)

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "A NEW WAY TO COMPUTE"
            color: "#AEBFFF"
            font.pixelSize: 11
            font.letterSpacing: 3
        }

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Welcome to NOVA."
            color: "#F5F7FF"
            font.pixelSize: Math.min(root.height * 0.075, 64)
            font.bold: true
        }

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width * 0.8
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            text: "A fresh desktop experience, built on Debian and powered by Wayland."
            color: "#AFBAD7"
            font.pixelSize: 16
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 12

            Button {
                text: "Explore NOVA"
                onClicked: root.welcomeOpen = false
                background: Rectangle {
                    radius: 15
                    color: "#718BFF"
                    border.color: "#A9B9FF"
                }
                contentItem: Text {
                    text: parent.text
                    color: "#FFFFFF"
                    font.pixelSize: 14
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    padding: 10
                }
            }

            Button {
                text: "Open apps"
                onClicked: {
                    root.welcomeOpen = false
                    root.launcherOpen = true
                }
                background: Rectangle {
                    radius: 15
                    color: "#55304468"
                    border.color: "#6687B8E8"
                }
                contentItem: Text {
                    text: parent.text
                    color: "#EAF0FF"
                    font.pixelSize: 14
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    padding: 10
                }
            }
        }
    }

    Rectangle {
        id: dock
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 24
        width: Math.min(parent.width - 40, 570)
        height: 78
        radius: 25
        color: "#B916203B"
        border.color: "#557A91C8"

        Row {
            anchors.centerIn: parent
            spacing: 12

            Repeater {
                model: [
                    { label: "Browser", glyph: "◉", app: "browser" },
                    { label: "Files", glyph: "▰", app: "files" },
                    { label: "Terminal", glyph: ">_", app: "terminal" },
                    { label: "Settings", glyph: "⚙", app: "settings" },
                    { label: "Apps", glyph: "✣", app: "launcher" }
                ]

                Button {
                    required property var modelData
                    width: 66
                    height: 62
                    onClicked: {
                        if (modelData.app === "launcher") {
                            root.launcherOpen = !root.launcherOpen
                        } else {
                            root.openApplication(modelData.app)
                        }
                    }
                    background: Rectangle {
                        radius: 17
                        color: parent.down ? "#556A91D9" : "#332D3F64"
                        border.color: "#334F6499"
                    }
                    contentItem: Column {
                        spacing: 2
                        Text {
                            text: modelData.glyph
                            color: "#EAF0FF"
                            font.pixelSize: 23
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                        Text {
                            text: modelData.label
                            color: "#C9D5F2"
                            font.pixelSize: 9
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                    }
                }
            }
        }
    }

    Rectangle {
        id: launcher
        visible: root.launcherOpen
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: dock.top
        anchors.bottomMargin: 14
        width: Math.min(parent.width - 36, 520)
        height: 270
        radius: 24
        color: "#EF111A30"
        border.color: "#7792BFEA"

        Column {
            anchors.fill: parent
            anchors.margins: 22
            spacing: 14

            Row {
                width: parent.width
                Text {
                    text: "Applications"
                    color: "#F4F6FF"
                    font.pixelSize: 21
                    font.bold: true
                }
                Item { width: parent.width - 180; height: 1 }
                Button {
                    text: "×"
                    onClicked: root.launcherOpen = false
                    background: Rectangle { color: "transparent" }
                    contentItem: Text {
                        text: parent.text
                        color: "#AEBBE0"
                        font.pixelSize: 25
                    }
                }
            }

            Grid {
                columns: 2
                spacing: 10

                Repeater {
                    model: [
                        { label: "NOVA Browser · Chromium", app: "browser" },
                        { label: "NOVA Explorer", app: "files" },
                        { label: "Terminal", app: "terminal" },
                        { label: "NOVA Settings · Preview", app: "settings" }
                    ]

                    Button {
                        required property var modelData
                        width: 220
                        height: 70
                        text: modelData.label
                        onClicked: {
                            root.launcherOpen = false
                            root.openApplication(modelData.app)
                        }
                        background: Rectangle {
                            radius: 15
                            color: parent.down ? "#667391C7" : "#442A3C60"
                            border.color: "#445E77A8"
                        }
                        contentItem: Text {
                            text: parent.text
                            color: "#E9EEFF"
                            font.pixelSize: 12
                            wrapMode: Text.WordWrap
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                    }
                }
            }
        }
    }

    Rectangle {
        visible: root.settingsOpen
        anchors.fill: parent
        color: "#A9070B18"

        MouseArea {
            anchors.fill: parent
            onClicked: root.settingsOpen = false
        }

        Rectangle {
            anchors.centerIn: parent
            width: Math.min(parent.width - 40, 520)
            height: 330
            radius: 25
            color: "#F0141D35"
            border.color: "#7792BFEA"

            Column {
                anchors.fill: parent
                anchors.margins: 26
                spacing: 15

                Text {
                    text: "NOVA Settings"
                    color: "#F3F6FF"
                    font.pixelSize: 25
                    font.bold: true
                }
                Text {
                    width: parent.width
                    wrapMode: Text.WordWrap
                    text: "This is the first shell prototype. System configuration panels are being developed."
                    color: "#B8C5E2"
                    font.pixelSize: 14
                }
                Text { text: "Platform     Debian 13 · Trixie"; color: "#DCE5FF"; font.pixelSize: 13 }
                Text { text: "Session      KWin · Wayland"; color: "#DCE5FF"; font.pixelSize: 13 }
                Text { text: "Memory       ZRAM architecture selected"; color: "#DCE5FF"; font.pixelSize: 13 }
                Item { width: 1; height: 1 }
                Button {
                    text: "Close"
                    onClicked: root.settingsOpen = false
                    background: Rectangle { radius: 13; color: "#718BFF" }
                    contentItem: Text {
                        text: parent.text
                        color: "white"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }
            }
        }
    }
}
