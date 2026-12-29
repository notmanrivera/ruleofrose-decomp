#include "include_asm.h"
#include "unk/WrdSrv.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "utl/filereader.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
struct SctCellIds {
    int m_cells[16];
};
struct SctCellQueue {
    SctCellIds m_ids;
    int m_count;
};
struct SctCellSearchState {
    int m_groupId;
    int m_endCellId;
    SctCellQueue m_in;
    SctCellQueue m_out;
};
extern const int s_wrdEdgeOrderTable[8][6];

extern BedMemory g_bedMemory;
extern void *_vt$6WrdSrv[];
extern "C" int memcmp(const void *, const void *, unsigned int);
inline void *operator new(unsigned int, void *place) { return place; }   // as mag/magloader.cpp

extern "C" void sctLayerFree(SctLayer *self);
extern "C" int sctLayerCalcSize(SctLayerHeader *hdr);
extern "C" void sctAreaRelocate(SctArea *area, SctCell *cells, int cellNum);
extern "C" SctCell *sctLayerFindCell(SctLayer *self, const float *pos, SctCell *hint, float tolY);
extern "C" SctCell *sctGroupFindCell(SctLayer *self, int groupId, const float *pos, float tolY);
extern "C" SctCell *sctGroupFindCellNear(SctLayer *self, int groupId, const float *pos, float tolY, float margin);
extern "C" int sctLayerIsOnCell(SctLayer *self, SctCell *cell, const float *pos, float tolY, float margin);
extern "C" int sctLayerIsInCell(SctLayer *self, int cellId, const float *pos, float margin);
extern "C" int sctLayerFindGroup(SctLayer *self, const float *pos, int startGroup, float margin);
extern "C" int sctLayerSearchGroups(SctLayer *self, int startGroup, int endGroup, SctGroupPath *outPath);
extern "C" void sctLayerSearchCells(SctLayer *self, SctCellSearchArg *arg);
extern "C" SctArea *sctLayerFindArea(SctLayer *self, const char *name);
extern "C" void __6WrdSrv(WrdSrv *self);
extern "C" int wrdSetData(WrdSrv *self, WrdHeader *hdr, int copy);
extern "C" void wrdFree(WrdSrv *self);
extern "C" void wrdSrvInitTerm(int init, int prio);

extern "C" int sctLayerSetData(SctLayer *self, SctLayerHeader *hdr, int copy)
{
    int i;

    sctLayerFree(self);
    if (copy != 0) {
        int size = sctLayerCalcSize(hdr);
        void *buf = g_bedMemory.alloc(size, -1);
        memcpy(buf, hdr, size);
        self->m_layer = (SctLayerHeader *)buf;
        self->m_flags |= 2;
    } else {
        self->m_layer = hdr;
    }

    self->m_groups = (SctGroup *)(self->m_layer + 1);   // right after the header
    for (i = 0; i < self->m_layer->m_groupNum; i++) {
        self->m_groups[i].relocate();
    }

    self->m_cells = self->m_groups[0].m_cells;
    self->m_areas = (self->m_layer->m_areaNum > 0)
        ? (SctArea *)&self->m_cells[self->m_layer->m_cellNum]
        : 0;

    for (i = 0; i < self->m_layer->m_areaNum; i++) {
        sctAreaRelocate(&self->m_areas[i], self->m_cells, self->m_layer->m_cellNum);
    }
    return 1;
}

extern "C" void sctLayerFree(SctLayer *self)
{
    if (self->m_flags & 2) {
        if (self->m_layer != 0) {
            g_bedMemory.free(self->m_layer);
        }
    }
    self->m_layer = 0;
    self->m_groups = 0;
    self->m_cells = 0;
    self->m_areas = 0;
    self->m_flags = 0;
}

extern "C" int sctLayerCalcSize(SctLayerHeader *hdr)
{
    int size = sizeof(SctLayerHeader) + hdr->m_groupNum * sizeof(SctGroup) + hdr->m_cellNum * sizeof(SctCell) + hdr->m_areaNum * sizeof(SctArea);
    SctArea *area = (SctArea *)((char *)hdr + sizeof(SctLayerHeader) + hdr->m_cellNum * sizeof(SctCell) + hdr->m_groupNum * sizeof(SctGroup));
    int i;

    for (i = 0; i < hdr->m_areaNum; i++) {
        size += area->m_cellNum * 4;
        area++;
    }
    return size;
}

void SctGroup::relocate()
{
    if ((m_flags ^ 1) & 1) {
        return;
    }
    m_flags |= 1;
    m_cells = (SctCell *)((char *)this + (int)m_cells);
}

extern "C" void sctAreaRelocate(SctArea *area, SctCell *cells, int cellNum)
{
    if ((area->m_flags ^ 1) & 1) {
        return;
    }
    int i;
    int *src;
    area->m_cells = (SctCell **)((char *)area + (int)area->m_cells);
    src = (int *)area->m_cells;
    for (i = 0; i < area->m_cellNum; i++) {
        area->m_cells[i] = &cells[*src++];
    }
}

