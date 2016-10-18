import QtQuick 2.5
import QtQuick.Window 2.2
import Qt.labs.settings 1.0

Window {
    id: root
    visible: false
    modality: Qt.NonModal
    flags: Qt.Tool | Qt.WindowCloseButtonHint | Qt.WindowMinMaxButtonsHint
    color: "lightgray"
    /** bind the window position to the moduleLoader position
     * so as to initialize the tool window in the top-left corner of the moduleLoader
     * \todo find a smarter way to position tool window ?
     * \todo save tool window position using QSettings to have it persistent
     */
    contentItem.enabled: !context.isBusy
    x: settings.x
    y: settings.y
    Settings {
        id: settings
        property int x: applicationWindow.x+0.5*applicationWindow.width-root.width
        property int y: applicationWindow.y+0.8*applicationWindow.height-root.height
        Component.onCompleted: {
            category = applicationWindow.currentModuleName + "_" + root.title.replace(" ","_");
        }
    }

    Component.onDestruction: {
        settings.x = root.x;
        settings.y = root.y;
    }

    /// set the window size to the implicit size of its content
    function adjustWindowSizeToContent(heightMargin, widthMargin) {
        width = contentItem.children[0].implicitWidth + widthMargin;
        height = contentItem.children[0].implicitHeight + heightMargin;
    }

    /// fix the window size to its current size
    function setCurrentWindowSizeFixed() {
        minimumWidth=width;minimumHeight=height;
        maximumWidth=width;maximumHeight=height;
    }

    /// set the minimum window size to its current size
    function setCurrentWindowSizeMinimum() {
        minimumWidth=width;minimumHeight=height;
    }

    // default behavior to adjust the tool window size to its content
    Component.onCompleted: { adjustWindowSizeToContent(0, 0); }

    onVisibleChanged: {
        // break the above binding to remember window user position when it is shown/hidden again
        if (settings.y < 0)
            settings.y = applicationWindow.y+0.8*applicationWindow.height-root.height
        else
            settings.y=settings.y;
        if (settings.x < 0)
            settings.x = applicationWindow.x+0.5*applicationWindow.width-root.width
        else
            settings.x=settings.x;
    }

    onActiveFocusItemChanged: {
        // make inactive window transluscent
        if (activeFocusItem!=null) opacity=1.0;
        else opacity=0.7;
    }

}
