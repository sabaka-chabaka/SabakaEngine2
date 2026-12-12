add_library(SabakaCore STATIC
        src/Log.cpp
        src/Window.cpp
        src/Timer.cpp
        src/Input.cpp
        src/Paths.cpp
)
add_library(Sabaka::Core ALIAS SabakaCore)

target_include_directories(SabakaCore PUBLIC include)

target_link_libraries(SabakaCore
        PUBLIC  spdlog::spdlog
        PRIVATE Sabaka::CompileOptions
)