set(APP_NAME ARoller)

add_executable(${APP_NAME}
    Main.cpp)

target_include_directories(${APP_NAME}
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${APP_NAME}
    PRIVATE 
        hidapi::hidapi 
        ASYS::String
        ASYS::Methods
)

add_subdirectory(Application)
add_subdirectory(General)
add_subdirectory(Controllers)
