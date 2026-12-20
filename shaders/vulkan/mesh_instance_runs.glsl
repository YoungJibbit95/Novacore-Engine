// One bit per lane. A set link joins this lane to the immediately preceding
// visible lane. The original, uncompressed stream defines adjacency.
//
// GpuMeshDraws::draw marks every Count call, including limits and state
// changes. Only MeshInstanceBatch can extend a span across appends. A
// single append repeats one firstInstance across all its spatial ranges.
// Thus advancing firstInstance *within* a marked run proves binding 1 is
// active. A future producer must preserve this invariant or opt out.
//
// Key = (firstIndex, indexCount, vertexOffset bits, firstInstance).
// Zero indexCount denotes an invisible or inactive lane. No wraparound.
bool meshInstanceLink(uvec2 starts, uint lane, uvec4 prior, uvec4 next) {
    if (lane == 0u || (starts.x & 1u) == 0u ||
        (starts[lane / 32u] & (1u << (lane & 31u))) != 0u) return false;
    return next.y != 0u && prior.x == next.x && prior.y == next.y && prior.z == next.z &&
           next.w < 16384u && next.w != 0u && prior.w == next.w - 1u;
}

// For a head, the first clear bit strictly after it ends the instance
// interval. The shift in throughBit never reaches 32. No subgroup size
// assumptions and no reads of compacted command slots or earlier frames.
uint meshInstanceCount(uvec2 links, uint lane) {
    uint stops = ~links[lane / 32u] & ~throughBit(lane);
    if (stops != 0u) return uint(findLSB(stops)) - (lane & 31u);
    if (lane < 32u && links.y != 0xffffffffu) return 32u + uint(findLSB(~links.y)) - lane;
    return 64u - lane;
}
