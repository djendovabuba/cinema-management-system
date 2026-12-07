#include "MovieFactory.h"
#include "ActionMovie.h"
#include "DramaMovie.h"
#include "DocumentaryMovie.h"
#include "Utils.h"
#include <cstring>

Movie* MovieFactory::createMovieFromSerialized(std::ifstream& in) {
    char* genre = Utils::readString(in);
   
    Movie* m = nullptr;

    if (strcmp(genre, "Action") == 0)
        m = new ActionMovie();
    else if (strcmp(genre, "Drama") == 0)
        m = new DramaMovie();
    else if (strcmp(genre, "Documentary") == 0)
        m = new DocumentaryMovie();

    if (m)
        m->deserialize(in);

    delete[] genre;
    return m;
}
