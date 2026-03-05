cmake_minimum_required(VERSION 3.16)

project(ControleDeFaltas VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.8)

# 1. Adicione todos os seus arquivos .cpp aqui também para garantir a compilação nativa
qt_add_executable(appControleDeFaltas
    main.cpp
    absencecontrol.cpp
    subject.cpp
)

qt_add_qml_module(appControleDeFaltas
    URI ControleDeFaltas  # Use este nome no seu "import" do QML
    VERSION 1.0
    QML_FILES
        Main.qml
    RESOURCES
        1004759.png
        70287.png
    SOURCES
        absencecontrol.h absencecontrol.cpp
        subject.h subject.cpp
)
set_target_properties(appControleDeFaltas PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appControleDeFaltas
    PRIVATE Qt6::Quick
)

include(GNUInstallDirs)
install(TARGETS appControleDeFaltas
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
