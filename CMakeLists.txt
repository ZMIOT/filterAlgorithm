cmake_minimum_required(VERSION 3.14)
project(FilterAlgorithms
    VERSION 1.0.0
    LANGUAGES CXX
    DESCRIPTION "A collection of commonly used filter algorithms"
)

# C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 选项
option(BUILD_EXAMPLES "Build example programs" ON)
option(BUILD_TESTS "Build unit tests" OFF)
option(BUILD_SHARED_LIBS "Build shared library instead of static" OFF)

# 库源文件
set(FILTER_SOURCES
    src/filter_base.cpp
    src/kalman.cpp
    src/moving_average.cpp
    src/low_pass.cpp
    src/median_filter.cpp
)

# 创建库
add_library(filter ${FILTER_SOURCES})

# 公开头文件目录
target_include_directories(filter
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

# 编译选项
if(MSVC)
    target_compile_options(filter PRIVATE /W4)
else()
    target_compile_options(filter PRIVATE -Wall -Wextra -Wpedantic)
endif()

# 示例
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# 测试
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# 安装规则
include(GNUInstallDirs)

install(TARGETS filter
    EXPORT FilterTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/filter
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# 导出配置
install(EXPORT FilterTargets
    FILE FilterTargets.cmake
    NAMESPACE Filter::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Filter
)
