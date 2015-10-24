import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

ScrollView {
    id: displayToolsTab
    horizontalScrollBarPolicy: Qt.ScrollBarAlwaysOff
    Layout.fillWidth: true

    Component.onCompleted: {
        sofaScene.statusChanged.connect(resetQualityMenus)
        sofaScene.statusChanged.connect(updateSofa)
    }

    Rectangle {
      //  anchors.fill: parent
        Layout.fillWidth: true
        height:childrenRect.height

        GroupBox{
            title:"Clipping"
            RowLayout{
        ColumnLayout {
                      id: entitiesButtonsColumn
                      enabled:true
                      width:childrenRect.width
                      RowLayout{
                          Label {
                              text: "WEIGHT"
                          }
                          Label {
                              text: "753.19 N"
                          }
                          TextField {
                              placeholderText: qsTr("Enter name")
                          }
                      }
                      RowLayout{
                          Label {
                              text: "STANDING HEIGHT"
                          }
                          Label {
                              text: "753.19 N"
                          }
                          TextField {
                              placeholderText: qsTr("Enter name")
                          }
                      }
                      RowLayout{
                          Label {
                              text: "SHOULDER HEIGHT"
                          }
                          Label {
                              text: "753.19 N"
                          }
                          TextField {
                              placeholderText: qsTr("Enter name")
                          }
                      }
                      Label {
                          text: "ARMPIT HEIGHT"
                      }
                      Label {
                          text: "WAIST HEIGHT"
                      }
                      Label {
                          text: "SEATED HEIGHT"
                      }
                      Label {
                          text: "HEAD LENGTH"
                      }
                      Label {
                          text: "HEAD BREADTH"
                      }
                      Label {
                          text: "HEAD TO CHIN HEIGHT"
                      }
                      Label {
                          text: "NECK CIRCUMFERENCE"
                      }
                      Label {
                          text: "SHOULDER BREADTH"
                      }
                      Label {
                          text: "CHEST DEPTH"
                      }
                      Label {
                          text: "CHEST BREADTH"
                      }
                      Label {
                          text: "WAIST DEPTH"
                      }
                      Label {
                          text: "WAIST BREADTH"
                      }
                      Label {
                          text: "BUTTOCK DEPTH"
                      }
                      Label {
                          text: "HEIGHT BREADTH, STANDING"
                      }
                      Label {
                          text: "SHOULDER TO ELBOW LENGTH"
                      }
                  }
                  ColumnLayout {
                      id: entitiesButtonsColumn2
                      enabled:true
                      width:childrenRect.width
                      Label {
                          text: "VALUE"
                      }

                      Label {
                          text: "1.7977 m"
                      }
                      Label {
                          text: "1.4896 m"
                      }
                      Label {
                          text: "1.3111 m"
                      }
                      Label {
                          text: "1.0925 m"
                      }
                      Label {
                          text: "1.0925 m"
                      }
                      Label {
                          text: "HEAD LENGTH"
                      }
                      Label {
                          text: "HEAD BREADTH"
                      }
                      Label {
                          text: "HEAD TO CHIN HEIGHT"
                      }
                      Label {
                          text: "NECK CIRCUMFERENCE"
                      }
                      Label {
                          text: "SHOULDER BREADTH"
                      }
                      Label {
                          text: "CHEST DEPTH"
                      }
                      Label {
                          text: "CHEST BREADTH"
                      }
                      Label {
                          text: "WAIST DEPTH"
                      }
                      Label {
                          text: "WAIST BREADTH"
                      }
                      Label {
                          text: "BUTTOCK DEPTH"
                      }
                      Label {
                          text: "HEIGHT BREADTH, STANDING"
                      }
                      Label {
                          text: "SHOULDER TO ELBOW LENGTH"
                      }
                  }
                  ColumnLayout {
                      id: entitiesButtonsColumn3
                      enabled:true
                      width:childrenRect.width
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                      TextField {
                          placeholderText: qsTr("Enter name")
                      }
                  }
        }
        }

}
}
