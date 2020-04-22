#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# A CMake script to hide identical symbols in the target linked libraries to avoid
# symbol collision at linking time between shared code and other libraries.
# i.e.: Shared cryptographic code between MCUBoot and secure runtime firmware.
#
#INPUT parameters:
#  TOOL              - Tool to use from the compiler tool chain to hide symbols (weaken them).
#  FLAG              - Flag to provide the object processing tool to hide symbols.
#  ALL_LIBS          - List of all libraries which are linked to the target, and are using
#                      the shared code.
#  SHARED_CODE_PATH  - The location of the shared code. It could be outside of TF-M repository.
#
#OUTPUTS produced by this script:
#  The libraries might be modified by this script, if they contain the same symbols
#  as the shared code.

#TODO: Current limitation is that duplicated symbols are removed only from libraries and
#      individual object files are not handled.

#Macro to collect all libraries where an *.a file is found
MACRO(LIBRARY_DIRECTORIES return_list)
    FILE(GLOB_RECURSE new_list *.a)
    SET(dir_list "")
    FOREACH(file_path ${new_list})
        GET_FILENAME_COMPONENT(dir_path ${file_path} PATH)
        SET(dir_list ${dir_list} ${dir_path})
    ENDFOREACH()
    LIST(REMOVE_DUPLICATES dir_list)
    SET(${return_list} ${dir_list})
ENDMACRO()

LIBRARY_DIRECTORIES(LIBRARY_PATH)
list(LENGTH LIBRARY_PATH LIBRARY_PATH_CNT)
string(REPLACE "+" ";" ALL_LIBS_LIST ${ALL_LIBS})

#Want to hide all shared symbols in one go, so first concatenate them.
#There are libraries which might not contain any of these, but it does
#not cause any issue, the command does not return with error code.
file(STRINGS ${SHARED_CODE_PATH}/shared_symbols_name.txt SHARED_SYMBOL_NAME)
foreach(_SYMBOL IN LISTS SHARED_SYMBOL_NAME)
	list(APPEND ARGUMENT "${FLAG}${_SYMBOL}")
endforeach()

#Iterate over each library and hide potentially colliding symbols in them
foreach(LIB IN LISTS ALL_LIBS_LIST)
	find_file(LIB_FULL_PATH ${LIB}.a PATHS ${LIBRARY_PATH} PATH_SUFFIXES Common NO_DEFAULT_PATH)
	if (NOT ${LIB_FULL_PATH} STREQUAL "LIB_FULL_PATH-NOTFOUND")
		execute_process(COMMAND ${TOOL} ${ARGUMENT} ${LIB_FULL_PATH}
						TIMEOUT 120
						OUTPUT_VARIABLE _RES
						ERROR_VARIABLE  _RES
						RESULT_VARIABLE _STATUS_CODE
						OUTPUT_STRIP_TRAILING_WHITESPACE)
		if (_STATUS_CODE GREATER 0)
			message(FATAL_ERROR "ERROR: Failed to execute ${TOOL} ${_RES}")
		endif()
	endif()
	unset(LIB_FULL_PATH CACHE)
endforeach()
