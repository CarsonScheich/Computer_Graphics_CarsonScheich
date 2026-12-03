include_directories(${CMAKE_SOURCE_DIR}/src)

add_library(opengl_common STATIC GLWindow.cpp GLSL.cpp)
target_link_libraries(opengl_common PUBLIC GLEW::GLEW glfw glm::glm)

if(APPLE)
    target_link_libraries(opengl_common PRIVATE
        "-framework OpenGL"
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
    )
else()
    target_link_libraries(opengl_common PRIVATE OpenGL::GL)
endif()

add_executable(glfwExample glfwExample.cpp)
target_link_libraries(glfwExample PRIVATE opengl_common renderlib)

add_executable(glfwmain glfwmain.cpp)
target_link_libraries(glfwmain PRIVATE opengl_common renderlib)

add_executable(textmap texture_map.cpp textureLoader.cpp)
target_link_libraries(textmap PRIVATE opengl_common renderlib)

add_executable(world world.cpp textureLoader.cpp)
target_link_libraries(world PRIVATE opengl_common renderlib)

add_executable(MarioCastle MarioCastle.cpp textureLoader.cpp)
target_link_libraries(MarioCastle PRIVATE opengl_common renderlib)