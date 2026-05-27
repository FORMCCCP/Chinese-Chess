import QtQuick
import QtQuick.Layouts

Item {
    required property var game

    readonly property int boardOffsetX: 82
    readonly property int boardOffsetY: 45
    readonly property int cellSize: 68
    readonly property int lowerOffset: 8
    readonly property int pieceSize: 70

    // 行列转换成像素坐标
    function posX(col){
        return boardOffsetX + cellSize * col
    }
    function posY(row){
        return row > 4 ? boardOffsetY + lowerOffset + cellSize * row
                       : boardOffsetY + cellSize * row
    }

    // 像素坐标转换成行列坐标交点
    function locateCell(x, y){
       for(let row = 0; row < 10; row++){
           for(let col = 0; col < 9; col++){
               const dx = x - posX(col)
               const dy = y - posY(row)
               if(dx * dx + dy * dy <= (cellSize * cellSize) / 4){
                   return {Row: row, Col: col}
               }
           }
       }
       return null
    }

    // 背景
    Rectangle{
        anchors.fill: parent
        color: "#caa173"
    }

    RowLayout{
        anchors.fill: parent
        anchors.margins: 16
        spacing: 17

        // 棋盘部分
        Item{
            id: board
            Layout.preferredWidth: 649
            Layout.fillHeight: true

            Image{
                anchors.fill: parent
                source: "qrc:/images/board.png"
                fillMode: Image.PreserveAspectFit
            }
        }

        // 右边UI部分
        Rectangle{
            Layout.fillHeight: true
            Layout.fillWidth: true
            radius: 18
            color: "#f0dfbd"
            border.width: 2
            border.color: "#8c6239"
        }
    }
}
