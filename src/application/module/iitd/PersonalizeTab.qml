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
		RowLayout{
		Layout.alignment: Qt.AlignTop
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
                          TextField { id:a1;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
                              text: "STANDING HEIGHT"
                          }
                          Label {
                              text: "1.7977 m"
                          }
                          TextField { id:a2;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
                              text: "SHOULDER HEIGHT"
                          }
                          Label {
                              text: "1.4896 m"
                          }
                          TextField { id:a3;
                              placeholderText: qsTr("0")
                          }
                      }
					  RowLayout{
                          Label {
							  text: "ARMPIT HEIGHT"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a4;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "WAIST HEIGHT"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a5;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "SEATED HEIGHT"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a6;
                              placeholderText: qsTr("0")
                          }
                      }
					  RowLayout{
                          Label {
							  text: "HEAD LENGTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a7;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "HEAD BREADTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a8;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "HEAD TO CHIN HEIGHT"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a9;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "NECK CIRCUMFERENCE"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a10;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "SHOULDER BREADTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a11;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "CHEST DEPTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a12;
                              placeholderText: qsTr("0")
                          }
                      }
					  RowLayout{
                          Label {
							  text: "CHEST BREADTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a13;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "WAIST DEPTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a14;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "WAIST BREADTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a15;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "BUTTOCK DEPTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a16;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "HEIGHT BREADTH, STANDING"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a17;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "SHOULDER TO ELBOW LENGTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:a18;
                              placeholderText: qsTr("0")
                          }
                      }
                  }
				  ColumnLayout {
                      id: entitieButtonsColumn
                      enabled:true
                      width:childrenRect.width
                      RowLayout{
                          Label {
                              text: "FOREARM-HAND LENGTH"
                          }
                          Label {
                              text: "0.2759 m"
                          }
                          TextField { id:b1;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
                              text: "BICEPS CIRCUMFERENCE"
                          }
                          Label {
                              text: "0.3316 m"
                          }
                          TextField { id:b2;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
                              text: "ELBOW CIRCUMFERENCE"
                          }
                          Label {
                              text: "0.2692 m"
                          }
                          TextField { id:b3;
                              placeholderText: qsTr("0")
                          }
                      }
					  RowLayout{
                          Label {
							  text: "FOREARM CIRCUMFERENCE"
						  }
                          Label {
                              text: "0.2808 m"
                          }
                          TextField { id:b4;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "WRIST CIRCUMFERENCE"
						  }
                          Label {
                              text: "0.1817 m"
                          }
                          TextField { id:b5;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "KNEE HEIGHT, SEATED"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:b6;
                              placeholderText: qsTr("0")
                          }
                      }
					  RowLayout{
                          Label {
							  text: "THIGH CIRCUMFERENCE"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:b7;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "UPPER LEG CIRCUMFERENCE"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:b8;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "KNEE CIRCUMFERENCE"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:b9;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "CALF CIRCUMFERENCE"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:b10;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "ANKLE CIRCUMFERENCE"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:b11;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "ANKLE HEIGHT, OUTSIDE"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:b12;
                              placeholderText: qsTr("0")
                          }
                      }
					  RowLayout{
                          Label {
							  text: "FOOT BREADTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:b13;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "FOOT LENGTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:b14;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "HAND BREADTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:b15;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "HAND LENGTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:b16;
                              placeholderText: qsTr("0")
                          }
                      }
                      RowLayout{
                          Label {
							  text: "HAND DEPTH"
						  }
                          Label {
                              text: "1.3111 m"
                          }
                          TextField { id:b17;
                              placeholderText: qsTr("0")
                          }
                      }
                  }
        }
        }
		ColumnLayout{
		Layout.alignment: Qt.AlignTop
			GroupBox{
            title:"Options"
            ColumnLayout{
				ExclusiveGroup { id: radioSides }
                RadioButton {id: five; text: "5th Percentile"; exclusiveGroup: radioSides ;property int a: 0;
                    onClicked:{
                        myIitd.setClipSide(a);
                    }
                }
                RadioButton {id: fifty; text: "50th Percentile"; exclusiveGroup: radioSides;property int a: 1;
                    onClicked:{
                        myIitd.setClipSide(a);
                    }
                }
				RadioButton {id: seventyfive; text: "75th Percentile"; exclusiveGroup: radioSides;property int a: 1;
                    onClicked:{
                        myIitd.setClipSide(a);
                    }
                }
				RadioButton {id: nintyfive; text: "95th Percentile"; exclusiveGroup: radioSides;property int a: 1;
                    onClicked:{
                        a1.text = "853";	a2.text = "1.875";	a3.text = "1.543";	a4.text = "1.384";	a5.text = "1.137";	a6.text = "0.9731";
						a7.text = "0.2014";	a8.text = "0.1572";	a9.text = "0.2325";	a10.text = "0.3901";	a11.text = "0.4193";	a12.text = "0.2515";
						a13.text = "0.33669";	a14.text = "0.2283";	a15.text = "0.3208";	a16.text = "0.2468";	a17.text = "0.3655";	a18.text = "0.3499";

						b1.text = "0.521";	b2.text = "0.3212";	b3.text = "0.3233";	b4.text = "0.2884";	b5.text = "0.1811";	b6.text = "0.5939";
						b7.text = "0.6047";	b8.text = "0.5034";	b9.text = "0.4012";	b10.text = "0.3809";	b11.text = "0.2308";	b12.text = "0.1461";
						b13.text = "0.1012";	b14.text = "0.2836";	b15.text = "0.0917";	b16.text = "0.1998";	b17.text = "0.0283";
                    }
                }
				Button {
				id: applyButton
				text: "Apply"
				tooltip: "Apply"
				onClicked: {
					//clipping()
				}
			}
		}
		}
		}
		}
}
}
