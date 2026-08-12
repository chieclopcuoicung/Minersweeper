cmake_minimum_required(VERSION 3.16)

project(Minersweeper VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -O2)
  add_link_options(-rdynamic)
endif()
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Threads REQUIRED)
find_package(OpenSSL REQUIRED)


set(PROJECT_SOURCES
        main.cpp
        View/MVC_MineViewManager.cpp
        View/MVC_MineViewManager.h

        View/Custom/MVC_TitleBar.cpp
        View/Custom/MVC_TitleBar.h
        View/Custom/MVC_AboutDialog.cpp
        View/Custom/MVC_AboutDialog.h

        View/Common/MVC_SelectModePanel.cpp
        View/Common/MVC_SelectModePanel.h
        View/Common/MVC_ResultDialog.cpp
        View/Common/MVC_ResultDialog.h
        View/Common/MVC_CreateRoomDialog.cpp
        View/Common/MVC_CreateRoomDialog.h
        View/Common/MVC_CustomSizeDialog.cpp
        View/Common/MVC_CustomSizeDialog.h
        View/Common/MVC_ConfirmDialog.cpp
        View/Common/MVC_ConfirmDialog.h
        View/Common/UserInfo.h
        View/Common/BestTimeEntry.h
        View/Resource/resources.qrc

        View/Bot/MVC_BattleRaceRoomPanel.cpp
        View/Bot/MVC_BattleRaceRoomPanel.h
        View/Bot/MVC_BattleResultDialog.cpp
        View/Bot/MVC_BattleResultDialog.h

        View/Offline/MVC_CellButton.h
        View/Offline/MVC_MineBoardGame.cpp
        View/Offline/MVC_MineBoardGame.h
        View/Offline/MVC_SidePanel.cpp
        View/Offline/MVC_SidePanel.h
        View/Offline/MVC_BestTimesDialog.cpp
        View/Offline/MVC_BestTimesDialog.h
        View/Offline/MVC_BoardGameContainer.cpp
        View/Offline/MVC_BoardGameContainer.h
        View/Offline/MVC_OfflineSelectPanel.cpp
        View/Offline/MVC_OfflineSelectPanel.h

        Controller/MCC_MineController.h
        Controller/MCC_MineController.cpp

        Model/APIC_MineModel.h
        Model/MMC_MineModel.h
        Model/MMC_MineModel.cpp
        Model/MMC_BestTimesStorage.h
        Model/MMC_BestTimesStorage.cpp
        Model/MMC_MineSetting.h
        Model/MMC_MineSetting.cpp
        Model/enc/HmacUtils.h
        Model/enc/HmacUtils.cpp
        
        Model/MMC_MineBoard.h
        Model/MMC_MineBoard.cpp
        Model/MMC_BattleRaceBot.h
        Model/MMC_BattleRaceBot.cpp
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Minersweeper
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET Minersweeper APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt_add_executable.html#target-creation
else()
    if(ANDROID)
        add_library(Minersweeper SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(Minersweeper
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(Minersweeper PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Threads::Threads OpenSSL::Crypto)

target_precompile_headers(Minersweeper PRIVATE
    "${CMAKE_SOURCE_DIR}/Common/pch.h"
)

target_include_directories(Minersweeper PRIVATE
    ${CMAKE_SOURCE_DIR}/View
    ${CMAKE_SOURCE_DIR}/View/Common
    ${CMAKE_SOURCE_DIR}/View/Custom
    ${CMAKE_SOURCE_DIR}/View/Offline
    ${CMAKE_SOURCE_DIR}/View/Bot
    ${CMAKE_SOURCE_DIR}/Controller
    ${CMAKE_SOURCE_DIR}/Model
    ${CMAKE_SOURCE_DIR}/Model/enc
    ${CMAKE_SOURCE_DIR}/Common
    ${CMAKE_SOURCE_DIR}/3rdparty/json/single_include
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Minersweeper)
endif()
set_target_properties(Minersweeper PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Minersweeper
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Minersweeper)
endif()

