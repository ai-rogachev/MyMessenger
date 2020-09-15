cmake_minimum_required(VERSION 3.2)

project(MyMessengerClient VERSION 0.1.0)

set(INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include)
set(SRC_DIR ${PROJECT_SOURCE_DIR}/source)

set(EXTERN_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../extern/)
set(COMMON_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../include)
set(COMMON_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../source)

file(GLOB HEADER_FILES 
	${INCLUDE_DIR}/*.h
	${COMMON_INCLUDE_DIR}/*.h
	${COMMON_INCLUDE_DIR}/log/*.h
	)
			
file(GLOB SRC_FILES 
	${COMMON_SRC_DIR}/*.cpp
	${COMMON_SRC_DIR}/log/*.cpp
	${SRC_DIR}/*.cpp 
	)
	
IF (WIN32)
	add_compile_definitions(WIN)
ENDIF()

add_executable(MessengerClient ${HEADER_FILES} ${SRC_FILES})

set_target_properties(MessengerClient PROPERTIES
  CXX_STANDARD 14
  CXX_STANDARD_REQUIRED ON 
  INCLUDE_DIRECTORIES "${INCLUDE_DIR};${COMMON_INCLUDE_DIR};${EXTERN_INCLUDE_DIR};${COMMON_INCLUDE_DIR}/log"
)

if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
	set_target_properties(MessengerClient PROPERTIES COMPILE_OPTIONS -W3)
else()
	set_target_properties(MessengerClient PROPERTIES COMPILE_OPTIONS -Wpedantic -Wall -Wextra)
endif()
			
install(TARGETS MessengerClient RUNTIME DESTINATION bin)

set(CPACK_GENERATOR DEB)

set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")

set(CPACK_PACKAGE_CONTACT real.garik@gmail.com)

include (CPack)



