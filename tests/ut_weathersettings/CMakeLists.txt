# The module in imports replaces the settings file
add_executable(ut_weathersettings main.cpp)
target_compile_definitions(ut_weathersettings PRIVATE QUICK_TEST_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(ut_weathersettings Qt6::QuickTest)
add_test(NAME ut_weathersettings COMMAND ut_weathersettings)
set_tests_properties(ut_weathersettings PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QML_IMPORT_PATH=${CMAKE_CURRENT_SOURCE_DIR}/imports")
