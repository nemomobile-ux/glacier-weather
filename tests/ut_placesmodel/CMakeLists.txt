# A position plugin whose source fails at startUpdates(): createDefaultSource() returns it in the test
add_library(failingpositionsource MODULE failingpositionsource.cpp)
target_link_libraries(failingpositionsource Qt6::Positioning)
set_target_properties(failingpositionsource PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/position)

add_executable(ut_placesmodel ut_placesmodel.cpp ${CMAKE_SOURCE_DIR}/src/placesmodel.cpp)
target_include_directories(ut_placesmodel PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/lib)
target_compile_definitions(ut_placesmodel PRIVATE PLUGIN_DIR="${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(ut_placesmodel glacierweather Qt6::Network Qt6::Positioning Qt6::Test)
add_dependencies(ut_placesmodel failingpositionsource)
add_test(NAME ut_placesmodel COMMAND ut_placesmodel)
