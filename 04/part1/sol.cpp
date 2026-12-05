#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using ull = unsigned long long;

struct coord
{
	size_t x;
	size_t y;
};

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

	

	in.close();
	return 0;
}
