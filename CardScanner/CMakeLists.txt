cmake_minimum_required(VERSION 3.16)
project(CardScanner LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

# Qt6
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Multimedia
    MultimediaWidgets
)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(SOURCES
    main.cpp
    source/presentation/CardScanner.cpp
    source/presentation/CardScanner.h
    source/presentation/CardScanner.ui
    source/presentation/CardScanner.qrc
    source/presentation/CameraWidget.cpp
    source/presentation/CameraWidget.h
    source/application/CameraService.cpp
    source/application/CameraService.h
    source/infrastructure/QtCameraProvider.cpp
    source/infrastructure/QtCameraProvider.h
    source/infrastructure/QtCameraPreviewSource.cpp
    source/infrastructure/QtCameraPreviewSource.h
    source/infrastructure/NullGimbalController.h
    source/infrastructure/NullZoomController.h
    source/core/ICameraProvider.h
    source/core/ICameraPreviewSource.h
    source/core/IGimbalController.h
    source/core/IZoomController.h
)

qt_add_executable(CardScanner ${SOURCES})

target_include_directories(CardScanner PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/source/presentation
    ${CMAKE_CURRENT_SOURCE_DIR}/source/core
    ${CMAKE_CURRENT_SOURCE_DIR}/source/application
    ${CMAKE_CURRENT_SOURCE_DIR}/source/infrastructure
)

target_link_libraries(CardScanner PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Multimedia
    Qt6::MultimediaWidgets
)

# Deploy Qt DLLs next to the executable so it runs without Qt in PATH
get_filename_component(_qt_cmake_dir "${Qt6Core_DIR}" DIRECTORY)
get_filename_component(_qt_lib_dir "${_qt_cmake_dir}" DIRECTORY)
get_filename_component(_qt_root "${_qt_lib_dir}" DIRECTORY)
set(_qt_bin_dir "${_qt_root}/bin")
find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")
if(WINDEPLOYQT_EXECUTABLE)
    message(STATUS "Qt deployment: windeployqt will run after each build (found: ${WINDEPLOYQT_EXECUTABLE})")
    add_custom_command(TARGET CardScanner POST_BUILD
        COMMAND "${WINDEPLOYQT_EXECUTABLE}" "$<TARGET_FILE_DIR:CardScanner>" --no-translations
        COMMENT "Copying Qt DLLs and plugins to output directory"
    )
    # Run deployment as part of the default build (after CardScanner), so DLLs are always present.
    add_custom_target(deploy_qt ALL
        COMMAND "${WINDEPLOYQT_EXECUTABLE}" "$<TARGET_FILE_DIR:CardScanner>" --no-translations
        COMMENT "Deploy Qt DLLs next to CardScanner.exe"
    )
    add_dependencies(deploy_qt CardScanner)
else()
    message(WARNING "windeployqt not found in ${_qt_bin_dir}. Run windeployqt on the exe directory manually to fix missing Qt DLL errors.")
endif()
