INCLUDE_DIRECTORIES(.)

if (CMAKE_COMPILER_IS_GNUCXX)
	SET(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/gameworld)
endif(CMAKE_COMPILER_IS_GNUCXX)

group_by_dir(${PROJECT_SOURCE_DIR} ${COMMON_FILES})
group_by_dir(${PROJECT_SOURCE_DIR} ${SRC_GAMEWORLD})

ADD_EXECUTABLE(EXEgameworld_${ARPG_BUILD_TYPE} ${COMMON_FILES} ${SRC_GAMEWORLD})
target_include_directories(EXEgameworld_${ARPG_BUILD_TYPE} PUBLIC gameworld gameworld/gameworld ${PROTOBUF_INCLUDE})
TARGET_LINK_LIBRARIES(EXEgameworld_${ARPG_BUILD_TYPE} ${LINK_LIB_COMMON})

add_precompiled_header(EXEgameworld_${ARPG_BUILD_TYPE} stdafx.h FORCEINCLUDE SOURCE_CXX ${PROJECT_SOURCE_DIR}/gameworld/stdafx.cpp)

# PRE_BUILD COMMAND FOR MSVC
if(MSVC)
	add_custom_command(TARGET EXEgameworld_${ARPG_BUILD_TYPE}
		PRE_BUILD
		COMMAND echo [PRE_BUILD] Update compileversion for gameworld
		COMMAND copy /B compileversion.cpp +,, > nul
		COMMENT "Update compileversion"
		WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/gameworld
	)
endif(MSVC)