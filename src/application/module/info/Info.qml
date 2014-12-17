import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import piper.Info 1.0

TextArea {
    Info {
        id: myInfo
    }

    text:myInfo.info
}
