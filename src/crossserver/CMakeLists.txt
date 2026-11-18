INCLUDE_DIRECTORIES(.)

if (CMAKE_COMPILER_IS_GNUCXX)
  SET(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/crossserver)
endif(CMAKE_COMPILER_IS_GNUCXX)

group_by_dir(${PROJECT_SOURCE_DIR} ${COMMON_FILES})
group_by_dir(${PROJECT_SOURCE_DIR} ${SRC_CROSSSERVER})

ADD_EXECUTABLE(EXEcrossserver_${ARPG_BUILD_TYPE} ${COMMON_FILES} ${SRC_CROSSSERVER})
target_include_directories(EXEcrossserver_${ARPG_BUILD_TYPE} PUBLIC crossserver crossserver/crossserver)
TARGET_LINK_LIBRARIES(EXEcrossserver_${ARPG_BUILD_TYPE} ${LINK_LIB_COMMON})
add_precompiled_header(EXEcrossserver_${ARPG_BUILD_TYPE} stdafx.h FORCEINCLUDE SOURCE_CXX ${PROJECT_SOURCE_DIR}/crossserver/stdafx.cpp)