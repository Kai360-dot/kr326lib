# Require Cmake 3.15 or newer and use behavior of versions up to 4.1
cmake_minimum_required(VERSION 3.15...4.1)
project(kr326 LANGUAGES CXX)

# C++ Standard Requirements
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Disable compiler extensions for portability
set(CMAKE_CXX_EXTENSIONS OFF)

# Require python 3.11 to be found
# COMPONENT: Interpreter gives the python executable
# COMPONENT: Development.Module (required by pybind11)
find_package(Python 3.11 REQUIRED COMPONENTS Interpreter Development.Module)

# Linux requires -fPIC for static libraries inside shared libraries
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Runs pybind11's local CMakeLists.txt
add_subdirectory(extern/pybind11)

# Compile each .cpp file into static library (.a)
add_library(chemlib STATIC src/chem.cpp)
add_library(mathlib STATIC src/odeint.cpp)

# Adds -I include, ensuring that preprocessor finds headers for compilation
target_include_directories(chemlib PUBLIC include)
target_include_directories(mathlib PUBLIC include)

# Build python extension .so from pybind11 bindings
pybind11_add_module(kr326lib src/bindings.cpp)

# copy static libraries into python extension
# PRIVATE ensures static library functions don't leak into link interface
target_link_libraries(kr326lib PRIVATE chemlib mathlib)


# TARGETS indicates list of target names following
# Installation DESTINATION is current folder in pip's local build environment
install(TARGETS kr326lib DESTINATION .)

# Switch for stub (.pyi) generation
option(KR326LIB_STUBS "Generate and install the .pyi type stub" ON)
if(KR326LIB_STUBS)
  # set output-folder location
  set(_stub_out ${CMAKE_CURRENT_BINARY_DIR}/stubs)
  
  if(WIN32)
    set(_pathsep "$<SEMICOLON>")
  else()
    set(_pathsep ":")
  endif()
  # Read pythonpath at configuration time
  set(_inherited_pythonpath "$ENV{PYTHONPATH}")

  # Replaces ";" with verbatim: "$<SEMICOLON>" (Windows only)
  # string(REPLACE <match-string> <replace-string> <out-var> <input>...)
  string(REPLACE ";" "$<SEMICOLON>" _inherited_pythonpath
                 "${_inherited_pythonpath}")

  add_custom_command(
    TARGET kr326lib
    # Runs after all other rules within TARGET have been executed:
    POST_BUILD
    COMMAND
      ${CMAKE_COMMAND} -E env
      "PYTHONPATH=$<TARGET_FILE_DIR:kr326lib>${_pathsep}${_inherited_pythonpath}"
      ${Python_EXECUTABLE} -m pybind11_stubgen kr326lib -o ${_stub_out}
    COMMENT "Generating kr326lib.pyi type stub"
    VERBATIM)
  # Add stubs next to extension in python-wheel
  install(FILES ${_stub_out}/kr326lib.pyi DESTINATION .)
endif()
