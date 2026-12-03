cmake_minimum_required(VERSION 4.3)

# Core code
add_library(Core STATIC
    core/buffer.cpp
    core/array.cpp
    core/arraybuffer.cpp
    core/number.cpp
    core/callback.cpp
)

set_target_properties(Core PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(Core PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_options(Core PRIVATE
    $<IF:$<CXX_COMPILER_ID:MSVC>,
        /O2 /Oi /Gy W4,
        -O3 -flto -Wall -Wextra -Wpedantic
    >
)

# node-addon-api
add_library(Bindings SHARED
    ${CMAKE_JS_SRC}
    bindings/exports.cpp
    bindings/buffer.cpp
    bindings/array.cpp
    bindings/arraybuffer.cpp
    bindings/number.cpp
    bindings/callback.cpp
    bindings/async_worker.cpp
)

execute_process(COMMAND node -p "require('node-addon-api').include"
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
    OUTPUT_VARIABLE NODE_ADDON_API_DIR
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

string(REPLACE "\n" "" NODE_ADDON_API_DIR ${NODE_ADDON_API_DIR})
string(REPLACE "\"" "" NODE_ADDON_API_DIR ${NODE_ADDON_API_DIR})

set_target_properties(Bindings PROPERTIES
    PREFIX ""
    SUFFIX ".node"
)

target_include_directories(Bindings PRIVATE ${CMAKE_JS_INC} ${NODE_ADDON_API_DIR})
target_link_libraries(Bindings PRIVATE Core ${CMAKE_JS_LIB})
target_compile_definitions(Bindings PRIVATE
    NAPI_VERSION=7
    NAPI_DISABLE_CPP_EXCEPTIONS=0
    NODE_GYP_MODULE_NAME=Bindings
)
target_compile_features(Bindings PRIVATE cxx_std_20)

if (MSVC AND CMAKE_JS_NODELIB_DEF AND CMAKE_JS_NODELIB_TARGET)
    execute_process(COMMAND ${CMAKE_AR} /def:${CMAKE_JS_NODELIB_DEF} /out:${CMAKE_JS_NODELIB_TARGET})
endif()