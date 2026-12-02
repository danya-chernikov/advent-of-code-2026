#include <iostream>
#include <fstream>
#include <string>

using ull = unsigned long long;

size_t dist(char cur_col, char desired_col);
size_t get_pos_by_color(char color);

constexpr std::string way = "roygbv";
constexpr size_t way_len = way.length();

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr << "Usage: " << argv[0] << " <input_file>\n";
		return 1;
	}

	std::ifstream in(argv[1]);
	if (!in.is_open())
	{
		std::cerr << "Sorry bud, could not open the input file :(\n";
		return 1;
	}

	std::string prog;
	std::getline(in, prog);

	ull total_dist = 0ULL;
	char cur_col = 'r'; // We always start with 'r'
	for (size_t i = 0; i < prog.length(); ++i)
	{
		total_dist += dist(cur_col, prog[i]);
		cur_col = prog[i]; // Yes, we've found the color
	}

	std::cout << "Total distance is " << total_dist << '\n';

	in.close();
	return 0;
}

size_t dist(char cur_col, char desired_col)
{
	if (cur_col == desired_col)
		return way_len;

	size_t start_pos = get_pos_by_color(cur_col);

	size_t dist = 0;
	size_t cur_pos = start_pos;
	while (way[cur_pos] != desired_col) // Anyway the searched color will be found
	{
		++dist;
		++cur_pos;
		if (cur_pos == way_len)
			cur_pos = 0; // Start from the first symbol of the way
	}
	return dist;
}

/* Returns `way_len` to indicate an error */
size_t get_pos_by_color(char color)
{
	switch(color)
	{
		case 'r': return 0;
		case 'o': return 1;
		case 'y': return 2;
		case 'g': return 3;
		case 'b': return 4;
		case 'v': return 5;
	}
	return way_len;
}
