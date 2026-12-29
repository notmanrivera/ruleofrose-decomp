// What the decoder does by itself to stop and restart the IPU's DMA. C, reconstructed from the
// game's machine code.
#include "mpeglocal.h"

int _sceMpegDefStopDMA(sceMpeg *mp, sceMpegCbData *data, void *arg) {
    sceIpuStopDMA(&mp->sys->m_ipuEnv);
    return 1;
}

int _sceMpegDefRestartDMA(sceMpeg *mp, sceMpegCbData *data, void *arg) {
    sceIpuRestartDMA(&mp->sys->m_ipuEnv);
    return 1;
}
