#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <ranges>

using u64 = uint64_t;
using Pair = std::pair <uint64_t, uint64_t>;

int main(int argc, char** argv)
{
	std::unordered_map<u64, u64> IDs{};

	if (argc < 4)
	{
		std::cerr << "Please input at least 3 IDs\n";
		return -1;
	}

	for (int i = 1; i < argc; ++i)
	{
		int temp{};

		try
		{
			temp = std::stoi(argv[i]);
		}
		catch (std::invalid_argument& exc)
		{
			std::cerr << exc.what() << '\n';
			return -1;
		}
		catch (...)
		{
			std::cerr << "Threw exception\n";
			return -1;
		}

		IDs[temp]++;
	}

	std::vector<Pair> sorted(IDs.begin(), IDs.end());

	std::ranges::sort(sorted, std::ranges::greater(), &Pair::second);

	for (const auto& [key, val] : sorted)
		std::cout << key << ": " << val << '\n';

	std::cout << sorted[0].first * sorted[1].first * sorted[2].first << '\n';
	std::cout << sorted[sorted.size() - 3].first * sorted[sorted.size() - 2].first * sorted[sorted.size() - 1].first << '\n';

	return 0;
}