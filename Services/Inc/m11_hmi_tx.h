#ifndef M11_HMI_TX_H
#define M11_HMI_TX_H
#include "hmi_tx.h"

#define M11_HMI_PERIOD_MS 100U
typedef struct {
    uint32_t last_ms, seq, sent, busy_skips, errors;
    uint8_t initialized;
    char frame[257]; /* 255 bytes before LF + LF + NUL */
} M11HmiTx;

/* Called only from foreground. ready must mean the previous transfer no
 * longer owns frame. send returns nonzero only on accepted asynchronous TX.
 * No queue, blocking wait, retry burst, heap or hardware control. */
typedef void (*M11HmiCapture)(void *ctx, uint32_t now, HmiTxSnapshot *s);
typedef uint8_t (*M11HmiSend)(void *ctx, const char *bytes, uint16_t size);
void M11HmiTx_Poll(M11HmiTx *tx, uint32_t now, uint8_t ready,
                   M11HmiCapture capture, M11HmiSend send, void *ctx);
#endif
