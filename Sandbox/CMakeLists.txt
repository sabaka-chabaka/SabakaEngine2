add_executable(Sandbox main.cpp)

target_link_libraries(Sandbox PRIVATE
        Sabaka::Renderer
        Sabaka::CompileOptions
)

add_custom_target(SabakaCopyAssets ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        ${CMAKE_SOURCE_DIR}/Assets
        $<TARGET_FILE_DIR:Sandbox>/Assets
        COMMENT "Copying assets next to the executable"
)
add_dependencies(Sandbox SabakaCopyAssets)

install(TARGETS Sandbox RUNTIME DESTINATION .)
install(DIRECTORY ${CMAKE_SOURCE_DIR}/Assets DESTINATION .)