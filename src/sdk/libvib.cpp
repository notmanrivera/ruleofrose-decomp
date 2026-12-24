#include "sdk/libvib.h"
#include "sdk/libdbc.h"
#include "sdk/string.h"

int sceVibGetProfile(int socket, unsigned char *profile) {
    sceDbcHdr hdr;
    int rsize;
    int ret;

    hdr.field0 = 2;
    hdr.field1 = 2;
    hdr.field2 = 3;
    hdr.field3 = 1;
    ret = sceDbcReceiveData(socket, hdr, &rsize, profile);
    if (ret >= 0) {
        return rsize;
    }
    return ret;
}

int sceVibSetActParam(int socket, int profileSize, unsigned char *profile,
                      int dataSize, unsigned char *data) {
    struct {
        int profileSize;
        int dataSize;
        unsigned char buf[40];
    } s1;
    struct {
        int len;
    } s2;
    sceDbcHdr hdr;

    hdr.field0 = 0xb;
    hdr.field1 = 1;
    hdr.field2 = 3;
    s2.len = 0x28;
    hdr.field3 = 1;
    s1.dataSize = dataSize;
    memcpy(s1.buf, data, dataSize);
    s1.profileSize = profileSize;
    memcpy(s1.buf + dataSize, profile, profileSize);
    return sceDbcSendData2(socket, hdr, &s2, &s1);
}
