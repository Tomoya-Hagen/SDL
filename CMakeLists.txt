cmake_minimum_required(VERSION 3.10)
set(CMAKE_VERBOSE_MAKEFILE TRUE)
set(CMAKE_FIND_DEBUG_MODE TRUE)

project(sdl_experiments LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3_ttf REQUIRED)
set(SDLTTF_VENDORED ON)
# add_compile_options(-std c2x)
# set_property(TARGET app PROPERTY C_STANDARD 23)

file(GLOB_RECURSE src src/*.cpp src/*.c src/*.h)
file(GLOB_RECURSE data res/*)

add_executable(${PROJECT_NAME} ${src} ${data})
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_SOURCE_DIR}/inc)
target_link_directories(${PROJECT_NAME} PUBLIC ${CMAKE_SOURCE_DIR}/lib)

find_package(SDL3 3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3-shared)
find_package(SDL3_net 3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3_net-shared)

target_include_directories(${PROJECT_NAME} PUBLIC
	${SDL3_INCLUDE_DIRECTORIES}
	${SDL3_NET_INCLUDE_DIRECTORIES}
    ${SDL3_TTF_INCLUDE_DIRECTORIES}
)

target_link_libraries(${PROJECT_NAME} PUBLIC
	SDL3::SDL3
	SDL3_net::SDL3_net
    SDL3_ttf::SDL3_ttf
)

if(WIN32)
	target_link_libraries(${PROJECT_NAME} PUBLIC regex)
endif()

# add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
# 	COMMAND ${CMAKE_COMMAND} -P ${CMAKE_SOURCE_DIR}/CopyLibs.cmake
# )

if(WIN32)
	file(GLOB_RECURSE libs lib/*.dll)
else()
	file(GLOB_RECURSE libs lib/*.so)
endif()
foreach(lib ${libs})
    message("copy:${lib}")
    GET_FILENAME_COMPONENT(DIR ${lib} PATH)
    GET_FILENAME_COMPONENT(DST ${lib} NAME)
    configure_file(${DIR}/${DST} ${DST} COPYONLY)
endforeach()

foreach(d ${data})
    message("copy:${d}")
    GET_FILENAME_COMPONENT(DIR ${d} PATH)
    GET_FILENAME_COMPONENT(DST ${d} NAME)
    configure_file(${DIR}/${DST} res/${DST} COPYONLY)
endforeach()

if(WIN32)
	set(WINDOWS_APP_NAME ${PROJECT_NAME})
endif()

set(CPACK_PACKAGE_NAME ${PROJECT_NAME})
set(CPACK_PACKAGE_VERSION "2.0.0")

# we don't want to split our program up into several things
set(CPACK_MONOLITHIC_INSTALL 1)
