set(PROJ_NAME "clientdata")
set(PROJ_NAMESPACE ${PROJ_NAME})

add_library(${PROJ_NAME} INTERFACE)
add_library(${PROJ_NAMESPACE}::${PROJ_NAME} ALIAS ${PROJ_NAME})

target_include_directories(${PROJ_NAME}
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
)
