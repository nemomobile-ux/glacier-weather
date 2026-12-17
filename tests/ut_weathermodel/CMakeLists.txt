add_executable(ut_weathermodel ut_weathermodel.cpp ${CMAKE_SOURCE_DIR}/src/weathermodel.cpp)
target_include_directories(ut_weathermodel PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/lib)
target_link_libraries(ut_weathermodel glacierweather Qt6::Network Qt6::Positioning Qt6::Qml Qt6::Test)
add_test(NAME ut_weathermodel COMMAND ut_weathermodel)
