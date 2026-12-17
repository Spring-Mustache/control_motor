#include "m11_hmi_tx.h"

void M11HmiTx_Poll(M11HmiTx *tx, uint32_t now, uint8_t ready,
                   M11HmiCapture capture, M11HmiSend send, void *ctx)
{
    HmiTxSnapshot s = {0};
    size_t n;
    if (!tx->initialized) {
        tx->initialized = 1U;
        tx->last_ms = now;
        return; /* allow initial RPM samples to arrive */
    }
    if ((uint32_t)(now - tx->last_ms) < M11_HMI_PERIOD_MS) return;
    tx->last_ms = now; /* never catch up with bursts after a long loop */
    if (!ready) {
        tx->busy_skips++;
        return; /* do not touch in-flight buffer */
    }
    capture(ctx, now, &s);
    s.seq = tx->seq;
    n = HmiTx_Format(tx->frame, sizeof(tx->frame), &s);
    if (n == 0U || !send(ctx, tx->frame, (uint16_t)n)) {
        tx->errors++;
        return;
    }
    tx->seq++;
    tx->sent++;
}
