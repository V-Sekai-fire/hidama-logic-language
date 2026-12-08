// SPDX-License-Identifier: Apache-2.0
// vkr_flowrv <guest.elf>: run a compiled behavior-graph guest on FlowRV and print what it wrote.
#include "flowrv/FlowRV.h"
#include "flowrv/IIoDriver.h"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>
namespace {
struct NoIo : netphys::IIoDriver {
	uint64_t clock = 0;
	uint64_t now_us() override { return clock += 1000; }
	void entropy_feed(const uint8_t *, size_t) override {}
	void random_fill(uint8_t *p_r, size_t p_n) override {
		for (size_t i = 0; i < p_n; i++) {
			p_r[i] = 0;
		}
	}
	size_t udp_poll(uint32_t *, uint16_t *, uint8_t *, size_t) override { return 0; }
	void udp_send(uint32_t, uint16_t, const uint8_t *, size_t) override {}
};
} // namespace
int main(int argc, char **argv) {
	if (argc != 2) {
		fprintf(stderr, "usage: vkr_flowrv <guest.elf>\n");
		return 2;
	}
	std::ifstream f(argv[1], std::ios::binary);
	std::vector<uint8_t> elf((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
	netphys::FlowRV machine;
	if (!machine.loadElf(elf)) {
		fprintf(stderr, "vkr_flowrv: cannot load %s\n", argv[1]);
		return 2;
	}
	NoIo io;
	const bool done = machine.run(io, 4000000000ULL);
	fwrite(machine.capturedStdout.data(), 1, machine.capturedStdout.size(), stdout);
	if (!done) {
		fprintf(stderr,
				"vkr_flowrv: no clean exit (pc %llx, unimplemented %llu, last %llx, ecalls %llu)\n",
				(unsigned long long)machine.pc,
				(unsigned long long)machine.unimpl,
				(unsigned long long)machine.lastUnimpl,
				(unsigned long long)machine.ecalls);
		return 3;
	}
	return machine.exitCode;
}
