# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "BackupSystem_autogen"
  "CMakeFiles\\BackupSystem_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\BackupSystem_autogen.dir\\ParseCache.txt"
  )
endif()
