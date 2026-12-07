[[vk::binding(0, 0)]]
StructuredBuffer<uint> sizes;
[[vk::binding(1, 0)]]
StructuredBuffer<uint> deltaSource;
[[vk::binding(2, 0)]]
StructuredBuffer<uint> deltaDestination;
[[vk::binding(3, 0)]]
StructuredBuffer<uint> rowStart;
[[vk::binding(4, 0)]]
StructuredBuffer<uint> edgeDestination;
[[vk::binding(5, 0)]]
StructuredBuffer<uint> outputOffset;
[[vk::binding(6, 0)]]
RWStructuredBuffer<uint> outputSource;
[[vk::binding(7, 0)]]
RWStructuredBuffer<uint> outputDestination;

[shader("compute")] [numthreads(64, 1, 1)]
void main(uint3 thread : SV_DispatchThreadID) {
  uint i = thread.x;
  if ((i >= sizes[0u])) {
    return;
  }
  uint x = deltaSource[i];
  uint y = deltaDestination[i];
  uint first = rowStart[y];
  uint base = outputOffset[i];
  for (uint j = first; j < (rowStart[(y + 1u)] - 1u); ++j) {
    outputSource[(base + (j - first))] = x;
    outputDestination[(base + (j - first))] = edgeDestination[j];
  }
}
