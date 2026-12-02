#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>
#include <map>

using ull = unsigned long long;

void count_all_dists(char cur_col, std::vector< std::vector<int> > &dists);
size_t dist(char cur_col, char desired_col);
size_t get_pos_by_color(char color);

constexpr std::string way = "roygbv";
constexpr size_t way_len = way.length();

bool comp(const std::vector<int> &a, const std::vector<int> &b)
{
	return a[1] > b[1];
}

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

	std::string new_prog = "";
	std::vector<int> f(prog.length(), 0);
	// if f[i] is 0 it means we still haven't included this
	// color into our new set of instructions `new_prog`.
	// Otherwise, if we've already used this color, f[i]
	// will be marked as 1
	
	ull total_dist = 0ULL;
	char cur_col = 'r'; // We always start with 'r'
	// Let's count all possible distances between
	// the current waypoint `cur_col` and all others
	size_t removed_cnt = 0; // counter of removed waypoints
	while (removed_cnt < prog.length()) // still there're waypoints left
	{
		// Contains all possible distances from the
		// current waypoint to all others
		std::vector< std::vector<int> > dists =
			{{'r', 0}, {'o', 0}, {'y', 0}, {'g', 0}, {'b', 0}, {'v', 0} };

		count_all_dists(cur_col, dists);

		// Let's sort distances
		//std::vector< std::pair<char, int> > v(dists.begin(), dists.end());
		std::sort(dists.begin(), dists.end(), comp);

		// Going from the longest distance to the shortest
		bool found = false;
		for (size_t c = 0; c < way_len; ++c) // color
		{
			// Let's try to check if the color v[i] exist
			// in the current instruction set
			for (size_t i = 0; i < prog.size(); ++i)
			{
				if (!f[i] && dists[c][0] == prog[i]) // found
				{
					found = true;
					f[i] = true;
					++removed_cnt;
					cur_col = prog[i];
					new_prog += prog[i];
					total_dist += dists[c][1];
					break;
				}
			}
			if (found)
				break;
		}

	} // while (removed_cnt < way_len)
	
	std::cout << "New program is:\n";
	std::cout << new_prog << '\n';

	std::cout << "\nTotal distance is " << total_dist << '\n';

	in.close();
	return 0;
}

void count_all_dists(char cur_col, std::vector< std::vector<int> > &dists)
{
	dists[0][1] = dist(cur_col, dists[0][0]);
	dists[1][1] = dist(cur_col, dists[1][0]);
	dists[2][1] = dist(cur_col, dists[2][0]);
	dists[3][1] = dist(cur_col, dists[3][0]);
	dists[4][1] = dist(cur_col, dists[4][0]);
	dists[5][1] = dist(cur_col, dists[5][0]);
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
