find_package(Qt6 COMPONENTS QuickTest Test REQUIRED)

add_subdirectory(ut_openweatherapi)
add_subdirectory(ut_placesmodel)
add_subdirectory(ut_weathermodel)
add_subdirectory(ut_weathersettings)

# Runs the application with the steps of steps/glacier-weather.steps and saves the pictures in build/screenshots.
# ui_steps_data stores the places and a forecast in a home of its own; a proxy that refuses every connection keeps
# the app from asking the weather server.
add_executable(ui_steps_data steps/ui_steps_data.cpp)
target_include_directories(ui_steps_data PRIVATE ${CMAKE_SOURCE_DIR}/lib)
target_link_libraries(ui_steps_data glacierweather)

set(UI_STEPS_HOME "XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/ui_steps_home/config"
	"XDG_DATA_HOME=${CMAKE_CURRENT_BINARY_DIR}/ui_steps_home/data")
add_test(NAME ui_steps_data COMMAND ui_steps_data)
set_tests_properties(ui_steps_data PROPERTIES
	FIXTURES_SETUP ui_steps_home
	ENVIRONMENT "${UI_STEPS_HOME}")

set(UI_STEPS_ENVIRONMENT
	http_proxy=http://127.0.0.1:1
	https_proxy=http://127.0.0.1:1
	QT_QPA_PLATFORM=offscreen
	GLACIER_TEST_STEPS=${CMAKE_CURRENT_SOURCE_DIR}/steps/glacier-weather.steps
	GLACIER_TEST_DIR=${CMAKE_BINARY_DIR}/screenshots)
add_test(NAME ui_steps COMMAND glacier-weather)
set_tests_properties(ui_steps PROPERTIES
	FIXTURES_REQUIRED ui_steps_home
	TIMEOUT 120
	ENVIRONMENT "${UI_STEPS_HOME};${UI_STEPS_ENVIRONMENT}")
