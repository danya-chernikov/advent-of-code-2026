#include <iostream>
#include <algorithm>
#include <iterator>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <map>

constexpr int VEC_SIZE = 64;

using ull = unsigned long long;

bool comp(std::pair<int, int>&a, std::pair<int, int>&b)
{
	return a.second < b.second;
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

	std::vector<int> v;
	v.reserve(VEC_SIZE);

	std::map<int, int> m{};

	int n;
	std::string line;
	while (std::getline(in, line))
	{
		std::stringstream ss;
		ss << line;
		ss >> n;
		v.push_back(n);
	}

	std::sort(v.begin(), v.end());

	/*int cnt = 1;
	for (std::vector<int>::iterator it = v.begin();
			it != v.end() - 1; ++it)
	{
		while (it != v.end() - 1 && *it == *(it + 1))
		{
			++cnt;
			++it;
		}
		m.insert(std::make_pair(*it, cnt));
		cnt = 1;
	}*/

	size_t cnt = 1;
	for (size_t i = 0; i < v.size(); ++i)
	{
		while (i < v.size() - 1 && v[i] == v[i + 1])
		{
			++cnt;
			++i;
		}
		m.insert(std::make_pair(v[i], cnt));
		cnt = 1;
	}


	for (const auto &i : m)
		std::cout << i.first << ' ' << i.second << '\n';
	std::cout << '\n';

	std::vector< std::pair<int, int> > v2(m.begin(), m.end());
	std::sort(v2.begin(), v2.end(), comp);

	std::cout << '\n';
	for (const auto &i : v2)
		std::cout << i.first << ' ' << i.second << std::endl;

	std::cout << "Contraptions: " << v2[v2.size() - 3].first << std::endl;
	std::cout << "Gizmos: " << v2[v2.size() - 2].first << std::endl;
	std::cout << "Apparatuses: " << v2[v2.size() - 1].first << std::endl;

	ull res = v2[v2.size() - 3].first
			* v2[v2.size() - 2].first
			* v2[v2.size() - 1].first;

	std::cout << "Product of the three most often appeared IDs: " << res << std::endl;

	return 0;
}
