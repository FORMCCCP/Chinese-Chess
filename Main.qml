import QtQuick
import QtQuick.Controls

ApplicationWindow {
    width: 1120
    height: 760
    visible: true
    title: qsTr("中国象棋")

    StackView{
        anchors.fill: parent
        initialItem: gamePage

        GamePage{
            id: gamePage
            game: game
        }
    }


}
