#ifndef HMI_TX_H
#define HMI_TX_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {uint32_t seq; uint8_t valid; int32_t rpm[4],pwm[4],enc[4],angle[2],target[2],raw[2],mv[2];} HmiTxSnapshot;
/* Returns bytes including LF, excluding NUL, or 0 on failure. No HAL, no I/O. */
size_t HmiTx_Format(char *dst,size_t cap,const HmiTxSnapshot *s);
#ifdef __cplusplus
}
#endif
#endif
