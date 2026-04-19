cmake_minimum_required(VERSION 3.16)
project(SocialNetworkSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Platform-specific optimizations
if(MSVC)
    add_compile_options(/O2 /W3 /EHsc)
else()
    add_compile_options(-O2 -Wall -Wextra -march=native)
endif()

# Collect all source files
file(GLOB_RECURSE SOURCES 
    "src/*.cpp"
)

# Create executable
add_executable(social_network ${SOURCES})

# Include directories
target_include_directories(social_network PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/structures
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils
)

# Create results directory
file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/results)

# Copy data files if they exist in parent
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/../friendships_300000.csv)
    file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/data)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../friendships_300000.csv 
                   ${CMAKE_CURRENT_SOURCE_DIR}/data/friendships_300000.csv COPYONLY)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../users_100000.csv 
                   ${CMAKE_CURRENT_SOURCE_DIR}/data/users_100000.csv COPYONLY)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../test_chain_unions_100000.csv 
                   ${CMAKE_CURRENT_SOURCE_DIR}/data/test_chain_unions_100000.csv COPYONLY)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../test_star_unions_100000.csv 
                   ${CMAKE_CURRENT_SOURCE_DIR}/data/test_star_unions_100000.csv COPYONLY)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../test_connectivity_queries_200000.csv 
                   ${CMAKE_CURRENT_SOURCE_DIR}/data/test_connectivity_queries_200000.csv COPYONLY)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../test_mixed_workload_300000.csv 
                   ${CMAKE_CURRENT_SOURCE_DIR}/data/test_mixed_workload_300000.csv COPYONLY)
endif()
