# cmake_minimum_required(VERSION 3.16)
# project(SCT5_0 LANGUAGES CXX)

# set(CMAKE_CXX_STANDARD 17)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)

# set(CMAKE_AUTOUIC ON)
# set(CMAKE_AUTOMOC ON)
# set(CMAKE_AUTORCC ON)

# set(QT_HOST_PATH "$ENV{HOME}/Qt") 

# find_package(Qt6 COMPONENTS Widgets REQUIRED)

# add_executable(SCT5_0
#     main.cpp
#     settingsform.h
#     settingsform.cpp
#     settingsform.ui
# )
# target_link_libraries(SCT5_0 PRIVATE Qt6::Widgets)



cmake_minimum_required(VERSION 3.16)
project(SCT5_0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

# --- OVERRIDE SYSROOT TARGETS TO USE HOST-NATIVE TOOLS ---
# Replace the paths below with the actual paths returned by `which uic` / `which moc` on your host
set_property(TARGET Qt6::uic PROPERTY IMPORTED_LOCATION /usr/lib/qt6/libexec/uic)
set_property(TARGET Qt6::moc PROPERTY IMPORTED_LOCATION /usr/lib/qt6/libexec/moc)
set_property(TARGET Qt6::rcc PROPERTY IMPORTED_LOCATION /usr/lib/qt6/libexec/rcc)
# ----------------------------------------------------------

add_executable(SCT5_0
    utils.h
    utils.cpp
    ui.h
    ui.cpp
    main.cpp
    baseDialog.h
    baseDialog.cpp
    settingsform.h
    settingsform.cpp
    settingsform.ui
)
target_link_libraries(SCT5_0 PRIVATE Qt6::Widgets)