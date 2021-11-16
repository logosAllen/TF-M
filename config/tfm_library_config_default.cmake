#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

############################ Partitions ########################################

set(TFM_PSA_API                 OFF          CACHE BOOL      "Use PSA API instead of secure library model")
set(TFM_PARTITION_AUDIT_LOG     ON           CACHE BOOL      "Enable Audit Log partition")

# Dummy PSA_FRAMEWORK_ISOLATION_LEVEL to let framework_feature.h.in "#define" it always.
# The value of PSA_FRAMEWORK_ISOLATION_LEVEL will be replaced by TFM_ISOLATION_LEVEL in
# generated framework_feature.h
# PSA_FRAMEWORK_ISOLATION_LEVEL should replace TFM_ISOLATION_LEVEL in the future.
set(PSA_FRAMEWORK_ISOLATION_LEVEL   "1")
