file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    source/*.cpp
)

file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
    include/*.h
)

file(GLOB IMGUI_SOURCES CONFIGURE_DEPENDS
    IMGUI/*.cpp
    IMGUI/backends/*.cpp
)

file(GLOB IMGUI_HEADERS CONFIGURE_DEPENDS
    IMGUI/*.h
    IMGUI/backends/*.h
)

add_executable(bowCoreTest
    ${SOURCES}
    ${HEADERS}
    ${IMGUI_SOURCES}
    ${IMGUI_HEADERS}
)

add_custom_command(TARGET bowCoreTest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/RawData
            $<TARGET_FILE_DIR:bowCoreTest>/RawData
)

set_engine_defaults(bowCoreTest)

target_include_directories(bowCoreTest PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/IMGUI
    ${CMAKE_CURRENT_SOURCE_DIR}/IMGUI/backends
    ${CMAKE_CURRENT_SOURCE_DIR}/bowDx11API/include
)

target_link_libraries(bowCoreTest PRIVATE
    bowCore
    bowDx11API
    d3d11
    dxgi
    user32
)

add_dependencies(bowCoreTest bowDx11API)