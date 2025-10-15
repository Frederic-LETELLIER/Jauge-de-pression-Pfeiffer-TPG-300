# Inclure les modules Core et Gui
QT          += core
QT          += gui
QT          += widgets #permet de faire un include <widgets>
QT          += serialport #permet de faire un include <serialport> RS232

# version de QT 6.7.3

# Nom de l executable : TPG300_2024.exe
TARGET = "TPG300_2024"

TEMPLATE = app

#qmake option
CONFIG += release
CONFIG += qt
CONFIG += thread
CONFIG -= debug

MOC_DIR      = moc
OBJECTS_DIR  = obj
DESTDIR      = release
UI_DIR       = ui

#FORMS       = tpg300.ui fenetre_parametres.ui fenetre_rs232.ui
FORMS       = *.ui

#HEADERS     = tpg300.h fenetre_parametres.h fenetre_rs232.h threadtpg300.h
HEADERS     += *.h

#SOURCES     = main.cpp tpg300.cpp fenetre_parametres.cpp fenetre_rs232.cpp threadtpg300.cpp send_receive.cpp fonctions_dialogues.cpp
SOURCES     += *.cpp



