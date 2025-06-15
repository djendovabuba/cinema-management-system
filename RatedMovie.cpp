#include "RatedMovie.h"
#include "MovieFactory.h"
#include "PointerVector.h"

RatedMovie::RatedMovie() : movie(nullptr), rating(0) {}

RatedMovie::RatedMovie(Movie* movie, int rating)
	: movie(movie), rating(rating) {
}

void RatedMovie::free() {
	// No need to free movie here, as it is not owned by RatedMovie
}

void RatedMovie::copy(const RatedMovie& other) {
	movie = other.movie;
	rating = other.rating;
}

RatedMovie::~RatedMovie() {
	free();
}

RatedMovie::RatedMovie(const RatedMovie& other) {
	copy(other);
}

RatedMovie& RatedMovie::operator=(const RatedMovie& other) {
	if (this != &other) {
		free();
		copy(other);
	}
	return *this;
}

RatedMovie* RatedMovie::clone() const {
	return new RatedMovie(*this);
}

const Movie* RatedMovie::getMovie() const {
	return movie;
}

int RatedMovie::getRating() const {
	return rating;
}

void RatedMovie::setRating(int newRating) {
	rating = newRating;
}

void RatedMovie::serialize(std::ofstream& out) const {
	int id = movie ? movie->getId() : -1;
	out.write((const char*)&id, sizeof(id));
	out.write((const char*)&rating, sizeof(rating));
}

void RatedMovie::deserialize(std::ifstream& in, const PointerVector<Movie>& movies) {
	int id;
	in.read((char*)&id, sizeof(id));
	in.read((char*)&rating, sizeof(rating));

	movie = nullptr;
	for (int i = 0; i < movies.getSize(); ++i) {
		if (movies[i].getId() == id) {
			movie = &movies[i];
			break;
		}
	}

	if (!movie)
		throw std::runtime_error("RatedMovie: Movie with given ID not found.");
}
