#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)
find_package(Python3)

function(parse_field_from_yaml file field output_variable)
    # Load the lines that refer to the key we selected
    file(STRINGS ${file} ${output_variable} REGEX " *\"${field}\":")
    # Take only the value of the key
    list(TRANSFORM ${output_variable} REPLACE " *\"${field}\": *" ";")
    # Remove all commas
    list(TRANSFORM ${output_variable} REPLACE "," "")
    # Remove all quote marks
    list(TRANSFORM ${output_variable} REPLACE "\"" "")

    set(${output_variable} ${${output_variable}} PARENT_SCOPE)
endfunction()

parse_field_from_yaml(tfm_generated_file_list.yaml template TEMPLATE_FILES)
list(TRANSFORM TEMPLATE_FILES PREPEND ${CMAKE_SOURCE_DIR}/)

parse_field_from_yaml(tfm_generated_file_list.yaml output OUTPUT_FILES)
list(TRANSFORM OUTPUT_FILES PREPEND ${CMAKE_SOURCE_DIR}/)

parse_field_from_yaml(tfm_manifest_list.yaml manifest MANIFEST_FILES)
list(TRANSFORM MANIFEST_FILES PREPEND ${CMAKE_SOURCE_DIR}/)

add_custom_command(OUTPUT ${OUTPUT_FILES}
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tfm_parse_manifest_list.py
    DEPENDS ${TEMPLATE_FILES} ${MANIFEST_FILES}
    DEPENDS tfm_manifest_list.yaml
)

# Make clean will delete the generated files. It's hard to stop this happening
# and if cmake is re-run when the files have been deleted there will be a build
# failure. CMake isn't really set up for modifying the source tree, so the
# easiest way is to just manually run the tool inside the cmake build.
execute_process(
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tfm_parse_manifest_list.py
)

add_custom_target(tfm_generated_files
    DEPENDS ${OUTPUT_FILES}
)
