import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtWebEngine
ApplicationWindow {
 id: win; visible:true; width:1440; height:900; minimumWidth:900; minimumHeight:620
 title:"GoFox"; color:"#101319"
 property color panel:"#191e27"; property color raised:"#222936"; property color ink:"#edf2f7"; property color muted:"#98a5b5"; property color accent:"#f28a36"
 function tabId(){return browser.tabs.length?browser.tabs[browser.currentIndex].id:""}
 ColumnLayout { anchors.fill:parent; spacing:0
  Rectangle { Layout.fillWidth:true; Layout.preferredHeight:48; color:win.panel
   RowLayout { anchors.fill:parent; anchors.leftMargin:12; anchors.rightMargin:10; spacing:6
    Repeater { model:browser.tabs
     delegate:Rectangle { required property var modelData; required property int index
      Layout.preferredWidth:Math.min(220,Math.max(135,label.implicitWidth+54)); Layout.fillHeight:true; radius:9; color:index===browser.currentIndex?win.raised:"transparent"
      RowLayout { anchors.fill:parent; anchors.leftMargin:12; anchors.rightMargin:6; spacing:8
       Rectangle { width:8;height:8;radius:4;color:modelData.loading?win.accent:"#718096" }
       Label { id:label; Layout.fillWidth:true; text:modelData.title; color:win.ink; elide:Text.ElideRight; font.pixelSize:12 }
       ToolButton { text:"×"; onClicked:browser.closeTab(modelData.id) }
      }
      MouseArea { anchors.fill:parent; z:-1; onClicked:browser.currentIndex=index }
     }
    }
    ToolButton { text:"+"; font.pixelSize:20; onClicked:browser.addTab("about:blank") }
    Item { Layout.fillWidth:true }
    Label { text:"GoFox"; color:win.muted; font.bold:true }
   }
  }
  Rectangle { Layout.fillWidth:true; Layout.preferredHeight:58; color:win.raised
   RowLayout { anchors.fill:parent; anchors.leftMargin:14; anchors.rightMargin:14; spacing:8
    ToolButton { text:"‹"; font.pixelSize:25; onClicked:page.goBack() }
    ToolButton { text:"›"; font.pixelSize:25; onClicked:page.goForward() }
    ToolButton { text:"↻"; onClicked:page.reload() }
    Rectangle { Layout.fillWidth:true; Layout.preferredHeight:40; radius:12; color:"#11161e"; border.color:address.activeFocus?win.accent:"#303947"
     RowLayout { anchors.fill:parent; anchors.leftMargin:12; anchors.rightMargin:8
      Label { text:"⌕"; color:win.muted; font.pixelSize:19 }
      TextField { id:address; Layout.fillWidth:true; background:null; color:win.ink; placeholderText:"Введите адрес или поисковый запрос"; selectByMouse:true
       onAccepted:{browser.navigate(win.tabId(),text);page.forceActiveFocus()}
      }
      ToolButton { text:"☆"; onClicked:browser.addBookmark(page.url.toString(),page.title) }
     }
    }
    ToolButton { text:"⋮"; font.pixelSize:20 }
   }
  }
  WebEngineView { id:page; Layout.fillWidth:true; Layout.fillHeight:true
   url:browser.tabs.length?browser.tabs[browser.currentIndex].url:"about:blank"
   onUrlChanged:address.text=url.toString()
   onTitleChanged:browser.updateTab(win.tabId(),url.toString(),title,loading)
   onLoadingChanged:function(req){browser.updateTab(win.tabId(),url.toString(),title,req.status===WebEngineView.LoadStartedStatus)}
  }
  Rectangle { Layout.fillWidth:true; Layout.preferredHeight:27; color:win.panel
   RowLayout { anchors.fill:parent; anchors.leftMargin:14; anchors.rightMargin:14
    Label { text:"GoFox 0.1.0 · Qt WebEngine"; color:win.muted; font.pixelSize:10 }
    Item { Layout.fillWidth:true }
    Label { text:page.loading?"Загрузка…":"Готово"; color:win.muted; font.pixelSize:10 }
   }
  }
 }
}
