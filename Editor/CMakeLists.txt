add_executable(Editor main.cpp)

target_link_libraries(Editor PRIVATE
        Sabaka::Renderer
        Sabaka::CompileOptions
)