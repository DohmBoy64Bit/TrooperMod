cmake_minimum_required(VERSION 3.15)
project(TrooperMod VERSION 1.0 LANGUAGES CXX)

# Set C++ standard to C++20 (Dumper-7 output requires at least C++17 or C++20)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create a shared library (DLL)
add_library(TrooperMod SHARED
    Main.cpp
    ../SDK/CppSDK/SDK/Basic.cpp
    ../SDK/CppSDK/SDK/CoreUObject_functions.cpp
    ../SDK/CppSDK/SDK/Engine_functions.cpp
)

# Set include directories if needed
target_include_directories(TrooperMod PRIVATE ../SDK/CppSDK)

# Add Windows specifics
if(WIN32)
    target_compile_definitions(TrooperMod PRIVATE _WINDOWS _USRDLL TROOPERMOD_EXPORTS)
    # Statically link the CRT to avoid missing DLL nightmares
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    # Suppress Dumper-7 specific enumerator out of range warnings
    target_compile_options(TrooperMod PRIVATE /wd4369)
endif()
