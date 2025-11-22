add_subdirectory(framework)

add_executable(${PROJECT_NAME}_bin main.cpp)

target_link_libraries(${PROJECT_NAME}_bin
        PUBLIC
            Framework::Controller::PID
            Framework::Controller::PID::PIDFactory)

