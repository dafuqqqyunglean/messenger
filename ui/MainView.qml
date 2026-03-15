import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    width: 1100
    height: 700

    property string currentUser: chatClient.username
    property bool joined: false

    Rectangle {
        anchors.fill: parent
        color: "#17212b"

        RowLayout {
            anchors.fill: parent
            spacing: 0

            Rectangle {
                Layout.preferredWidth: 320
                Layout.fillHeight: true
                color: "#202b36"

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 0

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 72
                        color: "#2a3947"

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 16
                            anchors.rightMargin: 16
                            spacing: 12

                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 2

                                Text {
                                    text: "Messenger"
                                    color: "white"
                                    font.pixelSize: 20
                                    font.bold: true
                                }

                                Text {
                                    text: "Active users"
                                    color: "#9db1c5"
                                    font.pixelSize: 12
                                }
                            }
                        }
                    }

                    ListView {
                        id: usersList
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 2
                        model: chatClient.users

                        delegate: Rectangle {
                            width: usersList.width
                            height: 64
                            color: "#202b36"

                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 16
                                anchors.rightMargin: 16
                                spacing: 12

                                Rectangle {
                                    width: 40
                                    height: 40
                                    radius: 20
                                    color: "#3f5873"

                                    Text {
                                        anchors.centerIn: parent
                                        text: model.name.length > 0
                                              ? model.name.charAt(0).toUpperCase()
                                              : "U"
                                        color: "white"
                                        font.pixelSize: 16
                                        font.bold: true
                                    }
                                }

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    spacing: 2

                                    Text {
                                        text: model.name === currentUser
                                              ? model.name + " (you)"
                                              : model.name
                                        color: "white"
                                        font.pixelSize: 15
                                        font.bold: model.name === currentUser
                                        elide: Text.ElideRight
                                        Layout.fillWidth: true
                                        horizontalAlignment: Text.AlignLeft
                                    }

                                    Text {
                                        text: "online"
                                        color: "#7f91a4"
                                        font.pixelSize: 12
                                        horizontalAlignment: Text.AlignLeft
                                    }
                                }
                            }

                            Rectangle {
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.bottom: parent.bottom
                                height: 1
                                color: "#263442"
                            }
                        }
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: "#0f1720"

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 0

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 72
                        color: "#1f2c39"

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 20
                            anchors.rightMargin: 20
                            spacing: 12

                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 2

                                Text {
                                    text: "General chat"
                                    color: "white"
                                    font.pixelSize: 18
                                    Layout.fillWidth: true
                                    font.bold: true
                                    horizontalAlignment: Text.AlignLeft
                                }

                                Text {
                                    text: "Messages"
                                    color: "#90a4b8"
                                    font.pixelSize: 12
                                    horizontalAlignment: Text.AlignLeft
                                }
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        color: "#0f1720"

                        ListView {
                            id: messagesList
                            anchors.fill: parent
                            anchors.margins: 16
                            clip: true
                            spacing: 8
                            model: chatClient.messages

                            delegate: Rectangle {
                                width: messagesList.width
                                height: Math.max(52, messageText.implicitHeight + userText.implicitHeight + 18)
                                color: "#22303d"
                                radius: 8

                                Column {
                                    anchors.fill: parent
                                    anchors.leftMargin: 12
                                    anchors.rightMargin: 12
                                    anchors.topMargin: 8
                                    anchors.bottomMargin: 8
                                    spacing: 2

                                    Text {
                                        id: userText
                                        text: model.user
                                        color: "#8ab4f8"
                                        font.pixelSize: 12
                                        font.bold: true
                                        horizontalAlignment: Text.AlignLeft
                                    }

                                    Text {
                                        id: messageText
                                        width: parent.width
                                        text: model.text
                                        color: "white"
                                        wrapMode: Text.Wrap
                                        font.pixelSize: 14
                                        horizontalAlignment: Text.AlignLeft
                                    }
                                }
                            }

                            onCountChanged: positionViewAtEnd()
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 84
                        color: "#1f2c39"

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 16
                            anchors.rightMargin: 16
                            anchors.topMargin: 14
                            anchors.bottomMargin: 14
                            spacing: 12

                            Rectangle {
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                radius: 22
                                color: "#2a3947"

                                TextField {
                                    id: messageField
                                    anchors.fill: parent
                                    anchors.leftMargin: 16
                                    anchors.rightMargin: 16
                                    placeholderText: joined ? "Write a message..." : "Choose a name first..."
                                    color: "white"
                                    placeholderTextColor: "#8ea2b5"
                                    background: null
                                    enabled: joined

                                    onAccepted: {
                                        if (enabled && text.trim().length > 0) {
                                            chatClient.sendMessage(text)
                                            text = ""
                                        }
                                    }
                                }
                            }

                            Rectangle {
                                id: sendButton
                                Layout.preferredWidth: 110
                                Layout.fillHeight: true
                                radius: 22
                                color: !joined
                                       ? "#4a5663"
                                       : (sendMouseArea.pressed ? "#4673a3" : "#5288c1")

                                Text {
                                    anchors.centerIn: parent
                                    text: "Send"
                                    color: "white"
                                    font.pixelSize: 15
                                    font.bold: true
                                }

                                MouseArea {
                                    id: sendMouseArea
                                    anchors.fill: parent
                                    enabled: joined

                                    onClicked: {
                                        if (messageField.text.trim().length > 0) {
                                            chatClient.sendMessage(messageField.text)
                                            messageField.text = ""
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    Rectangle {
        anchors.fill: parent
        visible: !joined
        color: "#80000000"
        z: 100

        Rectangle {
            width: 360
            height: 220
            anchors.centerIn: parent
            radius: 18
            color: "#1f2c39"
            border.color: "#2a3947"
            border.width: 1

            Column {
                anchors.fill: parent
                anchors.margins: 24
                spacing: 18

                Text {
                    text: "Enter your name"
                    color: "white"
                    font.pixelSize: 22
                    font.bold: true
                }

                Text {
                    text: "Choose a nickname to join the chat"
                    color: "#9db1c5"
                    font.pixelSize: 13
                }

                Rectangle {
                    width: parent.width
                    height: 48
                    radius: 24
                    color: "#2a3947"

                    TextField {
                        id: nameField
                        anchors.fill: parent
                        anchors.leftMargin: 16
                        anchors.rightMargin: 16
                        placeholderText: "Your name"
                        color: "white"
                        placeholderTextColor: "#8ea2b5"
                        background: null

                        onAccepted: {
                            const trimmed = text.trim()
                            if (trimmed.length > 0) {
                                chatClient.username = trimmed
                                chatClient.join()
                                joined = true
                            }
                        }

                        Component.onCompleted: forceActiveFocus()
                    }
                }

                Rectangle {
                    width: parent.width
                    height: 48
                    radius: 24
                    color: joinMouse.pressed ? "#4673a3" : "#5288c1"

                    Text {
                        anchors.centerIn: parent
                        text: "Join"
                        color: "white"
                        font.pixelSize: 15
                        font.bold: true
                    }

                    MouseArea {
                        id: joinMouse
                        anchors.fill: parent

                        onClicked: {
                            const trimmed = nameField.text.trim()
                            if (trimmed.length > 0) {
                                chatClient.username = trimmed
                                chatClient.join()
                                joined = true
                            }
                        }
                    }
                }
            }
        }
    }
}