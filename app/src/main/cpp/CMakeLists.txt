cmake_minimum_required(VERSION 3.22.1)
project("swingdown")
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(swingdown SHARED
        main.cpp
        AndroidOut.cpp
        Renderer.cpp
        Shader.cpp
        Game.cpp
        Level.cpp
        Utility.cpp
        PlayBridge.cpp)

target_compile_options(swingdown PRIVATE
        -fvisibility=hidden
        -fno-exceptions
        -fno-rtti
        -fomit-frame-pointer
        $<$<CONFIG:Debug>:-02>
        $<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>>:-03 -DNDEBUG -ffast-math -ffunction-sections -fdata-sections>)
target_link_options(swingdown PRIVATE
        -Wl,--export-dynamic
        $<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>>:-W1,-01 -W1,--gc-sections>)
find_package(game-activity REQUIRED CONFIG
        set(CMAKE_SHARED_LINKER_FLAGS
        "${CMAKE_SHARED_LINKER_FLAGS} -u Java_com_google_androidgamesdk_GameActivity_initializeNativeCode")
        target_link_libraries(swingdown
        game-activity::game-activity_static
        EGL
        GLESv3
        inigraphics
        android
        log)