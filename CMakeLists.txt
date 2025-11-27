cmake_minimum_required(VERSION 3.12)
project(DocumentSimilarityDetector)

# Set C++ standard to C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler-specific options
if(MSVC)
    # Enable parallel compilation for MSVC
    add_compile_options(/MP)
else()
    # Enable optimizations and warnings for GCC/Clang
    add_compile_options(-O3 -Wall -Wextra)
endif()

# Add executable
add_executable(document_similarity_detector
    main.cpp
    Tokenizer.cpp
    SimilarityEngine.cpp
    ThreadPool.cpp
)

# Link filesystem library if needed (for some compilers)
if(NOT MSVC)
    target_link_libraries(document_similarity_detector stdc++fs)
endif()

# Include current directory for headers
target_include_directories(document_similarity_detector PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})