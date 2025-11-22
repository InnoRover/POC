cmake_minimum_required(VERSION 3.28)

project(test)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(src)

find_package(Doxygen REQUIRED)

# Path to Doxyfile template
set(DOXYFILE_IN  "${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in")
# Output location inside docs/
set(DOXYFILE_OUT "${CMAKE_CURRENT_SOURCE_DIR}/docs/Doxyfile")

set(DOXYGEN_OUTPUT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/docs")

configure_file(${DOXYFILE_IN} ${DOXYFILE_OUT} @ONLY)

add_custom_target(docs
        COMMAND ${DOXYGEN_EXECUTABLE} ${DOXYFILE_OUT}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Generating API documentation with Doxygen..."
        VERBATIM
)