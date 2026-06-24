# Unix Timestamps

This project is a C implementation of a small time conversion and scheduling system. It works with Unix timestamps, calendar dates, time zones, packed date values and a simple multi-timezone event planner.

The goal of the project was to handle date and time logic manually, without relying on automatic conversion functions from `time.h` or third-party libraries. Because of that, most of the work is done through arithmetic, bit operations and careful handling of leap years.

## Main Components

### Date and Time Library

The `timelib.c` module contains functions for converting Unix timestamps into readable date and time structures. It supports:

- extracting hour, minute and second from a timestamp;
- converting timestamps to dates, both with and without leap years;
- applying timezone offsets;
- converting a date and time with timezone back into a Unix timestamp;
- printing formatted date and time values.

Leap years are handled using the usual calendar rule: years divisible by 4 are leap years, except century years that are not divisible by 400.

### Bit Packing

The `bitpacking.c` program focuses on storing dates in a compact binary format. A date is represented using only the bits needed for the day, month and year offset from 1970.

The first part works with one packed date per `unsigned int`. The second part improves the format by placing multiple dates across the bits of several integers. It also checks parity control bits, so corrupted data blocks can be ignored before printing the valid dates.

### Event Planner

The `planner.c` program finds the first possible time slot for an event with people from different time zones. Each person has their own availability intervals, written in their local time zone.

The program converts these intervals to a common timestamp format, searches for the earliest interval where enough people are available, and then prints the result back in each person's local time zone.

## Project Structure

- `timelib.c` / `timelib.h` - date, time, timestamp and timezone functions;
- `bitpacking.c` - packed date decoding, validation and sorting;
- `planner.c` - multi-timezone event planning logic;
- `Makefile` - compilation and running rules.

## Building

The project can be compiled using:

```bash
make
```

Depending on the task being tested, the generated executables can then be run from the command line, for example:

```bash
./bitpacking
./planner
```

## Testing

The project was designed to be checked with the provided local checker and with Valgrind. Since the programs use dynamically allocated memory, freeing all allocated resources is important, especially for the planner task.

A typical Valgrind command for the planner is:

```bash
valgrind --tool=memcheck --leak-check=full --error-exitcode=1 ./planner
```

## Notes

The implementation assumes that the input is valid, as specified in the assignment statement. The main focus is on correctly converting between time formats, handling leap years and time zones, decoding packed binary data, and keeping memory usage clean.
