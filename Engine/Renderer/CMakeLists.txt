add_library(SabakaRenderer STATIC
        src/Device.cpp
        src/Buffer.cpp
        src/Shader.cpp
        src/Camera.cpp
        src/Mesh.cpp
        src/FlyCameraController.cpp
        src/Texture2D.cpp
        src/Sampler.cpp
)
add_library(Sabaka::Renderer ALIAS SabakaRenderer)

target_include_directories(SabakaRenderer PUBLIC include)

target_link_libraries(SabakaRenderer
        PUBLIC
        Sabaka::Core
        d3d11 dxgi d3dcompiler dxguid
        PRIVATE
        Sabaka::CompileOptions
        SabakaStb
)