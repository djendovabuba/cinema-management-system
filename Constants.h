#pragma once
namespace Constants {

	const int MAX_TITLE_LENGTH = 100;
	const int MAX_GENRE_LENGTH = 20;
	const int MAX_DATE_LENGTH = 11; // "YYYY-MM-DD"
	const int MAX_TIME_LENGTH = 6;  // "HH:MM"
	const int MAX_THEME_LENGTH = 50;
	const int MAX_USERNAME_LENGTH = 50;
	const int MAX_PASSWORD_LENGTH = 50;

	const double MIN_RATING = 0.0;
	const double MAX_RATING = 10.0;
	const double MAX_USER_MOVIE_RATING = 5.0;
	const double MIN_USER_MOVIE_RATING = 1.0;

	const int MIN_DURATION = 1;
	const int MAX_DURATION = 500;

	const double BASE_PRICE_ACTION = 9.0;
	const double BASE_PRICE_DRAMA = 7.0;
	const double BASE_PRICE_DOCUMENTARY = 5.0;

	const double ACTION_INTENSITY_PRICE_MULTIPLIER = 1.5;
	const double DRAMA_COMEDY_PRICE_BONUS = 2.0;
	const double DOCUMENTARY_TRUE_EVENT_BONUS = 3.0;

	const int INITIAL_MOVIE_CAPACITY = 100;
	const int INITIAL_USER_CAPACITY = 100;
	const int INITIAL_HALL_CAPACITY = 50;

	const int MAX_ACTION_INTENSITY = 20;

	const double USER_REGISTER_START_BALANCE = 1000.0;

}