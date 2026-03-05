import QtQuick
import QtQuick.Window
import ControleDeFaltas
import QtQuick.Controls 2.15

Window {
    id: window
    width: 360
    height: 640
    visible: true
    color: "#5d5d5d"
    title: "Controle de Faltas"

    Controller {
        id: backend
        onDataChanged: {
            listView.model = backend.getSubjects()
        }
    }

    Text {
        id: text1
        text: qsTr("Contador de Faltas")
        font.pixelSize: 22
        color: "white"

        anchors.top: parent.top
        anchors.topMargin: 40
        anchors.horizontalCenter: parent.horizontalCenter
    }

    ListView {
        id: listView
        width: parent.width * 0.85
        height: 350
        spacing: 20

        anchors.top: text1.bottom
        anchors.topMargin: 20
        anchors.horizontalCenter: parent.horizontalCenter

        model: backend.getSubjects()
        clip: true
        focus: true
        currentIndex: -1

        delegate: Item {
            width: listView.width
            height: 70

            Column {
                anchors.fill: parent
                spacing: 5

                Text {
                    text: model ? (modelData.getName() + " (" + modelData.getCredits() + "h)") : ""
                    color: "white"
                    font.bold: true
                    font.pixelSize: 14
                }

                ProgressBar {
                    width: parent.width
                    height: 12
                    value: (modelData.checkAbsence() + modelData.checkLeft()) > 0
                           ? modelData.checkAbsence() / (modelData.checkAbsence() + modelData.checkLeft())
                           : 0

                    background: Rectangle {
                        implicitHeight: 6
                        color: "#3d3d3d"
                        radius: 6
                    }
                }

                Text {
                    text: modelData.checkAbsence() + "/" + (modelData.checkAbsence() + modelData.checkLeft())
                    color: listView.currentIndex === index ? "#00ff00" : "#cccccc"
                    font.pixelSize: 12
                    anchors.right: parent.right
                }
            }

            MouseArea {
                anchors.fill: parent
                onClicked: listView.currentIndex = index
            }
        }
    }

    RoundButton {
        id: roundButton4
        text: "Limpar Tudo"
        width: 120
        height: 40
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 80
        anchors.horizontalCenter: parent.horizontalCenter
        onClicked: {
           popupConfirma.open()
        }
    }

    Grid {
        anchors.bottom: roundButton4.top
        anchors.bottomMargin: 20
        anchors.horizontalCenter: parent.horizontalCenter
        columns: 2
        spacing: 15

        RoundButton {
            id: roundButton
            text: "Adicionar Matéria"
            display: AbstractButton.TextUnderIcon
            icon.source: "1004759.png"
            onClicked: popupAdd.open()
        }

        RoundButton {
            id: roundButton1
            text: "Cadastrar Falta"
            display: AbstractButton.TextUnderIcon
            icon.source: "1004759.png"
            onClicked: {
                if(listView.currentIndex >= 0){
                    var listaAtual = backend.getSubjects()
                    var mySub = listaAtual[listView.currentIndex].getName()
                    backend.addAbsence(mySub)
                } else {
                    popupWarning.open()
                }
            }
        }

        RoundButton {
            id: roundButton3
            text: "Remover Matéria"
            icon.source: "70287.png"
            display: AbstractButton.TextUnderIcon
            onClicked: {
                if(listView.currentIndex >= 0){
                    popupSub.open()
                }
                else{
                    popupWarning.open()
                }
            }
        }

        RoundButton {
            id: roundButton2
            text: "Remover Falta"
            icon.source: "70287.png"
            display: AbstractButton.TextUnderIcon
            onClicked: {
                if(listView.currentIndex >= 0){
                    popupRemoveAbs.open()
                }
                else{
                    popupWarning.open()
                }
            }
        }
    }

    Popup {
        id: popupAdd
        width: 280
        height: 220
        anchors.centerIn: parent
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

        Column {
            anchors.centerIn: parent
            spacing: 12

            Text {
                text: "Nova Matéria"
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
            }

            TextField {
                id: nomeInput
                placeholderText: "Nome da Matéria"
                width: 200
            }

            TextField {
                id: credInput
                placeholderText: "Carga Horária"
                width: 200
                inputMethodHints: Qt.ImhDigitsOnly
            }

            Button {
                text: "Confirmar"
                anchors.horizontalCenter: parent.horizontalCenter
                onClicked: {
                    if(nomeInput.text !== "") {
                        backend.addSubject(nomeInput.text, parseInt(credInput.text))
                        nomeInput.text = ""
                        credInput.text = ""
                        popupAdd.close()
                    }
                }
            }
        }
    }

    Popup {
        id: popupWarning
        width: 220
        height: 100
        anchors.centerIn: parent
        modal: true

        Text {
            anchors.centerIn: parent
            text: "Selecione uma matéria\nna lista primeiro!"
            horizontalAlignment: Text.AlignHCenter
        }
    }

    Popup {
        id: popupConfirma
        width: 220
        height: 100
        anchors.centerIn: parent
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

        Column {
            anchors.centerIn: parent
            spacing: 12

            Text {
                text: "Deseja excluir todas as matérias?"
            }

            Button {
                text: "Confirmar"
                anchors.horizontalCenter: parent.horizontalCenter
                onClicked: {
                    backend.clearAll()
                    listView.model = 0
                    listView.model = backend.getSubjects()
                    popupConfirma.close()
                }
            }
        }
    }

    Popup {
        id: popupSub
        width: 220
        height: 100
        anchors.centerIn: parent
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

        Column {
            anchors.centerIn: parent
            spacing: 12

            Text {
                text: "Deseja excluir a matéria selecionada?"
            }

            Button {
                text: "Confirmar"
                anchors.horizontalCenter: parent.horizontalCenter
                onClicked: {
                    if(listView.currentIndex >= 0)
                    {
                        var key = backend.getSubjects()[listView.currentIndex].getName()
                        backend.removeSubject(key)
                        listView.currentIndex = -1
                        listView.model = 0
                        listView.model = backend.getSubjects()
                        popupSub.close()
                    }
                    else{
                        popupWarning.open()
                    }
                }
            }
        }
    }

    Popup {
        id: popupRemoveAbs
        width: 220
        height: 100
        anchors.centerIn: parent
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

        Column {
            anchors.centerIn: parent
            spacing: 12

            Text {
                text: "Remover falta da matéria selecionada?"
            }

            Button {
                text: "Confirmar"
                anchors.horizontalCenter: parent.horizontalCenter
                onClicked: {
                    if(listView.currentIndex >= 0)
                    {
                        var key = backend.getSubjects()[listView.currentIndex].getName()
                        backend.removeAbsence(key)
                        listView.currentIndex = -1
                        listView.model = 0
                        listView.model = backend.getSubjects()
                        popupRemoveAbs.close()
                    }
                    else{
                        popupWarning.open()
                    }
                }
            }
        }
    }
}