extern "C" SctCell *sctLayerFindCell(SctLayer *self, const float *pos, SctCell *hint, float tolY)
{
    int groupId;
    SctCell *cell;

    if (self->m_layer == 0) {
        return 0;
    }
#ifdef AVOID_UB
    // After a saved game is read an object may still point at a cell of the room before.
    if (hint < self->m_cells || hint >= self->m_cells + self->m_layer->m_cellNum) {
        hint = 0;
    }
#endif
    if (hint != 0) {
        if (sctLayerIsOnCell(self, hint, pos, tolY, 0.0f) != 0) {
            return hint;
        }
        cell = sctGroupFindCell(self, hint->m_groupId, pos, tolY);
        if (cell != 0) {
            return cell;
        }
    }
    groupId = 0;
    for (;;) {
        groupId = sctLayerFindGroup(self, pos, groupId, 0.0f);
        if (groupId == -1) {
            break;
        }
        cell = sctGroupFindCell(self, groupId, pos, tolY);
        if (cell != 0) {
            return cell;
        }
        groupId++;
    }
    return 0;
}

extern "C" SctCell *sctLayerFindCellNear(SctLayer *self, const float *pos, SctCell *hint, float tolY, float margin)
{
    SctCell *cell;
    int groupId;

    if (self->m_layer == 0) {
        return 0;
    }
    cell = sctLayerFindCell(self, pos, hint, tolY);
    if (cell != 0) {
        return cell;
    }
    if (margin <= 0.0f) {
        return 0;
    }
    if (hint != 0) {
        if (sctLayerIsOnCell(self, hint, pos, tolY, margin) != 0) {
            return hint;
        }
        cell = sctGroupFindCellNear(self, hint->m_groupId, pos, tolY, margin);
        if (cell != 0) {
            return cell;
        }
    }
    groupId = 0;
    for (;;) {
        groupId = sctLayerFindGroup(self, pos, groupId, margin);
        if (groupId == -1) {
            break;
        }
        cell = sctGroupFindCellNear(self, groupId, pos, tolY, margin);
        if (cell != 0) {
            return cell;
        }
        groupId++;
    }
    return 0;
}

extern "C" SctCell *sctGroupFindCell(SctLayer *self, int groupId, const float *pos, float tolY)
{
    SctGroup *grp = &self->m_groups[groupId];
    SctCell *cell = grp->m_cells;
    int i;

    for (i = 0; i < grp->m_cellNum; i++) {
        if (sctLayerIsOnCell(self, cell, pos, tolY, 0.0f) != 0) {
            return cell;
        }
        cell++;
    }
    return 0;
}

extern "C" SctCell *sctGroupFindCellNear(SctLayer *self, int groupId, const float *pos, float tolY, float margin)
{
    SctGroup *grp = &self->m_groups[groupId];
    SctCell *cell = grp->m_cells;
    SctCell *best = 0;
    float bestDist = 0.0f;
    int i;

    for (i = 0; i < grp->m_cellNum; i++) {
        if (sctLayerIsOnCell(self, cell, pos, tolY, margin) != 0) {
            float deltaX = pos[0] - cell->m_center[0];
            float deltaY = pos[1] - cell->m_center[1];
            float deltaZ = pos[2] - cell->m_center[2];
            float dist = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;
            if (best == 0 || dist < bestDist) {
                bestDist = dist;
                best = cell;
            }
        }
        cell++;
    }
    return best;
}

extern "C" int sctLayerIsOnCell(SctLayer *self, SctCell *cell, const float *pos, float tolY, float margin)
{
    float height = sctLayerGetHeight(margin, self, cell->m_id, pos);
    if (height == 100000.0f) {
        return 0;
    }
    height -= pos[1];
    return (-tolY <= height && height <= tolY);
}

struct SctRect {
    float minX;
    float minZ;
    float maxX;
    float maxZ;
};

static inline SctRect expandCellRect(const SctCell *cell, float margin)
{
    SctRect rect;
    rect.minX = cell->m_rect[0] - margin;
    rect.minZ = cell->m_rect[1] - margin;
    rect.maxX = cell->m_rect[2] + margin;
    rect.maxZ = cell->m_rect[3] + margin;
    return rect;
}

extern "C" int sctLayerIsInCell(SctLayer *self, int cellId, const float *pos, float margin)
{
    SctCell *cell = &self->m_cells[cellId];
    SctRect rect = expandCellRect(cell, margin);

    if (!(rect.minX <= pos[0] && pos[0] <= rect.maxX && rect.minZ <= pos[2] && pos[2] <= rect.maxZ)) {
        return 0;
    }
    float startX = 0.0f;
    float endX = 0.0f;
    float startZ = 0.0f;
    float endZ = 0.0f;
    unsigned int cut = cell->m_flags & 0xF0;

    switch (cut) {
    case 0x00:
        return 1;
    case 0x10:
        startX = rect.minX;
        endX = rect.maxX;
        startZ = rect.minZ;
        endZ = rect.maxZ;
        break;
    case 0x20:
        startX = rect.maxX;
        endX = rect.minX;
        startZ = rect.minZ;
        endZ = rect.maxZ;
        break;
    case 0x40:
        startX = rect.minX;
        endX = rect.maxX;
        startZ = rect.maxZ;
        endZ = rect.minZ;
        break;
    case 0x80:
        startX = rect.maxX;
        endX = rect.minX;
        startZ = rect.maxZ;
        endZ = rect.minZ;
        break;
    }
    return (1.0f - (pos[0] - startX) / (endX - startX)) <= (pos[2] - startZ) / (endZ - startZ);
}

