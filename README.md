# Cinema Management System

## Overview

A console-based cinema management system developed in C++ using object-oriented programming principles.

The application provides functionality for managing movies, cinema halls, ticket purchases, user accounts, and movie ratings. It supports administrator and regular user roles and uses binary file serialization to persist application data.

The project demonstrates the practical application of inheritance, polymorphism, encapsulation, dynamic memory management, templates, and design patterns.

## Features

### User Management

- User registration and authentication.
- Login and logout functionality.
- Administrator and regular user roles.
- User balance management.
- Personal ticket and movie history.
- Movie rating functionality.

### Movie Management

- Display available movies.
- Add and remove movies.
- Update movie titles.
- Assign movies to cinema halls.
- Manage screening dates and times.
- Calculate ticket prices based on movie-specific properties.

The system supports three movie genres:

- **Action** – action intensity.
- **Drama** – comedy elements.
- **Documentary** – theme and real-event classification.

### Ticket Management

- Purchase tickets for available screenings.
- Select seats by row and column.
- Check seat availability.
- Validate user balance before purchasing.
- Prevent purchases for past screening dates.
- Display purchased tickets.

### Cinema Hall Management

- Open and close cinema halls.
- Configure hall dimensions.
- Manage seat availability.
- Track occupied seats.

### Administrator Functionality

- Manage movies and cinema halls.
- View registered users.
- Remove user accounts.
- View individual user tickets and movie history.

### Data Persistence

- Binary file serialization and deserialization.
- Persistent movie, user, hall, and ticket data.
- Automatic ID generation.
- Save application state to `cinema.bin`.

## Architecture and Design Patterns

### Object-Oriented Programming

- Encapsulation
- Abstraction
- Inheritance
- Polymorphism
- Virtual and pure virtual functions
- Deep copying and the Rule of Three

### Command Pattern

Each application command is implemented as a separate class derived from the `Command` abstraction. This separates command execution from the main application logic and makes the system easier to extend.

### Factory Pattern

`CommandFactory` creates command objects based on user input.

The project also includes a `MovieFactory` class for constructing movie objects from serialized data.

### Custom Data Structures

The `PointerVector<T>` template implements a dynamically resizable collection of pointers with support for polymorphic cloning and configurable object ownership.

## Technologies and Programming Concepts

- C++
- Object-oriented programming
- Design patterns
- Templates
- Dynamic memory allocation
- Pointers
- Operator overloading
- Exception handling
- Binary file handling
- Serialization and deserialization
- Modular programming

## Project Structure

| Component | Responsibility |
|---|---|
| `main.cpp` | Application entry point |
| `CinemaSystem` | Central application logic |
| `Movie` | Abstract base class for movies |
| `ActionMovie` | Action movie implementation |
| `DramaMovie` | Drama movie implementation |
| `DocumentaryMovie` | Documentary movie implementation |
| `User` | User accounts, balance, tickets, and ratings |
| `Hall` | Cinema halls and seat management |
| `Ticket` | Ticket information |
| `RatedMovie` | User movie ratings |
| `Command` | Command abstraction |
| `CommandFactory` | Command object creation |
| `MovieFactory` | Movie object creation from serialized data |
| `PointerVector<T>` | Custom dynamic pointer container |
| `IdCounterManager` | Identifier generation and management |
| `Utils` | Utility and validation functions |
| `UserInputUtil` | User input processing |
| `Constants.h` | Application constants |

## Available Commands

### General Commands

| Command | Description |
|---|---|
| `register` | Register a new user |
| `login` | Log into an existing account |
| `logout` | Log out of the current account |
| `list-movies` | Display movies |
| `exit` | Save data and exit |

### User Commands

| Command | Description |
|---|---|
| `buy-ticket` | Purchase a movie ticket |
| `list-tickets` | Display purchased tickets |
| `list-history` | Display personal movie history |
| `rate-movie` | Rate a movie |

### Administrator Commands

| Command | Description |
|---|---|
| `add-movie` | Add a new movie |
| `remove-movie` | Remove a movie |
| `open-haul` | Open a cinema hall |
| `close-haul` | Close a cinema hall |
| `update-movie-title` | Update a movie title |
| `update-movie-haul` | Change the assigned cinema hall |
| `list-users` | Display registered users |
| `remove-user` | Remove a user |
| `list-user-history` | Display a user's movie history |
| `list-user-tickets` | Display a user's tickets |

## Getting Started

The project was developed using Visual Studio.

1. Clone or download the repository.
2. Open `Cinema.sln` in Visual Studio.
3. Build the solution.
4. Run the application.
5. Enter commands through the console interface.

The application uses `cinema.bin` in its working directory to load and save persistent data.

## Academic Context

This project was developed as part of the Object-Oriented Programming course during the first year of the Software Engineering bachelor's degree.

- **University:** Sofia University "St. Kliment Ohridski"
- **Faculty:** Faculty of Mathematics and Informatics (FMI)
- **Course:** Object-Oriented Programming
- **Academic Year:** 2024/2025

## Author

Blagovesta Dzhendova

## Project Status

Academic project developed for educational purposes. The application is intended to demonstrate C++ and object-oriented programming concepts rather than serve as a production-ready cinema management platform.
