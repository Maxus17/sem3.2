#include "inp.h"
#include <string>

void process_error(std::istream& in)
{
	if (in.bad()) {
		throw std::runtime_error("CRITICAL_ERROR");
	}
	if (in.eof()) {
		throw std::runtime_error("EOF");
	}
	if (in.fail()) {
		in.clear();
		in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
}

long long input () {
	long long res;
	std::cin >> res;
	while (!std::cin.good()) {
		process_error(std::cin);
		std::cin >> res;
	}

	while (res < 0)
	{
		std::cout << "Value must be > 0. Please try again." << std::endl;
		std::cin >> res;
	}

	return res;
}

std::string readline(std::istream& in, const std::string& message, bool flag_clear)
{
	if (flag_clear) {
		in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	std::cout << message << std::flush;
	std::string res;
	std::getline(in, res);

	while (!in.good()) {
		process_error(in);
		std::getline(in, res);
	}

	return res;
}