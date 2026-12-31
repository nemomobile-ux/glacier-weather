add_executable(ut_openweatherapi ut_openweatherapi.cpp)
target_include_directories(ut_openweatherapi PRIVATE ${CMAKE_SOURCE_DIR}/lib)
target_link_libraries(ut_openweatherapi glacierweather Qt6::Network Qt6::Positioning Qt6::Test)
add_test(NAME ut_openweatherapi COMMAND ut_openweatherapi)
