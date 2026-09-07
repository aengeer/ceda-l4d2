# Install script for directory: G:/Dev/C++/CEDA/build/_deps/polyhook_2-src

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "C:/Program Files (x86)/CEDA")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Debug")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("G:/Dev/C++/CEDA/build/_deps/polyhook_2-build/asmtk/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("G:/Dev/C++/CEDA/build/_deps/polyhook_2-build/zydis/dependencies/zycore/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("G:/Dev/C++/CEDA/build/_deps/polyhook_2-build/zydis/cmake_install.cmake")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/polyhook2" TYPE FILE FILES
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Enums.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/IHook.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Instruction.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Misc.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/UID.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/ErrorLog.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/MemProtector.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/MemAccessor.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/FBAllocator.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/RangeAllocator.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Tests/TestEffectTracker.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Tests/StackCanary.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/EventDispatcher.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/PolyHookOs.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/PolyHookOsIncludes.hpp"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/polyhook2" TYPE FILE FILES "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/ZydisDisassembler.hpp")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/polyhook2/Detour" TYPE FILE FILES
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Detour/ADetour.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Detour/NatDetour.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Detour/x64Detour.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Detour/x86Detour.hpp"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/polyhook2/Detour" TYPE FILE FILES "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Detour/ILCallback.hpp")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/polyhook2/Exceptions" TYPE FILE FILES
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Exceptions/AVehHook.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Exceptions/BreakPointHook.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Exceptions/HWBreakPointHook.hpp"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/polyhook2/PE" TYPE FILE FILES
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/PE/EatHook.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/PE/IatHook.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/PE/PEB.hpp"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/polyhook2/Virtuals" TYPE FILE FILES
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Virtuals/VTableSwapHook.hpp"
    "G:/Dev/C++/CEDA/build/_deps/polyhook_2-src/polyhook2/Virtuals/VFuncSwapHook.hpp"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/PolyHook_2" TYPE FILE FILES "G:/Dev/C++/CEDA/build/_deps/polyhook_2-build/polyhook_2-config.cmake")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE STATIC_LIBRARY FILES "G:/Dev/C++/CEDA/build/_deps/polyhook_2-build/PolyHook_2.lib")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/PolyHook_2/PolyHook_2-targets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/PolyHook_2/PolyHook_2-targets.cmake"
         "G:/Dev/C++/CEDA/build/_deps/polyhook_2-build/CMakeFiles/Export/603899fb80b76890337322255e6aa6fc/PolyHook_2-targets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/PolyHook_2/PolyHook_2-targets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/PolyHook_2/PolyHook_2-targets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/PolyHook_2" TYPE FILE FILES "G:/Dev/C++/CEDA/build/_deps/polyhook_2-build/CMakeFiles/Export/603899fb80b76890337322255e6aa6fc/PolyHook_2-targets.cmake")
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/PolyHook_2" TYPE FILE FILES "G:/Dev/C++/CEDA/build/_deps/polyhook_2-build/CMakeFiles/Export/603899fb80b76890337322255e6aa6fc/PolyHook_2-targets-debug.cmake")
  endif()
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "G:/Dev/C++/CEDA/build/_deps/polyhook_2-build/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
