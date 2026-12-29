// Parameters used to reserve a render-stage packet (i3dRenderStageReserveRenderNode).
#ifndef MW_I3DPACKET_H
#define MW_I3DPACKET_H

struct Arg223558 {
    float unk00;
    void *unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

typedef char Arg223558_size_check[sizeof(Arg223558) == 0x18 ? 1 : -1];

#endif
