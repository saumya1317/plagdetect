@echo off
echo Building Document Similarity Detector...
cl /std:c++17 /EHsc /O2 /Fe:document_similarity_detector.exe main.cpp Tokenizer.cpp SimilarityEngine.cpp ThreadPool.cpp
if %ERRORLEVEL% EQU 0 (
    echo Build successful!
    echo Run with: document_similarity_detector.exe [directory_path]
) else (
    echo Build failed!
)