extern "C" int sctLayerFindGroup(SctLayer *self, const float *pos, int startGroup, float margin)
{
    SctGroup *grp = &self->m_groups[startGroup];
    int i;

    for (i = startGroup; i < self->m_layer->m_groupNum; i++) {
        if (grp->m_minX - margin <= pos[0] && pos[0] <= grp->m_maxX + margin &&
            grp->m_minZ - margin <= pos[2] && pos[2] <= grp->m_maxZ + margin) {
            return i;
        }
        grp++;
    }
    return -1;
}

extern "C" void clearGroupMarks__8SctLayer(SctLayer *self);
extern "C" int sctLayerSearchGroups(SctLayer *self, int startGroup, int endGroup, SctGroupPath *outPath)
{
    int lists[2][64];
    int counts[2];

    if (startGroup == endGroup) {
        outPath->m_groups[0] = &self->m_groups[endGroup];
        outPath->m_count = 1;
        return 1;
    }

    int *count = counts;
    memset(count, 0, sizeof(counts));
    int current = 0;
    int limit = self->m_layer->m_groupNum + 1;
    clearGroupMarks__8SctLayer(self);

    SctGroup *node = &self->m_groups[endGroup];
    node->m_dist = 0;
    node->m_flags |= 0x80000000;
    lists[0][0] = endGroup;
    count[0] = 1;

    do {
        int groupIdx = 0;
        if (counts[current] > 0) {
            do {
                node = &self->m_groups[lists[current][groupIdx]];
                if (node->m_id != startGroup && node->m_dist < limit) {
                    for (int edge = 0; node->m_neighbor[edge] != -1; edge++) {
                        SctGroup *other = &self->m_groups[node->m_neighbor[edge]];
                        int flags = other->m_flags;
                        if (flags >= 0 || node->m_dist + 1 < other->m_dist) {
                            int i;
                            for (i = 0; i < counts[current]; i++) {
                                if (lists[current][i] == other->m_id) {
                                    break;
                                }
                            }
                            if (i >= counts[current]) {
                                other->m_flags = flags | 0x80000000;
                                int distance = node->m_dist + 1;
                                other->m_dist = distance;
                                other->m_prev = node->m_id;
                                if (other->m_id == startGroup) {
                                    limit = distance;
                                    break;
                                }
                                current ^= 1;
                                for (i = 0; i < counts[current]; i++) {
                                    if (lists[current][i] == other->m_id) {
                                        break;
                                    }
                                }
                                if (i == counts[current]) {
                                    lists[current][i] = other->m_id;
                                    counts[current] = i + 1;
                                }
                                current ^= 1;
                            }
                        }
                    }
                }
                groupIdx++;
            } while (groupIdx < counts[current]);
        }
        counts[current] = 0;
        current ^= 1;
    } while (counts[current] > 0);

    if (self->m_layer->m_groupNum < limit) {
        return 0;
    }

    outPath->m_count = 0;
    SctGroup *group = &self->m_groups[startGroup];
    while (group->m_id != endGroup) {
        outPath->m_groups[outPath->m_count++] = group;
        group = &self->m_groups[group->m_prev];
    }
    outPath->m_groups[outPath->m_count++] = group;
    return 1;
}

