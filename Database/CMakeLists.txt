#################################################################################################
## File created by QxEntityEditor 1.2.6 (2023/09/11 16:39) : please, do NOT modify this file ! ##
#################################################################################################

cmake_minimum_required(VERSION 3.1)

project(BedsideDB LANGUAGES CXX)

if(NOT TARGET QxOrm)
   add_subdirectory("/home/shokri/QT_Prj/QxOrm/QxOrm/" ./QxOrm)
endif() # NOT TARGET QxOrm

include("/home/shokri/QT_Prj/QxOrm/QxOrm/QxOrm.cmake")

set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_DEBUG_POSTFIX "d")

set(BEDSIDEDB_HEADERS
    ./include/BedsideDB_precompiled_header.gen.h
    ./include/BedsideDB_export.gen.h
    ./include/alarm.gen.h
    ./include/patients.gen.h
    ./include/settings.gen.h
    ./include/trends.gen.h
    ./custom/include/alarm.h
    ./custom/include/patients.h
    ./custom/include/settings.h
    ./custom/include/trends.h
   )

if(_QX_UNITY_BUILD)

   set(BEDSIDEDB_SRCS ./src/BedsideDB_all.gen.cpp)

else() # _QX_UNITY_BUILD

   set(BEDSIDEDB_SRCS
       ./src/alarm.gen.cpp
       ./src/patients.gen.cpp
       ./src/settings.gen.cpp
       ./src/trends.gen.cpp
       ./custom/src/alarm.cpp
       ./custom/src/patients.cpp
       ./custom/src/settings.cpp
       ./custom/src/trends.cpp
       ./src/BedsideDB_main.gen.cpp
      )

endif() # _QX_UNITY_BUILD

add_library(BedsideDB SHARED ${BEDSIDEDB_SRCS} ${BEDSIDEDB_HEADERS})

target_compile_definitions(BedsideDB PRIVATE -D_BUILDING_BEDSIDEDB)

if(COMMAND target_precompile_headers)
   target_precompile_headers(BedsideDB PRIVATE ./include/BedsideDB_precompiled_header.gen.h)
endif() # (COMMAND target_precompile_headers)

target_link_libraries(BedsideDB ${QX_LIBRARIES} QxOrm)

set_target_properties(BedsideDB PROPERTIES
                      ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      LIBRARY_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      LIBRARY_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      ARCHIVE_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      LIBRARY_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      ARCHIVE_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      LIBRARY_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                      RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_CURRENT_SOURCE_DIR}/bin"
                     )

qx_auto_source_group("${BEDSIDEDB_SRCS};${BEDSIDEDB_HEADERS}")
