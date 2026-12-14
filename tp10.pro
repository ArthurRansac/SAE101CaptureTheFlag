TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        affichage.cpp \
        jeu.cpp \
        labyrinthe.cpp \
        main.cpp \
        menu_principal.cpp \
        predicat.cpp \
        scores.cpp

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic

HEADERS += \
    affichage.h \
    constantes.h \
    jeu.h \
    labyrinthe.h \
    menu_principal.h \
    predicat.h \
    scores.h \
    type.h