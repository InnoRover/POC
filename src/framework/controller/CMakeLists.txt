project(Controller)

add_library(${PROJECT_NAME} INTERFACE)
add_library(Framework::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_include_directories(${PROJECT_NAME} INTERFACE include)

add_subdirectory(pid)