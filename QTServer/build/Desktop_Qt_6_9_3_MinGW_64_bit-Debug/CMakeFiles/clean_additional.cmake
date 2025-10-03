# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\QTServer_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\QTServer_autogen.dir\\ParseCache.txt"
  "QTServer_autogen"
  )
endif()
