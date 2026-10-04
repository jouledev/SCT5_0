set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64) # Change to 'arm' if 32-bit

# Define target paths
set(CMAKE_SYSROOT $ENV{HOME}/rpi-sysroot)
set(CMAKE_C_COMPILER aarch64-linux-gnu-gcc)
set(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++)

# Explicitly tell CMake where packages (like Qt6) are inside the sysroot
#set(CMAKE_PREFIX_PATH 
#    "${CMAKE_SYSROOT}/usr/lib/aarch64-linux-gnu/cmake"
#    "${CMAKE_SYSROOT}/usr"
#)

# Force CMake to find native build tools on host Ubuntu
set(QT_HOST_PATH "/usr")
set(Qt6HostInfo_DIR "/usr/lib/x86_64-linux-gnu/cmake/Qt6HostInfo")

# Tell CMake where target libraries and host tools reside
set(CMAKE_FIND_ROOT_PATH ${CMAKE_SYSROOT})

# Direct path to Qt6 target cmake configurations (Adjust 'aarch64-linux-gnu' if 32-bit)
# Target sysroot search configuration
set(Qt6_DIR "${CMAKE_SYSROOT}/usr/lib/aarch64-linux-gnu/cmake/Qt6")
set(Qt6CoreTools_DIR "/usr/lib/x86_64-linux-gnu/cmake/Qt6CoreTools")

# Search behaviors
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)   # Host tools (Ubuntu x86_64) (e.g., native moc, rcc)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)    # Target ARM libraries
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)    # Target ARM headers
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE BOTH)    # Search both host tools and target configs
