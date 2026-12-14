cmake_minimum_required(VERSION 3.16)
project(DeployDemo VERSION 1.0.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Qt6 6.12 REQUIRED COMPONENTS Widgets Sql Network Svg)
qt_standard_project_setup()
qt_add_executable(DeployDemo
    main.cpp
    mainwindow.cpp
    mainwindow.h
    postgresstartup.h
    aboutdialog.ui
)
target_link_libraries(DeployDemo PRIVATE Qt6::Widgets Qt6::Sql Qt6::Network Qt6::Svg)
qt_add_resources(DeployDemo "app_files" PREFIX "/" FILES icons/app.svg text/about.txt)
if(MSVC)
    target_compile_options(DeployDemo PRIVATE /utf-8)
endif()
install(TARGETS DeployDemo RUNTIME DESTINATION bin)
set_target_properties(DeployDemo PROPERTIES WIN32_EXECUTABLE ON)
set(CPACK_GENERATOR ZIP)
include(CPack)
qt_generate_deploy_app_script(
    TARGET DeployDemo
    OUTPUT_SCRIPT deploy_script
    INCLUDE_PLUGINS qsqlpsql
    EXCLUDE_PLUGINS qsqlite qsqlibase qsqlmimer qsqloci qsqlodbc
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
