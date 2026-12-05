#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

#include <cmath>
#include <cstring>

#include "Button.h"

using u_char = unsigned char;

void append(ll &value, ll addend, ll ph = 0);
void multiply(ll &value, ll multiplier, ll ph = 0);
void divide(ll &value, ll divisor, ll ph = 0);
void replace(ll &value, ll replaceable, ll replacer);
void oct(ll &value, ll ph1 = 0, ll ph2 = 0);
void bksp(ll &value, ll ph1 = 0, ll ph2 = 0);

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
	
	std::string line;
	std::getline(in, line);
	
	std::cout << line << '\n';

	std::vector<Button> btns;

	for (std::string::size_type i = 0; i < line.size(); ++i)
	{
		if (line[i] == '[') // We've found a button
		{
			if (std::isdigit(line[i + 1]) && line[i + 2] == ']') // It may be an [A] or a [A->B]
			{
				btns.push_back(
					Button(APPEND,
						   static_cast<ll>(line[i + 1] - '0'),
						   &append)
					);
			}
			else if (std::isdigit(line[i + 1])
					&& line[i + 2] == '-' && line[i + 3] == '>'
					&& std::isdigit(line[i + 4])) // [A->B]
			{
				btns.push_back(
					Button(REPLACE,
						   static_cast<ll>(line[i + 1] - '0'),
						   static_cast<ll>(line[i + 4] - '0'),
						   &replace)
					);
			}
			else if (line[i + 1] == '*') // [*A]
			{
				btns.push_back(
					Button(MULTIPLY,
						   static_cast<ll>(line[i + 2] - '0'),
						   &multiply)
					);
			}
			else if (line[i + 1] == '/') // [/A]
			{
				btns.push_back(
					Button(DIVIDE,
						   static_cast<ll>(line[i + 2] - '0'),
						   &divide)
					);
			}
			else if (line[i + 1] == 'o' && line[i + 2] == 'c'
					&& line[i + 3] == 't') // [oct]
			{
				btns.push_back(Button(OCT, &oct));
			}
			else if (line[i + 1] == 'b' && line[i + 2] == 'k'
					&& line[i + 3] == 's' && line[i + 4] == 'p') // [bksp]
			{
				btns.push_back(Button(BKSP, &bksp));
			}
		} // if (line[i] == '[')
	}

	for (size_t i = 0; i < btns.size(); ++i)
		std::cout << i << '\n' << btns[i] << '\n';

	u_char *seen;
	size_t S = btns.size();
	size_t seen_size =
		S
		+ static_cast<size_t>(std::pow(2.0, static_cast<double>(S)))
		+ static_cast<size_t>(std::pow(3.0, static_cast<double>(S)));
	try
	{
		seen = new u_char [seen_size];
	}
	catch(const std::bad_alloc& e)
	{
		std::cerr << "Memory allocation is failed: " << e.what() << std::endl;
		return EXIT_FAILURE;
	}
	std::memset(seen, '\0', seen_size * sizeof(u_char));

	ll value;
	ll sum = 0;
	/* Let's press each button once */
	for (size_t i = 0; i < btns.size(); ++i)
	{
		value = 0;
		btns[i].press(value);
		if (!seen[value])
			sum += value;
		seen[value] = 1;
	}

	/* Let's press two buttons in any order with repetitions */
	for (size_t i = 0; i < btns.size(); ++i)
	{
		for (size_t q = 0; q < btns.size(); ++q)
		{
			value = 0;
			btns[i].press(value);
			btns[q].press(value);
			if (!seen[value])
				sum += value;
			seen[value] = 1;
		}
	}

	/* Let's press three buttons in any order with repetitions */
	for (size_t i = 0; i < btns.size(); ++i)
	{
		for (size_t q = 0; q < btns.size(); ++q)
		{
			for (size_t j = 0; j < btns.size(); ++j)
			{
				value = 0;
				btns[i].press(value);
				btns[q].press(value);
				btns[j].press(value);
				if (!seen[value])
					sum += value;
				seen[value] = 1;
			}
		}
	}

	std::cout << "The sum of every number reachable in"
		<< " at most three button presses is: " << sum << '\n';

	delete [] seen;
	in.close();
	return EXIT_SUCCESS;
}

void append(ll &value, ll addend, ll ph)
{
	value *= 10; // base 10
	value +=addend;
}

void multiply(ll &value, ll multiplier, ll ph)
{
	value *= multiplier;
}

void divide(ll &value, ll divisor, ll ph)
{
	if (divisor)
		value /= divisor;
}

void replace(ll &value, ll replaceable, ll replacer)
{
	std::string tmp = std::to_string(value);
	for (size_t i = 0; i < tmp.length(); ++i)
		if (tmp[i] - '0' == replaceable)
			tmp[i] = replacer + '0';
	value = std::stoll(tmp);
}

void oct(ll &value, ll ph1, ll ph2)
{
	std::string oct_val = "";
	if (value == 0)
		return;
	while (value != 0)
	{
		oct_val += (value % 8) + '0';
		value /= 8;
	}
	std::reverse(oct_val.begin(), oct_val.end());
	value = std::stoll(oct_val);
}

void bksp(ll &value, ll ph1, ll ph2)
{
	value /= 10;
}
