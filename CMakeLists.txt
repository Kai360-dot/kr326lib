# Require Cmake 3.18 or newer and use behavior of versions up to 4.1
cmake_minimum_required(VERSION 3.18...4.1)
project(kr326 LANGUAGES CXX)

# C++ Standard Requirements
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# BUILD MODE:
set(CMAKE_BUILD_TYPE Debug)

# Disable compiler extensions for portability
set(CMAKE_CXX_EXTENSIONS OFF)

# Require python 3.11+ to be found
# COMPONENT: Interpreter gives the python executable
# COMPONENT: Development.Module (required by pybind11)
find_package(Python 3.11 REQUIRED COMPONENTS Interpreter Development.Module)

# Linux requires -fPIC for static libraries inside shared libraries
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Runs pybind11's local CMakeLists.txt
add_subdirectory(extern/pybind11)

# Compile .cpp files into static library (.a)
add_library(core_kr326 STATIC src/chem.cpp src/odeint.cpp)

# Adds -I include, ensuring that preprocessor finds headers for compilation
# BUILD_INTERFACE is used while building *this* project
# INSTALL_INTERFACE is used by projects that find the installed package
target_include_directories(core_kr326 PUBLIC
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
$<INSTALL_INTERFACE:include>)

# Build python extension .so from pybind11 bindings
pybind11_add_module(kr326lib src/bindings.cpp)

# copy static library into python extension
# PRIVATE ensures static library functions don't leak into link interface
target_link_libraries(kr326lib PRIVATE core_kr326)

# Switch for stub (.pyi) generation
option(KR326LIB_STUBS "Generate and install the .pyi type stub" ON)
if(KR326LIB_STUBS AND SKBUILD)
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
endif()
if(SKBUILD)
  # Wheel build through pip. Only the Python files.
  install(TARGETS kr326lib DESTINATION .)
  if(KR326LIB_STUBS)
    install(FILES ${_stub_out}/kr326lib.pyi DESTINATION .)
  endif()
else()
  # Plain CMake install. Only the C++ library, headers and package file.
  install(TARGETS core_kr326 EXPORT kr326Targets ARCHIVE DESTINATION lib)
  install(DIRECTORY include/ DESTINATION include)
  install(EXPORT kr326Targets FILE kr326Config.cmake NAMESPACE kr326::
          DESTINATION lib/cmake/kr326)
endif()
