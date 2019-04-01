#ifndef __TFM_ATTEST_DEFS_H__
#define __TFM_ATTEST_DEFS_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef TFM_PSA_API
/*
 * Defines for SID and minor version number. These SIDs must align with the
 * value in service manifest file.
 */
#define PSA_ATTEST_GET_TOKEN_SID               (0x00002011)
#define PSA_ATTEST_GET_TOKEN_SIZE_SID          (0x00002012)
#define MINOR_VER 1
#endif

#ifdef __cplusplus
}
#endif

#endif /* __TFM_ATTEST_DEFS_H__ */