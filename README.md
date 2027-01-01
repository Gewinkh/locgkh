# LocGKh (lines of code - Gewinkh)

A line of code scanner, completly written by hand.
Build in **C**.
Developed with **C17**.

---

## Features

- show the current amount of lines from a CSV file downloaded from GitHub´s `Code frequency` tab

---

## Build

compile with:
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

run the following comand with a CSV file with <name> being the name of the CSV file in the same folder as this project:
```
./build/locgkh --csv <name>.csv
```

## Changelog

### Latest

- scans through a CSV, checks it´s format and adds up the numbers to calculate the total lines of code

## License

locgkh is licensed under MIT License. See `LICENSE` for details.