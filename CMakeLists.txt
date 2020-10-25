cmake_minimum_required(VERSION 3.2)

project(MyMessenger VERSION 0.1.0)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

add_subdirectory(MyMessengerServer)
add_subdirectory(MyMessengerClient)

# Turn on CMake testing capabilities
# enable_testing()
