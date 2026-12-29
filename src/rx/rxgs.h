// The RX library's vertical sync (rxgsvs.c). Function names are the original
// ones (notes/RX.md); prototypes are ours, from the code.
#ifndef RX_RXGS_H
#define RX_RXGS_H

#ifdef __cplusplus
extern "C" {
#endif

void rxGsVSyncInit(void);
void rxGsVSyncTerm(void);
int rxGsGetOddEven(void);
int rxGsVSync(int theMode);

#ifdef __cplusplus
}
#endif

#endif
