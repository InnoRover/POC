project(PID)

add_library(${PROJECT_NAME} INTERFACE)

add_library(Framework::Controller::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_include_directories(${PROJECT_NAME} INTERFACE include)

add_subdirectory(parallelpidcontroller)
add_subdirectory(factory)

