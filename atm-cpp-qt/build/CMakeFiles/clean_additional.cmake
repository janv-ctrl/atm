# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  [[CMakeFiles\atm_simulator_autogen.dir\AutogenUsed.txt]]
  [[CMakeFiles\atm_simulator_autogen.dir\ParseCache.txt]]
  "atm_simulator_autogen"
  )
endif()
