set(PROJ_NAME "client")
set(PROJ_NAMESPACE ${PROJ_NAME})

# Project Source
set(PROJ_SOURCE
	src/client.cpp
)

set(PROJ_HEADERS
)

set(PROJ_PUBLIC_HEADERS
	include/client.h
)

add_library(${PROJ_NAME} STATIC ${PROJ_SOURCE} ${PROJ_HEADERS} ${PROJ_PUBLIC_HEADERS})
add_library(${PROJ_NAMESPACE}::${PROJ_NAME} ALIAS ${PROJ_NAME})

target_include_directories(${PROJ_NAME}
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
		$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(${PROJ_NAME}
	PUBLIC
		Sockpp::sockpp-static
		clientstate
		clientdata
		user
	PRIVATE
		logger
		tools
		server
		mud
)

# Install
install(TARGETS ${PROJ_NAME}
    EXPORT ${PROJ_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
	PUBLIC_HEADER
)

