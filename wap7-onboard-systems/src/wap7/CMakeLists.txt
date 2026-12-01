qt5_add_resources(wap7_resource_sources ../../res/Wap7.qrc)

add_executable(
    wap7_fs WIN32
    FaultStationMain.cpp
    Wap7Configuration.cpp Wap7Configuration.h
    Wap7Fs.cpp Wap7Fs.h
    Wap7PneumoPanel.cpp Wap7PneumoPanel.h
    Wap7PneumoE70Panel.cpp Wap7PneumoE70Panel.h
    Wap7CubiclePanel.cpp Wap7CubiclePanel.h
    Wap7SpriteSwitch.cpp Wap7SpriteSwitch.h
    Wap7StatusSprite.cpp Wap7StatusSprite.h
    Wap7FsServer.cpp Wap7FsServer.h
    Wap7Needle.cpp Wap7Needle.h
    ${wap7_resource_sources}
)

target_include_directories(wap7_fs PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(wap7_fs common)