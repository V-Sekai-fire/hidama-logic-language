// closure_gate - transitive closure by semi-naive evaluation, its join step the Lean-emitted `expand`
// kernel on a Vulkan device, against an independent search from every node. The planted kernel (each
// row one edge short) must give a different closure.
//
//   closure_gate <spirv dir> [nodes] [edges] [seed]      RELATION_GPU=<name substring> picks the device
#include "VulkanCompute.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <utility>
#include <vector>

namespace {

using Pair = std::pair<uint32_t, uint32_t>;

std::vector<Pair> randomGraph(uint32_t nodes, uint32_t edges, uint64_t seed) {
	std::vector<Pair> graph;
	uint64_t state = seed * 6364136223846793005ull + 1442695040888963407ull;
	auto next = [&] {
		state = state * 6364136223846793005ull + 1442695040888963407ull;
		return (uint32_t)(state >> 33);
	};
	for (uint32_t i = 0; i + 1 < nodes; i += 7) // a long chain, so the fixed point takes many rounds
		graph.push_back({ i, i + 1 });
	while (graph.size() < edges)
		graph.push_back({ next() % nodes, next() % nodes });
	std::sort(graph.begin(), graph.end());
	graph.erase(std::unique(graph.begin(), graph.end()), graph.end());
	return graph;
}

std::vector<Pair> referenceClosure(uint32_t nodes, std::vector<Pair> const& graph) {
	std::vector<std::vector<uint32_t>> next(nodes);
	for (auto [from, to] : graph)
		next[from].push_back(to);
	std::vector<Pair> closure;
	for (uint32_t start = 0; start < nodes; start++) {
		std::vector<char> seen(nodes, 0);
		std::vector<uint32_t> stack(next[start].begin(), next[start].end());
		while (!stack.empty()) {
			uint32_t node = stack.back();
			stack.pop_back();
			if (seen[node])
				continue;
			seen[node] = 1;
			closure.push_back({ start, node });
			for (uint32_t to : next[node])
				stack.push_back(to);
		}
	}
	std::sort(closure.begin(), closure.end());
	return closure;
}

struct Result {
	std::vector<Pair> closure;
	int rounds = 0;
	double milliseconds = 0;
};

Result gpuClosure(relation_gpu::Device& device, relation_gpu::Kernel& expand, uint32_t nodes, std::vector<Pair> const& graph) {
	auto start = std::chrono::steady_clock::now();
	std::vector<uint32_t> rowStart(nodes + 1, 0), edgeDestination;
	for (auto [from, to] : graph)
		rowStart[from + 1]++;
	for (uint32_t i = 0; i < nodes; i++)
		rowStart[i + 1] += rowStart[i];
	for (auto [from, to] : graph)
		edgeDestination.push_back(to);
	auto upload = [&](std::vector<uint32_t> const& values) {
		relation_gpu::Buffer buffer = device.makeBuffer(values.size() * 4);
		std::memcpy(buffer.mapped, values.data(), values.size() * 4);
		return buffer;
	};
	relation_gpu::Buffer rows = upload(rowStart), destinations = upload(edgeDestination);
	Result result;
	result.closure = graph;
	std::vector<Pair> delta = graph;
	while (!delta.empty()) {
		std::vector<uint32_t> sizes{ (uint32_t)delta.size() }, deltaSource, deltaDestination, outputOffset;
		uint32_t total = 0;
		for (auto [from, to] : delta) {
			deltaSource.push_back(from);
			deltaDestination.push_back(to);
			outputOffset.push_back(total);
			total += rowStart[to + 1] - rowStart[to];
		}
		relation_gpu::Buffer sizeBuffer = upload(sizes), sourceBuffer = upload(deltaSource),
		                     destinationBuffer = upload(deltaDestination), offsetBuffer = upload(outputOffset);
		relation_gpu::Buffer outSource = device.makeBuffer(total * 4ull), outDestination = device.makeBuffer(total * 4ull);
		std::memset(outSource.mapped, 0xff, outSource.size); // poison: a slot the kernel skips shows up
		std::memset(outDestination.mapped, 0xff, outDestination.size);
		expand.dispatch({ &sizeBuffer, &sourceBuffer, &destinationBuffer, &rows, &destinations, &offsetBuffer, &outSource,
		                  &outDestination },
		                (uint32_t)delta.size());
		std::vector<Pair> produced;
		for (uint32_t i = 0; i < total; i++) {
			uint32_t from = ((uint32_t*)outSource.mapped)[i], to = ((uint32_t*)outDestination.mapped)[i];
			if (from < nodes && to < nodes)
				produced.push_back({ from, to });
		}
		for (relation_gpu::Buffer* buffer :
		     { &sizeBuffer, &sourceBuffer, &destinationBuffer, &offsetBuffer, &outSource, &outDestination })
			device.freeBuffer(*buffer);
		std::sort(produced.begin(), produced.end());
		produced.erase(std::unique(produced.begin(), produced.end()), produced.end());
		std::vector<Pair> fresh, merged;
		std::set_difference(produced.begin(), produced.end(), result.closure.begin(), result.closure.end(),
		                    std::back_inserter(fresh));
		std::set_union(result.closure.begin(), result.closure.end(), fresh.begin(), fresh.end(), std::back_inserter(merged));
		result.closure.swap(merged);
		delta.swap(fresh);
		result.rounds++;
	}
	device.freeBuffer(rows);
	device.freeBuffer(destinations);
	result.milliseconds = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
	return result;
}

} // namespace

int main(int argc, char** argv) {
	if (argc < 2) {
		std::fprintf(stderr, "usage: %s <spirv dir> [nodes] [edges] [seed]\n", argv[0]);
		return 2;
	}
	std::string directory = argv[1];
	uint32_t nodes = argc > 2 ? (uint32_t)std::atoi(argv[2]) : 400;
	uint32_t edges = argc > 3 ? (uint32_t)std::atoi(argv[3]) : 600;
	uint64_t seed = argc > 4 ? std::strtoull(argv[4], nullptr, 10) : 1;
	relation_gpu::Device device;
	device.open(std::getenv("RELATION_GPU"));
	relation_gpu::Kernel expand, planted;
	expand.load(device, directory + "/expand.spv", 8);
	planted.load(device, directory + "/expand_planted.spv", 8);
	std::vector<Pair> graph = randomGraph(nodes, edges, seed);
	std::vector<Pair> reference = referenceClosure(nodes, graph);
	Result gpu = gpuClosure(device, expand, nodes, graph), again = gpuClosure(device, expand, nodes, graph);
	Result plantedResult = gpuClosure(device, planted, nodes, graph);
	bool same = gpu.closure == reference && again.closure == reference;
	bool caught = plantedResult.closure != reference;
	std::printf("device: %s\n", device.name.c_str());
	std::printf("graph: %u nodes, %zu edges; closure %zu pairs in %d rounds, %.2f ms\n",
	            nodes,
	            graph.size(),
	            reference.size(),
	            gpu.rounds,
	            gpu.milliseconds);
	std::printf("planted short rows: %zu pairs (%s)\n", plantedResult.closure.size(), caught ? "caught" : "NOT caught");
	std::printf(same && caught ? "RESULT: PASS the GPU closure equals the reference twice\n"
	                           : "RESULT: FAIL closure %s, planted %s\n",
	            same ? "equal" : "DIFFERS",
	            caught ? "caught" : "not caught");
	return same && caught ? 0 : 1;
}
