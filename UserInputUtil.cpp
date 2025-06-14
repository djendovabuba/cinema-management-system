#include "UserInputUtil.h"
#include "Utils.h"
#include <iostream>
#include <string>
#include <stdexcept>
#include <limits>
#include <cstring>
#include <cctype>

namespace UserInputUtil {

	int getInt(std::stringstream& ss, int min, int max) {
		std::string token;
		if (!(ss >> token)) throw std::invalid_argument("Missing int argument.");

		try {
			int val = std::stoi(token);
			if (val >= min && val <= max) return val;
		}
		catch (...) {}

		throw std::invalid_argument("Invalid int argument.");
	}

	float getFloat(std::stringstream& ss, float min, float max) {
		std::string token;
		if (!(ss >> token)) throw std::invalid_argument("Missing float argument.");

		try {
			float val = std::stof(token);
			if (val >= min && val <= max) return val;
		}
		catch (...) {}

		throw std::invalid_argument("Invalid float argument.");
	}

	bool getBool(std::stringstream& ss) {
		std::string token;
		if (!(ss >> token)) throw std::invalid_argument("Missing boolean argument.");

		for (char& c : token) c = std::tolower(c);

		if (token == "true" || token == "1") return true;
		if (token == "false" || token == "0") return false;

		throw std::invalid_argument("Invalid boolean argument.");
	}

	const char* getWord(std::stringstream& ss, int maxLen) {
		//static 
		std::string buffer;
		if (!(ss >> buffer) || buffer.length() >= (size_t)maxLen)
			throw std::invalid_argument("Missing or too long word argument.");
		//return buffer.c_str();
		return Utils::copyStr(buffer.c_str());
	}

	int promptInt(const char* prompt, int min, int max) {
		int value;
		while (true) {
			std::cout << prompt;
			std::cin >> value;

			if (!std::cin.fail() && value >= min && value <= max) {
				UserInputUtil::skipLine();
				return value;
			}

			std::cout << "Invalid input. ";
			std::cin.clear();
			UserInputUtil::skipLine();
		}

		throw std::invalid_argument("Invalid int input.");
	}

	float promptFloat(const char* prompt, float min, float max) {
		float value;
		while (true) {
			std::cout << prompt;
			std::cin >> value;

			if (!std::cin.fail() && value >= min && value <= max) {
				UserInputUtil::skipLine();
				return value;
			}

			std::cout << "Invalid input. ";
			std::cin.clear();
			UserInputUtil::skipLine();
		}

		throw std::invalid_argument("Invalid float input.");
	}

	bool promptBool(const char* prompt) {
		std::string input;
		while (true) {
			std::cout << prompt << " (true/false): ";
			std::getline(std::cin, input);

			for (char& c : input)
				c = std::tolower(c);

			if (input == "true" || input == "1") return true;
			if (input == "false" || input == "0") return false;

			std::cout << "Invalid input.\n";
		}

		throw std::invalid_argument("Invalid boolean input.");
	}

	const char* promptText(const char* prompt, int maxLen) {
		static std::string buffer;

		while (true) {
			std::cout << prompt;
			std::getline(std::cin, buffer);

			// Trim leading/trailing spaces
			size_t start = buffer.find_first_not_of(" \t");
			size_t end = buffer.find_last_not_of(" \t");

			if (start != std::string::npos && end != std::string::npos)
				buffer = buffer.substr(start, end - start + 1);
			else
				buffer.clear(); // all whitespace

			if (buffer.empty()) {
				std::cout << "Input cannot be empty.\n";
				continue;
			}

			if ((int)buffer.length() >= maxLen) {
				std::cout << "Input too long. Maximum length is " << maxLen - 1 << " characters.\n";
				continue;
			}

			return buffer.c_str();
		}

		throw std::invalid_argument("Invalid text input."); // unreachable but required
	}

	const char* promptTime(const char* prompt) {
		static std::string buffer;
		while (true) {
			std::cout << prompt;
			std::getline(std::cin, buffer);

			if (Utils::isValidTime(buffer.c_str()))
				return buffer.c_str();

			std::cout << "Invalid time format. Use HH:MM (24h).\n";
		}


	}

	const char* promptDate(const char* prompt) {
		static std::string buffer;
		while (true) {
			std::cout << prompt;
			std::getline(std::cin, buffer);

			// Basic format check: YYYY-MM-DD
			if (buffer.length() != 10 || buffer[4] != '-' || buffer[7] != '-') {
				std::cout << "Invalid date format. Use YYYY-MM-DD.\n";
				continue;
			}

			bool valid = true;
			for (int i = 0; i < 10; ++i) {
				if (i == 4 || i == 7) continue;
				if (!Utils::isDigit(buffer[i])) {
					valid = false;
					break;
				}
			}

			if (!valid) {
				std::cout << "Invalid date format. Use YYYY-MM-DD.\n";
				continue;
			}

			int year = std::stoi(buffer.substr(0, 4));
			int month = std::stoi(buffer.substr(5, 2));
			int day = std::stoi(buffer.substr(8, 2));

			if (month < 1 || month > 12) {
				std::cout << "Invalid month. Use value between 01 and 12.\n";
				continue;
			}

			int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
			bool isLeapYear = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
			if (isLeapYear && month == 2) daysInMonth[1] = 29;

			if (day < 1 || day > daysInMonth[month - 1]) {
				std::cout << "Invalid day for given month.\n";
				continue;
			}

			return buffer.c_str();
		}

		throw std::invalid_argument("Invalid date input."); // unreachable but required
	}

	void skipLine() {
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}

}