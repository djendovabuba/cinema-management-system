#include "Utils.h"
#include <ctime>
#include <cstring>
#include <iostream>
#include <cstdlib>
#include <stdexcept>

namespace Utils {
	int timeStrToMinutes(const char* timeStr) {
		int hours = (timeStr[0] - '0') * 10 + (timeStr[1] - '0');
		int minutes = (timeStr[3] - '0') * 10 + (timeStr[4] - '0');
		return hours * 60 + minutes;
	}

	bool timesOverlap(const char* start1, const char* end1,
		const char* start2, const char* end2) {
		int s1 = timeStrToMinutes(start1);
		int e1 = timeStrToMinutes(end1);
		int s2 = timeStrToMinutes(start2);
		int e2 = timeStrToMinutes(end2);
		return s1 < e2 && s2 < e1;
	}

	bool isValidTime(const char* timeStr) {
		if (strlen(timeStr) != 5 || timeStr[2] != ':')
			return false;

		for (int i = 0; i < 5; ++i) {
			if (i == 2) continue;
			if (!isDigit(timeStr[i]))
				return false;
		}

		int hours = (timeStr[0] - '0') * 10 + (timeStr[1] - '0');
		int minutes = (timeStr[3] - '0') * 10 + (timeStr[4] - '0');

		return hours >= 0 && hours < 24 && minutes >= 0 && minutes < 60;
	}

	bool isDateBefore(const char* date1, const char* date2) {
		return strcmp(date1, date2) < 0;
	}

	bool isDigit(const char symbol) {
		return symbol >= '0' && symbol <= '9';
	}

	char* copyStr(const char* source) {
		size_t length = strlen(source) + 1;
		char* result = new char[length];
		std::memcpy(result, source, length);
		return result;
	}

	char* getCurrentDateStr() {
		time_t now = time(nullptr);
		 std::tm* local = std::localtime(&now);

		if (!local) {
			throw std::runtime_error(
				"Unable to read local time."
				);
		}

    	char* buffer = new char[11];
		strftime(buffer, 11, "%Y-%m-%d", local);
    	return buffer;
	}

	void writeString(std::ostream& out, const char* str) {
		int len = strlen(str);
		out.write((char*)&len, sizeof(int));
		out.write(str, len);
	}

	char* readString(std::istream& in) {
		int len;
		in.read((char*)&len, sizeof(int));
		char* str = new char[len + 1];
		in.read(str, len);
		str[len] = '\0';
		return str;
	}

	void intToStr(int value, char* buffer) {
		
		int temp = value;
		int len = 0;

		if (value == 0) {
			buffer[0] = '0';
			buffer[1] = '\0';
			return;
		}

		while (temp > 0) {
			buffer[len++] = (temp % 10) + '0';
			temp /= 10;
		}

		buffer[len] = '\0';

		
		for (int i = 0; i < len / 2; ++i) {
			char t = buffer[i];
			buffer[i] = buffer[len - 1 - i];
			buffer[len - 1 - i] = t;
		}
	}

	bool isValidDate(const char* dateStr) {
		if (!dateStr || std::strlen(dateStr) != 10 || dateStr[4] != '-' || dateStr[7] != '-')
			return false;

		for (int i = 0; i < 10; ++i)
			if (i != 4 && i != 7 && !isDigit(dateStr[i]))
				return false;

		int year = atoi(dateStr);
		int month = atoi(dateStr + 5);
		int day = atoi(dateStr + 8);

		if (year < 1900 || year > 2100) return false;
		if (month < 1 || month > 12) return false;

		int daysInMonth[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
		bool leap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
		if (leap && month == 2) daysInMonth[1] = 29;

		if (day < 1 || day > daysInMonth[month - 1]) return false;

		return true;
	}

	bool isValidRating(double r){
		return r >= 0.0 && r <= 10.0;
	}

	bool isValidDuration(int minutes) {
		return minutes > 0 && minutes <= 500;
	}

	bool isPositiveInt(const char* str) {
		if (!str || str[0] == '\0') return false;
		for (int i = 0; str[i]; ++i)
			if (!isDigit(str[i])) return false;
		return true;
	}

	bool isValidGenre(const char* genre) {
		return std::strcmp(genre, "Action") == 0 ||
			std::strcmp(genre, "Drama") == 0 ||
			std::strcmp(genre, "Documentary") == 0;
	}
}
