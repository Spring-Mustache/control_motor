#include "m11_hmi_tx.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned captures, sends; uint8_t accept; char last[257]; } Mock;
static void capture(void *ctx, uint32_t now, HmiTxSnapshot *s)
{
    Mock *m = ctx; (void)now; m->captures++;
    s->valid = 1; s->rpm[0] = -85; s->pwm[0] = 320; s->enc[0] = -123;
}
static uint8_t send(void *ctx, const char *bytes, uint16_t size)
{
    Mock *m = ctx; m->sends++;
    assert(size <= 256 && bytes[size - 1] == '\n');
    memcpy(m->last, bytes, size); m->last[size] = 0;
    return m->accept;
}
int main(void)
{
    M11HmiTx tx = {0}; Mock m = {0}; char held[257];
    m.accept = 1;
    M11HmiTx_Poll(&tx, 0xffffffc0U, 1, capture, send, &m);
    M11HmiTx_Poll(&tx, 0x23U, 1, capture, send, &m);
    assert(m.sends == 0 && m.captures == 0);
    M11HmiTx_Poll(&tx, 0x24U, 1, capture, send, &m);
    assert(tx.seq == 1 && tx.sent == 1 && m.captures == 1);
    assert(strncmp(m.last, "H1,0,1,-85,0,0,0,320", strlen("H1,0,1,-85,0,0,0,320")) == 0);
    memcpy(held, tx.frame, sizeof held);
    M11HmiTx_Poll(&tx, 0x88U, 0, capture, send, &m);
    assert(tx.busy_skips == 1 && m.captures == 1 &&
           memcmp(held, tx.frame, sizeof held) == 0);
    M11HmiTx_Poll(&tx, 0x89U, 1, capture, send, &m);
    assert(tx.seq == 1);
    m.accept = 0;
    M11HmiTx_Poll(&tx, 0xecU, 1, capture, send, &m);
    assert(tx.errors == 1 && tx.seq == 1);
    m.accept = 1;
    M11HmiTx_Poll(&tx, 0x1000U, 1, capture, send, &m);
    M11HmiTx_Poll(&tx, 0x1001U, 1, capture, send, &m);
    assert(tx.seq == 2 && tx.sent == 2 && m.sends == 3);
    puts("PASS M11 H1 scheduler: wrap, rate, busy buffer, error, no catch-up");
    return 0;
}
