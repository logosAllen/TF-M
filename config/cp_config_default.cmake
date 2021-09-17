#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

################################### FP ########################################

set(TFM_FP_ARCH_DEFAULT                 "fpv5-sp-d16" CACHE STRING "FP architecture")

if (NOT DEFINED CONFIG_TFM_FP_ARCH)
    set(CONFIG_TFM_FP_ARCH ${TFM_FP_ARCH_DEFAULT})
endif()

if (CMAKE_C_COMPILER MATCHES ".-gcc$" OR CMAKE_C_COMPILER MATCHES ".-gcc.exe$")
    set(BL2_COMPILER_FLAG -mfloat-abi=soft)
elseif (CMAKE_C_COMPILER MATCHES ".armclang$" OR CMAKE_C_COMPILER MATCHES ".armclang.exe$")
    set(TFM_FP_ARCH_CLANG_ASM fpv5-sp)
    set(BL2_COMPILER_FLAG $<IF:$<COMPILE_LANGUAGE:C>,-mfloat-abi=soft,$<IF:$<COMPILE_LANGUAGE:ASM>,--fpu=none,--fpu=none>>)
endif()

if (CONFIG_TFM_SPE_FP STREQUAL "1" OR CONFIG_TFM_SPE_FP STREQUAL "2")
    if (CONFIG_TFM_SPE_FP STREQUAL "2")
        if (CMAKE_C_COMPILER MATCHES ".-gcc$" OR CMAKE_C_COMPILER MATCHES ".-gcc.exe$")
            set(COMPILER_CP_FLAG -mfloat-abi=hard -mfpu=${CONFIG_TFM_FP_ARCH})
            set(LINKER_CP_OPTION -mfloat-abi=hard -mfpu=${CONFIG_TFM_FP_ARCH})
        elseif (CMAKE_C_COMPILER MATCHES ".armclang$" OR CMAKE_C_COMPILER MATCHES ".armclang.exe$")
            set(COMPILER_CP_FLAG $<$<COMPILE_LANGUAGE:C>:-mfloat-abi=hard -mfpu=${CONFIG_TFM_FP_ARCH}> $<$<COMPILE_LANGUAGE:ASM>:--apcs=/hardfp --fpu=${TFM_FP_ARCH_CLANG_ASM}>)
            #set(COMPILER_CP_FLAG $<IF:$<COMPILE_LANGUAGE:C>,-mfloat-abi=hard,$<IF:$<COMPILE_LANGUAGE:ASM>,--apcs=/hardfp,--apcs=/hardfp>> $<IF:$<COMPILE_LANGUAGE:C>,-mfpu=${CONFIG_TFM_FP_ARCH},$<IF:$<COMPILE_LANGUAGE:ASM>,--fpu=${TFM_FP_ARCH_CLANG_ASM},--fpu=${TFM_FP_ARCH_CLANG_ASM}>>)
            set(LINKER_CP_OPTION --fpu=${TFM_FP_ARCH_CLANG_ASM})

            set(COMPILER_CP_FLAG_NSPE $<$<COMPILE_LANGUAGE:C>:-mfloat-abi=soft> $<$<COMPILE_LANGUAGE:ASM>:--fpu=none>)
            #set(COMPILER_CP_FLAG_NSPE $<IF:$<COMPILE_LANGUAGE:C>,-mfloat-abi=soft,$<IF:$<COMPILE_LANGUAGE:ASM>,--fpu=none,--fpu=none>>)
            set(LINKER_CP_OPTION_NSPE --fpu=softvfp)
        endif()
    elseif (CONFIG_TFM_SPE_FP STREQUAL "1")
        if (CMAKE_C_COMPILER MATCHES ".-gcc$" OR CMAKE_C_COMPILER MATCHES ".-gcc.exe$")
            set(COMPILER_CP_FLAG -mfloat-abi=softfp -mfpu=${CONFIG_TFM_FP_ARCH})
            set(LINKER_CP_OPTION -mfloat-abi=softfp -mfpu=${CONFIG_TFM_FP_ARCH})
        elseif (CMAKE_C_COMPILER MATCHES ".armclang$" OR CMAKE_C_COMPILER MATCHES ".armclang.exe$")
            set(COMPILER_CP_FLAG $<$<COMPILE_LANGUAGE:C>:-mfloat-abi=softfp -mfpu=${CONFIG_TFM_FP_ARCH}> $<$<COMPILE_LANGUAGE:ASM>:--apcs=/hardfp --fpu=${TFM_FP_ARCH_CLANG_ASM}>)
            #set(COMPILER_CP_FLAG $<IF:$<COMPILE_LANGUAGE:C>,-mfloat-abi=softfp,$<IF:$<COMPILE_LANGUAGE:ASM>,--apcs=/softfp,--apcs=/softfp>> $<IF:$<COMPILE_LANGUAGE:C>,-mfpu=${CONFIG_TFM_FP_ARCH},$<IF:$<COMPILE_LANGUAGE:ASM>,--fpu=${TFM_FP_ARCH_CLANG_ASM},--fpu=${TFM_FP_ARCH_CLANG_ASM}>>)
            set(LINKER_CP_OPTION --fpu=${TFM_FP_ARCH_CLANG_ASM})

            set(COMPILER_CP_FLAG_NSPE $<$<COMPILE_LANGUAGE:C>:-mfloat-abi=soft> $<$<COMPILE_LANGUAGE:ASM>:--fpu=none>)
            #set(COMPILER_CP_FLAG_NSPE $<IF:$<COMPILE_LANGUAGE:C>,-mfloat-abi=soft,$<IF:$<COMPILE_LANGUAGE:ASM>,--fpu=none,--fpu=none>>)
            set(LINKER_CP_OPTION_NSPE --fpu=softvfp)
        endif()
    endif()

    set(CONFIG_TFM_LAZY_STACKING_SPE     ON          CACHE BOOL      "Enable lazy stacking from SPE")
else()
    if (CMAKE_C_COMPILER MATCHES ".-gcc$" OR CMAKE_C_COMPILER MATCHES ".-gcc.exe$")
        set(COMPILER_CP_FLAG -mfloat-abi=soft)
        set(LINKER_CP_OPTION -mfloat-abi=soft)
    elseif (CMAKE_C_COMPILER STREQUAL armclang)
        set(COMPILER_CP_FLAG $<IF:$<COMPILE_LANGUAGE:C>,-mfloat-abi=soft,$<IF:$<COMPILE_LANGUAGE:ASM>,--fpu=none,--fpu=none>>)
        set(LINKER_CP_OPTION --fpu=softvfp)
    endif()

    set(CONFIG_TFM_LAZY_STACKING_SPE     OFF         CACHE BOOL      "Disable lazy stacking from SPE")
endif()