extern "C" int sctLayerSearchPath(SctLayer *self, SctPathReq *req)
{
    SctCellSearchArg arg;
    SctGroupPath groupPath;
    SctCell *startCell;
    SctCell *endCell;

    if (self->m_layer == 0) {
        return 0;
    }
    startCell = req->m_startCells[req->m_index];
    endCell = req->m_endCells[req->m_index];
    if (startCell == 0 || endCell == 0) {
        return 0;
    }
    if (sctLayerSearchGroups(self, startCell->m_groupId, endCell->m_groupId, &groupPath) == 0) {
        return 0;
    }
    arg.m_startCellId = startCell->m_id;
    arg.m_endCellId = endCell->m_id;
    arg.m_groupPath = &groupPath;
    arg.m_outPath = req->m_outPath;
    sctLayerSearchCells(self, &arg);
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/WrdSrv", D_002F3080);

INCLUDE_RODATA("asm/nonmatchings/unk/WrdSrv", D_002F3090);

extern "C" int sctLayerSearchToGroup(SctLayer *self, SctCellSearchState *state);
extern "C" int sctLayerSearchToCell(SctLayer *self, SctCellSearchState *state);
extern "C" void sctLayerClearMarks(SctLayer *self, SctGroupPath *path);

extern "C" void sctLayerSearchCells(SctLayer *self, SctCellSearchArg *arg)
{
    int startId = arg->m_startCellId;
    if (startId == arg->m_endCellId) {
        arg->m_outPath->m_cells[0] = &self->m_cells[startId];
        arg->m_outPath->m_num = 1;
        return;
    }

    sctLayerClearMarks(self, arg->m_groupPath);

    self->m_cells[arg->m_startCellId].m_searchFlg |= 0x80000000;
    self->m_cells[arg->m_startCellId].m_dist = 0.0f;

    int edgeOrder[9] = { 0, 1, 2, 3, 4, 5, 6, 7, -1 };
    SctCellSearchState state;
    self->m_cells[arg->m_startCellId].m_edgeOrder = edgeOrder;
    state.m_in.m_count = 1;
    SctGroup **groupPtr = &arg->m_groupPath->m_groups[1];
    state.m_in.m_ids.m_cells[0] = arg->m_startCellId;

    int found = 1;
    int i = 1;
    while (i < arg->m_groupPath->m_count) {
        i++;
        state.m_groupId = (*groupPtr)->m_id;
        groupPtr++;
        if (sctLayerSearchToGroup(self, &state) == 0) {
            found = 0;
            break;
        }
        state.m_in.m_ids = state.m_out.m_ids;
        state.m_in.m_count = state.m_out.m_count;
    }

    if (found != 0) {
        state.m_endCellId = arg->m_endCellId;
        sctLayerSearchToCell(self, &state);
    }

    arg->m_outPath->m_num = 1;
    SctCell *cell;
    for (cell = &self->m_cells[state.m_endCellId]; cell->m_id != arg->m_startCellId; cell = &self->m_cells[cell->m_prev]) {
        arg->m_outPath->m_num++;
    }

    cell = &self->m_cells[state.m_endCellId];
    for (i = arg->m_outPath->m_num - 1; i >= 0; i--) {
        arg->m_outPath->m_cells[i] = cell;
        cell = &self->m_cells[cell->m_prev];
    }
}

extern "C" int sctLayerSearchToGroup(SctLayer *self, SctCellSearchState *state)
{
    int lists[2][32];
    int counts[2];
    int *count = counts;
    SctCell *best = 0;

    memset(count, 0, sizeof(counts));
    memcpy(lists, &state->m_in, state->m_in.m_count * 4);
    count[0] = state->m_in.m_count;
    state->m_out.m_count = 0;

    int current = 0;
    do {
        int nodeIdx = 0;
        if (counts[current] > 0) {
            do {
                SctCell *node = &self->m_cells[lists[current][nodeIdx]];
                const int *edges = node->m_edgeOrder;
                if (*edges != -1) {
                    do {
                        int edge = *edges;
                        int next = node->m_neighbor[edge];
                        if (next != -1) {
                            SctCell *other = &self->m_cells[next];
                            int group = other->m_groupId;
                            if (group == node->m_groupId || group == state->m_groupId) {
                                int flags = other->m_searchFlg;
                                int visited = flags & 0x80000000;
                                if (visited == 0 || !(other->m_dist <= node->m_dist + node->m_edgeCost[edge])) {
                                    if (other->m_flags & 4) {
                                        other->m_searchFlg = flags | 0x80000000;
                                        if (best == 0 || node->m_dist < best->m_dist) {
                                            best = node;
                                        }
                                    } else {
                                        if (group == state->m_groupId) {
                                            if (visited == 0) {
                                                state->m_out.m_ids.m_cells[state->m_out.m_count++] = other->m_id;
                                            }
                                            goto update_node;
                                        }
                                        int i;
                                        for (i = 0; i < counts[current]; i++) {
                                            if (lists[current][i] == other->m_id) {
                                                break;
                                            }
                                        }
                                        if (i >= counts[current]) {
                                            current ^= 1;
                                            for (i = 0; i < counts[current]; i++) {
                                                if (lists[current][i] == other->m_id) {
                                                    break;
                                                }
                                            }
                                            if (i == counts[current]) {
                                                lists[current][i] = other->m_id;
                                                counts[current] = i + 1;
                                            }
                                            current ^= 1;
update_node:
                                            other->m_searchFlg |= 0x80000000;
                                            other->m_dist = node->m_dist + node->m_edgeCost[*edges];
                                            other->m_prev = node->m_id;
                                            other->m_edgeOrder = s_wrdEdgeOrderTable[*edges];
                                        }
                                    }
                                }
                            }
                        }
                        edges++;
                    } while (*edges != -1);
                }
                nodeIdx++;
            } while (nodeIdx < counts[current]);
        }
        counts[current] = 0;
        current ^= 1;
    } while (counts[current] > 0);

    if (state->m_out.m_count > 0) {
        return 1;
    }
    state->m_endCellId = best->m_id;
    return 0;
}

extern "C" int sctLayerSearchToCell(SctLayer *self, SctCellSearchState *theState)
{
    int list[2][32];
    int num[2];
    int i;
    int cellIdx;
    SctCell *cell;

    int *pNum = num;
    memset(pNum, 0, sizeof(num));
    memcpy(list, &theState->m_in, theState->m_in.m_count * 4);
    pNum[0] = theState->m_in.m_count;
    theState->m_out.m_count = 0;
    SctCell *best = 0;
    int cur = 0;
    int reached = 0;
    do {
        for (cellIdx = 0; cellIdx < num[cur]; cellIdx++) {
            cell = &self->m_cells[list[cur][cellIdx]];
            if (cell->m_id == theState->m_endCellId) {
                reached = 1;
                continue;
            }
            for (const int *edge = cell->m_edgeOrder; *edge != -1; edge++) {
                if (cell->m_neighbor[*edge] == -1) {
                    continue;
                }
                SctCell *next = &self->m_cells[cell->m_neighbor[*edge]];
                if (next->m_groupId != cell->m_groupId) {
                    continue;
                }
                if ((next->m_searchFlg & 0x80000000) && next->m_dist <= cell->m_dist + cell->m_edgeCost[*edge]) {
                    continue;
                }
                next->m_searchFlg |= 0x80000000;
                next->m_dist = cell->m_dist + cell->m_edgeCost[*edge];
                next->m_prev = cell->m_id;
                next->m_edgeOrder = s_wrdEdgeOrderTable[*edge];
                if (next->m_flags & 4) {
                    if (best == 0 || cell->m_dist < best->m_dist) {
                        best = cell;
                    }
                    if (next->m_id == theState->m_endCellId) {
                        break;
                    }
                    continue;
                }
                if (next->m_id == theState->m_endCellId) {
                    reached = 1;
                    break;
                }
                for (i = 0; i < num[cur]; i++) {
                    if (list[cur][i] == next->m_id) {
                        break;
                    }
                }
                if (i < num[cur]) {
                    continue;
                }
                cur ^= 1;
                for (i = 0; i < num[cur]; i++) {
                    if (list[cur][i] == next->m_id) {
                        break;
                    }
                }
                if (i == num[cur]) {
                    list[cur][num[cur]++] = next->m_id;
                }
                cur ^= 1;
            }
        }
        num[cur] = 0;
        cur ^= 1;
    } while (num[cur] > 0);
    if (reached) {
        return 1;
    }
    if (best != 0) {
        theState->m_endCellId = best->m_id;
    } else {
        cell = &self->m_cells[theState->m_in.m_ids.m_cells[0]];
        for (cellIdx = 1; cellIdx < theState->m_in.m_count; cellIdx++) {
            if (self->m_cells[theState->m_in.m_ids.m_cells[cellIdx]].m_dist < cell->m_dist) {
                cell = &self->m_cells[theState->m_in.m_ids.m_cells[cellIdx]];
            }
        }
        theState->m_endCellId = cell->m_id;
    }
    return 0;
}

static inline float sctCellHeight(const SctCell *cell, const float *pos)
{
    float y = 100000.0f;
    unsigned int slope = cell->m_flags & 0xA;

    switch (slope) {
    case 0:
        y = cell->m_y0;
        break;
    case 2:
        y = cell->m_yZ + (cell->m_y0 - cell->m_yZ) * (pos[2] - cell->m_rect[1]) / (cell->m_rect[3] - cell->m_rect[1]);
        break;
    case 8:
        y = cell->m_yX + (cell->m_y0 - cell->m_yX) * (pos[0] - cell->m_rect[0]) / (cell->m_rect[2] - cell->m_rect[0]);
        break;
    case 10:
        y = cell->m_yZ + (cell->m_y0 - cell->m_yZ) * (pos[2] - cell->m_rect[1]) / (cell->m_rect[3] - cell->m_rect[1]);
        y += (cell->m_y0 - cell->m_yX) * (pos[0] - cell->m_rect[0]) / (cell->m_rect[2] - cell->m_rect[0]);
        break;
    }
    return y;
}

extern "C" float sctLayerGetHeight(float margin, SctLayer *self, int cellId, const float *pos)
{
    if (sctLayerIsInCell(self, cellId, pos, margin) == 0) {
        return 100000.0f;
    }
    return sctCellHeight(&self->m_cells[cellId], pos);
}

extern "C" int sctLayerFindNeighbor(SctLayer *self, int cellId, const float *pos, float tolY)
{
    SctCell *cell = &self->m_cells[cellId];
    int i;

    for (i = 0; i < 8; i++) {
        int neighborId = cell->m_neighbor[i];
        if (neighborId != -1) {
            if (sctLayerIsOnCell(self, &self->m_cells[neighborId], pos, tolY, 0.0f) != 0) {
                return cell->m_neighbor[i];
            }
        }
    }
    return -1;
}

// SctLayer::clearGroupMarks stays extern "C" under its GCC 2 mangled name: as
// a member declared in unk/WrdSrv.h next to SctGroup::relocate, it made
// ee-gcc 2.96 compile matched code in mnu/mnuSelectLanguage.cpp differently
// (main 63c098ca, 2026-12-13).
extern "C" void clearGroupMarks__8SctLayer(SctLayer *self)
{
    int i;
    SctGroup *grp = self->m_groups;

    for (i = 0; i < self->m_layer->m_groupNum; i++) {
        grp->m_flags &= 0x7FFFFFFF;
        grp++;
    }
}

extern "C" void sctLayerClearMarks(SctLayer *self, SctGroupPath *path)
{
    int i;
    int j;

    if (path == 0) {
        register SctCell *cell PS2_REG("$6") = self->m_cells;
        for (i = 0; i < self->m_layer->m_cellNum; i++) {
            cell->m_searchFlg &= 0x7FFFFFFF;
            cell++;
        }
    } else {
        register SctGroup **groupPtr PS2_REG("$4") = path->m_groups;
        for (i = 0; i < path->m_count; i++) {
            register SctCell *cell PS2_REG("$6") = (*groupPtr)->m_cells;
            for (j = 0; j < (*groupPtr)->m_cellNum; j++) {
                cell->m_searchFlg &= 0x7FFFFFFF;
                cell++;
            }
            groupPtr++;
        }
    }
}

struct SctRayEdge {
    int m_axis;
    int m_other;
    int m_boundary;
    int m_low;
    int m_high;
};

struct SctRayTable {
    SctRayEdge m_edges[4];
};

extern const SctRayTable c_sctRayTable;

extern "C" int sctLayerIsLineClear(SctLayer *self, const float *startPos, const float *endPos, float tolY)
{
    SctCell *node = sctLayerFindCell(self, startPos, 0, tolY);
    SctCell *end = sctLayerFindCell(self, endPos, 0, tolY);

    if (node == 0 || end == 0) {
        return 0;
    }

    SctRayTable table = c_sctRayTable;
    int order[2];
    float delta[4];

    float endX = endPos[0];
    float startX = startPos[0];
    float endZ = endPos[2];
    float startZ = startPos[2];
    delta[0] = endX - startX;
    delta[2] = endZ - startZ;

    order[0] = (startX <= endX) ? 1 : 3;
    order[1] = (startZ <= endZ) ? 0 : 2;

    float absDeltaZ = delta[2];
    if (absDeltaZ < 0.0f) {
        absDeltaZ = -absDeltaZ;
    }
    int i;
    if (delta[0] < 0.0f) {
        if (-delta[0] < absDeltaZ) {
            goto swap_order;
        }
    } else if (delta[0] < absDeltaZ) {
swap_order:
        i = order[0];
        order[0] = order[1];
        order[1] = i;
    }

    for (;;) {
        if (node->m_flags & 4) {
            return 0;
        }

        for (i = 0; i < 2; i++) {
            SctRayEdge *edge = &table.m_edges[order[i]];
            float edgeHit = (node->m_rect[edge->m_boundary] - startPos[edge->m_axis]) / delta[edge->m_axis];
            if (edgeHit >= 1.0f) {
                i = 2;
                break;
            }
            int other = edge->m_other;
            edgeHit = startPos[other] + delta[other] * edgeHit;
            if (node->m_rect[edge->m_low] <= edgeHit && edgeHit <= node->m_rect[edge->m_high]) {
                break;
            }
        }

        if (i == 2) {
            return node->m_id == end->m_id;
        }

        int next = node->m_neighbor[order[i]];
        if (next == -1) {
            return 0;
        }
        node = &self->m_cells[next];
    }
}

extern "C" SctArea *sctLayerFindArea(SctLayer *self, const char *name)
{
    int i;

    for (i = 0; i < self->m_layer->m_areaNum; i++) {
        if (strcmp(self->m_areas[i].m_name, name) == 0) {
            return &self->m_areas[i];
        }
    }
    return 0;
}

extern "C" void sctLayerSetFlags(SctLayer *self, const char *name, int mask)
{
    SctArea *area = sctLayerFindArea(self, name);
    int i;

    if (area != 0) {
        for (i = 0; i < area->m_cellNum; i++) {
            area->m_cells[i]->m_flags |= mask;
        }
    }
}

extern "C" void sctLayerClearFlags(SctLayer *self, const char *name, int mask)
{
    SctArea *area = sctLayerFindArea(self, name);
    int i;

    if (area != 0) {
        for (i = 0; i < area->m_cellNum; i++) {
            area->m_cells[i]->m_flags &= ~mask;
        }
    }
}

extern "C" void __6WrdSrv(WrdSrv *self)
{
    self->m_vtbl = _vt$6WrdSrv;
    self->m_flags = 0;
    self->m_data = 0;
    self->m_idTable = 0;
    self->m_rooms = 0;
    self->m_states = 0;
}

extern const SctRayTable c_sctRayTable = {
    {
        { 2, 0, 3, 0, 2 },
        { 0, 2, 2, 1, 3 },
        { 2, 0, 1, 0, 2 },
        { 0, 2, 0, 1, 3 },
    }
};

WrdSrv::~WrdSrv()
{
    m_vtbl = _vt$6WrdSrv;
    wrdFree(this);
}

INCLUDE_RODATA("asm/nonmatchings/unk/WrdSrv", D_002F3118);

extern "C" int wrdLoad(WrdSrv *self, int idx)
{
    char buf[0x800];

    if (idx == 99) {
        return 1;
    }

    FileReader reader;
    FileReadReq req;
    req.init();
    req.m_name = "data/wrd/WRD.BIN";
    req.m_unk08 = 1;
    req.m_closeOnEnd = 1;
    req.m_size = sizeof(buf);
    req.m_seekMode = 0;
    req.m_offset = 0;
    req.m_buf = buf;
    req.m_state = 0;
    reader.beginRead(&req, 0);

    BedPfh pfh;
    char name[16];
    sprintf(name, "%03d", idx);
    pfh.setTop(buf);
    int fileIdx = pfh.getIndex(name);
    int fileSize = pfh.getFileSize(fileIdx);
    void *data = g_bedMemory.alloc(fileSize, -1);

    req.init();
    req.m_name = "data/wrd/WRD.BIN";
    req.m_unk08 = 1;
    req.m_seekMode = 0;
    req.m_offset = pfh.getFileOffset(fileIdx);
    req.m_size = fileSize;
    req.m_closeOnEnd = 1;
    req.m_buf = data;
    req.m_state = 0;
    reader.beginRead(&req, 0);

    if (wrdSetData(self, (WrdHeader *)data, 1) == 0) {
        g_bedMemory.free(data);
        return 0;
    }
    return 1;
}

extern "C" int wrdSetData(WrdSrv *self, WrdHeader *hdr, int copy)
{
    register int i PS2_REG("$7");
    WrdRoom *room;

    wrdFree(self);
    self->m_states = (WrdRoomState *)g_bedMemory.alloc(hdr->m_roomNum * sizeof(WrdRoomState), -1);
    memset(self->m_states, 0, hdr->m_roomNum * sizeof(WrdRoomState));
    if (copy != 0) {
        void *buf = g_bedMemory.alloc(hdr->m_size, -1);
        memcpy(buf, hdr, hdr->m_size);
        self->m_data = (WrdHeader *)buf;
        self->m_flags |= 2;
    } else {
        self->m_data = hdr;
    }

    WrdHeader *data = self->m_data;
    WrdRoom **idTable = (WrdRoom **)(data + 1);         // right after the header
    self->m_idTable = idTable;
    self->m_rooms = (WrdRoom *)(idTable + ((data->m_idTableNum + 3) / 4) * 4);   // the table padded to 4 entries

    if (data->m_flags & 1) {
        data->m_flags &= 0xFFFE;
        for (i = 0; i < self->m_data->m_idTableNum; i++) {
            int off = (int)self->m_idTable[i];
            if (off != 0) {
                self->m_idTable[i] = (WrdRoom *)(off + (int)self->m_data);
            }
        }
        room = self->m_rooms;
        for (i = 0; i < self->m_data->m_roomNum; i++) {
            if (room->m_name != 0) {
                room->m_name = (const char *)((int)room->m_name + (int)self->m_data);
            }
            if (room->m_strings[0] != 0) {
                room->m_strings[0] = (const char *)((int)room->m_strings[0] + (int)self->m_data);
            }
            if (room->m_strings[1] != 0) {
                room->m_strings[1] = (const char *)((int)room->m_strings[1] + (int)self->m_data);
            }
            if (room->m_strings[2] != 0) {
                room->m_strings[2] = (const char *)((int)room->m_strings[2] + (int)self->m_data);
            }
            if (room->m_strings[3] != 0) {
                room->m_strings[3] = (const char *)((int)room->m_strings[3] + (int)self->m_data);
            }
            if (room->m_neighbors != 0) {
                room->m_neighbors = (int *)((int)room->m_neighbors + (int)self->m_data);
            }
            room++;
        }
    }

    room = self->m_rooms;
    for (i = 0; i < self->m_data->m_roomNum; i++) {
        room->m_state = &self->m_states[i];
        room++;
    }
    return 1;
}

extern "C" void wrdFree(WrdSrv *self)
{
    if (self->m_states != 0) {
        g_bedMemory.free(self->m_states);
        self->m_states = 0;
    }
    if (self->m_flags & 2) {
        if (self->m_data != 0) {
            g_bedMemory.free(self->m_data);
        }
    }
    self->m_data = 0;
    self->m_rooms = 0;
    self->m_idTable = 0;
    self->m_flags = 0;
}

extern "C" WrdRoom *wrdGetRoom(WrdSrv *self, int id)
{
    if (self->m_data == 0) {
        return 0;
    }
    if (id < 0 || id >= self->m_data->m_idTableNum) {
        return 0;
    }
    return self->m_idTable[id];
}

extern "C" WrdRoom *wrdFindRoom(WrdSrv *self, const char *name)
{
    if (self->m_data == 0) {
        return 0;
    }
    WrdRoom *room = self->m_rooms;
    int len = strlen(name);
    int i;

    for (i = 0; i < self->m_data->m_roomNum; i++) {
        if (memcmp(room->m_name, name, len) == 0 && (int)strlen(room->m_name) == len) {
            return room;
        }
        room++;
    }
    return 0;
}

extern "C" void wrdRoomToWorld(WrdSrv *self, float *out, int roomId, const float *localPos)
{
    if (self->m_data != 0) {
        WrdRoom *room = wrdGetRoom(self, roomId);
        out[0] = room->m_origin[0] + localPos[0];
        out[1] = room->m_origin[1] + localPos[1];
        out[2] = room->m_origin[2] + localPos[2];
    }
}

extern "C" void wrdWorldToRoom(WrdSrv *self, float *out, const float *worldPos, int roomId)
{
    if (self->m_data != 0) {
        WrdRoom *room = wrdGetRoom(self, roomId);
        out[0] = worldPos[0] - room->m_origin[0];
        out[1] = worldPos[1] - room->m_origin[1];
        out[2] = worldPos[2] - room->m_origin[2];
    }
}

extern "C" void wrdClearMarks(WrdSrv *self);   // below: clears every room's path state
// The shortest room path from in1 to in2 (a breadth-first walk over the
// rooms' neighbours), into theOut from in1's end; 0 when there is none.
extern "C" int wrdFindRoomPath(WrdSrv *self, int theStart, int theEnd, WrdRoomPath *theOut)
{
    int list[2][64];
    int num[2];
    int i;

    if (wrdGetRoom(self, theStart) == 0) {
        return 0;
    }
    if (wrdGetRoom(self, theEnd) == 0) {
        return 0;
    }
    if (theStart == theEnd) {
        theOut->m_rooms[0] = wrdGetRoom(self, theEnd);
        theOut->m_count = 1;
        return 1;
    }
    int *pNum = num;
    memset(pNum, 0, sizeof(num));
    int cur = 0;
    int limit = self->m_data->m_roomNum + 1;
    wrdClearMarks(self);
    WrdRoom *room = wrdGetRoom(self, theEnd);
    room->m_state->m_flags |= 1;
    room->m_state->m_dist = 0;
    list[cur][0] = theEnd;
    pNum[cur] = 1;
    while (num[cur] > 0) {
        for (int roomIdx = 0; roomIdx < num[cur]; roomIdx++) {
            room = wrdGetRoom(self, list[cur][roomIdx]);
            if (room->m_id != theStart && room->m_state->m_dist < limit) {
                for (int k = 0; k < room->m_neighborNum; k++) {
                    WrdRoom *next = wrdGetRoom(self, room->m_neighbors[k]);
                    if ((next->m_state->m_flags & 1) == 0 || room->m_state->m_dist + 1 < next->m_state->m_dist) {
                        for (i = 0; i < num[cur]; i++) {
                            if (list[cur][i] == next->m_id) {
                                break;
                            }
                        }
                        if (i < num[cur]) {
                            continue;
                        }
                        next->m_state->m_flags |= 1;
                        next->m_state->m_dist = room->m_state->m_dist + 1;
                        next->m_state->m_prev = room->m_id;
                        if (next->m_id == theStart) {
                            limit = next->m_state->m_dist;
                            break;
                        }
                        cur ^= 1;
                        for (i = 0; i < num[cur]; i++) {
                            if (list[cur][i] == next->m_id) {
                                break;
                            }
                        }
                        if (i == num[cur]) {
                            list[cur][num[cur]++] = next->m_id;
                        }
                        cur ^= 1;
                    }
                }
            }
        }
        num[cur] = 0;
        cur ^= 1;
    }
    if (self->m_data->m_roomNum < limit) {
        return 0;
    }
    theOut->m_count = 0;
    room = wrdGetRoom(self, theStart);
    while (room->m_id != theEnd) {
        theOut->m_rooms[theOut->m_count++] = room;
        room = wrdGetRoom(self, room->m_state->m_prev);
    }
    theOut->m_rooms[theOut->m_count++] = room;
    return 1;
}

extern "C" void wrdClearMarks(WrdSrv *self)
{
    WrdRoomState *roomState = self->m_states;
    int i;

    for (i = 0; i < self->m_data->m_roomNum; i++) {
        roomState->m_flags &= ~1;
        roomState++;
    }
}

extern "C" void wrdSrvInitTerm(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init == 1) {
            __6WrdSrv(&g_wrdSrv);
        }
        if (init == 0) {
            g_wrdSrv.~WrdSrv();
        }
    }
}

extern "C" void wrdSrvStaticCtor()
{
    wrdSrvInitTerm(1, 0xFFFF);
}

extern "C" void wrdSrvStaticDtor()
{
    wrdSrvInitTerm(0, 0xFFFF);
}

INCLUDE_RODATA("asm/nonmatchings/unk/WrdSrv", D_002F3148);

