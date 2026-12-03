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

bool is_square(const std::vector< std::vector<char> > &m,
		coord *left_corner, const size_t &edge_len);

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

	std::vector< std::vector<char> > m;
	std::string line;
	size_t row_cnt = 0;
	while (std::getline(in, line))
	{
		m.push_back(std::vector<char>(line.begin(), line.end()));
		++row_cnt;
	}

	for (size_t i = 0; i < row_cnt; ++i)
	{
		for (size_t q = 0; q < m[i].size(); ++q)
			std::cout << m[i][q];
		std::cout << '\n';
	}

	ull square_cnt = 0ULL;
	size_t &height = row_cnt;
	size_t width = m[0].size();
	coord c;
	for (size_t y = 0; y < height; ++y)
	{
		for (size_t x = 0; x < width; ++x)
		{
			if (m[y][x] == '#')
			{
				// Let's just try out all possible squares
				for (size_t el = 1; x + el < width && y + el < height; ++el)
				{
					c.x = x;
					c.y = y;
					if (is_square(m, &c, el))
						++square_cnt;
				}
			}
		}
	}

	std::cout << "The map contains " << square_cnt << " squares\n";
	
	return 0;
}

bool is_square(const std::vector< std::vector<char> > &m,
		coord *left_corner, const size_t &edge_len)
{
	if (m[left_corner->y][left_corner->x + edge_len] == '#'
			&& m[left_corner->y + edge_len][left_corner->x + edge_len] == '#'
			&& m[left_corner->y + edge_len][left_corner->x] == '#')
	{
		return true;
	}
	return false;
}
