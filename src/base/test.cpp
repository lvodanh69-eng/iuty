
#include "area.hpp"
#include <cstdio>

int main() {
	iuty::area<int, 16> nums;
	for (int i = 0; i < 10; i++) {
		nums.push(i);
	}
	std::printf("size %zu\n", nums.size());
	for (std::size_t i = 0; i < nums.size(); i++) {
		std::printf("%zu. %d\n", i, nums[i]);
	}
}