add_executable(Sandbox main.cpp)

target_compile_definitions(Sandbox PRIVATE
        SABAKA_SHADER_DIR="${CMAKE_SOURCE_DIR}/Assets/Shaders"
        SABAKA_TEXTURE_DIR="${CMAKE_SOURCE_DIR}/Assets/Textures"
)

target_link_libraries(Sandbox PRIVATE
        Sabaka::Renderer
        Sabaka::CompileOptions
)