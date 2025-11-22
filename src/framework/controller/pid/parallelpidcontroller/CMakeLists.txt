project(ParallelPidController)

add_library(${PROJECT_NAME} STATIC)
add_library(Framework::Controller::PID::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_include_directories(${PROJECT_NAME} PUBLIC include)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        Framework::Controller::PID)

target_sources(${PROJECT_NAME}
    PRIVATE
        src/ParallelPIDController.cpp)