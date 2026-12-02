#include <iostream>
#include <utility>
#include <vector>

enum class position_value
{
	R,
	O,
	Y,
	G,
	B,
	V
};

using enum position_value;

class position
{
private:
	constexpr static auto size{ 6 };
	size_t unaligned_position{ 0 };
public:

	[[maybe_unused]] void next(const position_value next_position)
	{
		size_t current_position{ unaligned_position % size };
		ptrdiff_t expected_offset{ static_cast<ptrdiff_t>(next_position) - static_cast<ptrdiff_t>(current_position) };

		if (std::cmp_equal(static_cast<size_t>(next_position), current_position))
			unaligned_position += size;
		else if (expected_offset > 0)
			unaligned_position += static_cast<size_t>(next_position) - current_position;
		else
			unaligned_position += size - 1 - current_position + static_cast<size_t>(next_position) + 1;
	}

	[[maybe_unused]] void queue(const std::vector<position_value>& next_positions, const bool print_each_iteration = false)
	{
		if (print_each_iteration)
			std::cout << "Initial distance: " << unaligned_position << '\n';
		size_t previous_offset = unaligned_position;
		for (size_t i = 0; i < next_positions.size(); ++i)
		{
			next(next_positions[i]);
			if (print_each_iteration)
				std::cout << "Move [" << i << "]\tdistance: " << unaligned_position - previous_offset << '\n';
			previous_offset = unaligned_position;
		}
	}

	[[nodiscard]] size_t get_distance() const
	{
		return unaligned_position;
	}

	[[maybe_unused]] void reset_distance()
	{
		unaligned_position = 0;
	}
};

std::vector<position_value> stopvs(const std::string_view position_values)
{

	std::vector<position_value> out(position_values.size());

	for (size_t i = 0; i < position_values.size(); ++i)
	{
		auto pos = position_values[i];

		if (pos >= 'a' && pos <= 'z')
			pos += 'A' - 'a';

		switch (pos) {
		case 'R':
			out[i] = R;
			break;
		case 'O':
			out[i] = O;
			break;
		case 'Y':
			out[i] = Y;
			break;
		case 'G':
			out[i] = G;
			break;
		case 'B':
			out[i] = B;
			break;
		case 'V':
			out[i] = V;
			break;
		default:
			throw std::invalid_argument("Invalid argument passed!");
		}

	}
	return out;
}

int main()
{


	position p{};

	p.queue({ stopvs("yybboovybrybvvroyorobrbvyyvyobvbyooyryoybbbyyborybobrbyoyovbbrvybovybvroyyobbvrobbrovryvvbovybrvobbyyybovbyyyoyrobrroryrboboyrvyrbroyyvooroyooobyboovrbbbbbovobbyroobrovyrvyrybobyybyybvovooovyvrorbvbvbyoyvbovrooyvvyovyyvrbvvyboyrbrvbrovbovrbvvoooryyvvoooybyyvrryroybbbbovvrrbvboobvobvvvvooobvbyrovovboooyorrbvrvoooybyyvoovobbyvooybybbovrobbvrbboyybvbobvvyvvbrbybobybbrvvbbvbvyoobovvyboboyobboovoooboyoobbvobbbybbooyyovyyvovbvoyvrooyorobrbobboyobrybrooovyyrrboovbbbvryyorboyyyboyybbvbbvvrbrobyoooyovooyybooooybvobbbobvoyyrrobybvbybboybybybyyobovyorbobbvvvvbvrvvoyovovobvvoobyryrrvyybyvoyooyyoboyyvyoobvrrrvrybbrbbvbbyyvoyooyvobvbrvbobryrvobvvvooyvoryybbbbyroryoooybbvbrvrbvooroyoboobyvobvvvyybyvoroobyoyboooybrorbrbrrvbvoybrvovooyyoobbvbvvbvoovvbyborvovborbbbbbrbvbybovyyryvobrbyvyvbvryvrboybororobybybbbooybvbbvboyrbbbryboyvvybvbvyvvovybyyoyrrbrbvryovvbybovvobbvoyoobyoyvoyoybbybvbybyyobyorvvobybovvyvbroyororbybvvbyrbboyrovoyobbbb") }, true);

	std::cout << "total: " << p.get_distance() << '\n';

	return 0;
}