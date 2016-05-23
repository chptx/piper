import QtQuick 2.3
import QtQuick.Window 2.2

Window {
    visible: false
    color: "lightgray"
    // bind the window position to the application window position
    // so as to initialize the tool window in the top-left corner of the application  window
    x:applicationWindow.x
    y:applicationWindow.y

    onVisibleChanged: {
        // break the above binding to remember window user position when it is shown/hidden again
        x=x;
        y=y;
    }

    onActiveFocusItemChanged: {
        // make inactive window transluscent
        if (activeFocusItem!=null) opacity=1.0;
        else opacity=0.7;
    }

}
