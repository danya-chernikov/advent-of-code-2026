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

bool is_direct_square(const std::vector< std::vector<char> > &m,
		coord *left_corner, const size_t &edge_len);

void count_rotated_squares(const std::vector< std::vector<char> > &m,
		const size_t &width, const size_t &height,
		const size_t &x, const size_t &y, ull &square_cnt);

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
				// `el` = edge length
				for (size_t el = 1; x + el < width && y + el < height; ++el)
				{
					c.x = x;
					c.y = y;
					if (is_direct_square(m, &c, el))
						++square_cnt;
				}
				count_rotated_squares(m, width, height, x, y, square_cnt);
			}
		}
	}

	std::cout << "The map contains " << square_cnt << " squares\n";
	
	return 0;
}

bool is_direct_square(const std::vector< std::vector<char> > &m,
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

void count_rotated_squares(const std::vector< std::vector<char> > &m,
		const size_t &width, const size_t &height,
		const size_t &x, const size_t &y, ull &square_cnt)
{
	// Let's check if there are any rotated squares
	for (size_t x_step = 1; x + x_step < width; ++x_step)
	{
		for (size_t y_step = 1; y + y_step < height; ++y_step)
		{
			if (m[y + y_step][x + x_step] == '#') // Maybe we've found a square side?
			{
				size_t vert2_x = x + x_step;
				size_t vert2_y = y + y_step;
				// Let's check another three 3 sides
				if (vert2_y + x_step < height && static_cast<int>(vert2_x) - static_cast<int>(y_step) >= 0
						&& m[vert2_y + x_step][vert2_x - y_step] == '#')
				{
					size_t vert3_x = vert2_x - y_step;
					size_t vert3_y = vert2_y + x_step;
					if (static_cast<int>(vert3_x) - static_cast<int>(x_step) >= 0
						&& static_cast<int>(vert3_y) - static_cast<int>(y_step) >= 0
						&& m[vert3_y - y_step][vert3_x - x_step] == '#')
					{
						size_t vert4_y = vert3_y - y_step;
						size_t vert4_x = vert3_x - x_step;
						if (vert4_x + y_step == x && vert4_y - x_step == y)
						{
							// Square has been closed
							++square_cnt;	
						}
					}
				}

			} // if (m[y + y_step][x + x_step] == '#')

		} // for (size_t y_step = 1; y + y_step < height; ++y_step)

	} // for (size_t x_step = 1; x + x_step < width; ++x_step)

}
