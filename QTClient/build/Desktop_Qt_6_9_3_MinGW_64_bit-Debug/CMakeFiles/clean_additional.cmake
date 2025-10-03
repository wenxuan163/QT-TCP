# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\QTClient_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\QTClient_autogen.dir\\ParseCache.txt"
  "QTClient_autogen"
  )
endif()
