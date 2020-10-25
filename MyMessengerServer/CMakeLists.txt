cmake_minimum_required(VERSION 3.2)

project(MyMessengerSrv VERSION 0.1.0)

set(INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include)
set(SRC_DIR ${PROJECT_SOURCE_DIR}/source)

set(EXTERN_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../extern/)
set(COMMON_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../include)
set(COMMON_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../source)

set(VD_SRC "${VisualDesigner_SOURCE_DIR}/src/visualdesigner")

file (GLOB LOG_SOURCES
	${COMMON_INCLUDE_DIR}/log/*.h
	${COMMON_SRC_DIR}/log/*.cpp
	)
	
file (GLOB SETTINGS_SOURCES
	${COMMON_INCLUDE_DIR}/setting/*.h
	${COMMON_SRC_DIR}/setting/*.cpp
	)
	
file (GLOB COMMANDS_SOURCES
	${COMMON_INCLUDE_DIR}/commands/*.h
	${COMMON_SRC_DIR}/commands/*.cpp
	)

file (GLOB COMMON_SOURCES
	${COMMON_INCLUDE_DIR}/*.h	
	${COMMON_SRC_DIR}/*.cpp
	)

file(GLOB SERVER_SOURCECS 
	${INCLUDE_DIR}/*.h
	${INCLUDE_DIR}/setting/*.h
	${SRC_DIR}/*.cpp 
	${SRC_DIR}/setting/*.cpp
	)
		
source_group("log" FILES ${LOG_SOURCES})
source_group("settings" FILES ${SETTINGS_SOURCES})
source_group("commands" FILES ${COMMANDS_SOURCES})
source_group("common" FILES ${COMMON_SOURCES})
source_group("server" FILES ${SERVER_SOURCECS})
	
IF (WIN32)
	add_compile_definitions(WIN)
ENDIF()

add_executable(MessengerServer ${LOG_SOURCES} 
                               ${SETTINGS_SOURCES}
                               ${COMMANDS_SOURCES}
                               ${COMMON_SOURCES} 
                               ${SERVER_SOURCECS})

set_target_properties(MessengerServer PROPERTIES
  CXX_STANDARD 14
  CXX_STANDARD_REQUIRED ON 
  INCLUDE_DIRECTORIES "${INCLUDE_DIR};${COMMON_INCLUDE_DIR};${EXTERN_INCLUDE_DIR};${EXTERN_INCLUDE_DIR}/rapidjson/include;${COMMON_INCLUDE_DIR}/log;${COMMON_INCLUDE_DIR}/setting;${COMMON_INCLUDE_DIR}/commands"
)

if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
	set_target_properties(MessengerServer PROPERTIES COMPILE_OPTIONS -W3)
else()
	set_target_properties(MessengerServer PROPERTIES COMPILE_OPTIONS -Wpedantic -Wall -Wextra)
endif()
			
install(TARGETS MessengerServer RUNTIME DESTINATION bin)

set(CPACK_GENERATOR DEB)

set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")

set(CPACK_PACKAGE_CONTACT real.garik@gmail.com)

include (CPack)
