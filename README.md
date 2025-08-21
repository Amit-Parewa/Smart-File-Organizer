# Smart File Organizer (C++17)

Organize files in a directory by **extension** or by **modified date (YYYY-MM)**.
Uses the C++17 `<filesystem>` library.

## Build
```bash
cmake -S . -B build
cmake --build build -j
```

## Usage
```bash
# Dry-run: see what would happen
./build/smartorg --src /path/to/downloads --mode extension --dry-run

# Actually organize by extension
./build/smartorg --src /path/to/downloads --mode extension --dest /path/to/sorted

# Organize by date (YYYY-MM folders)
./build/smartorg --src /path/to/photos --mode date --dest /path/to/sorted
```
Options:
- `--src` : source directory (required)
- `--dest`: destination directory (default: same as src)
- `--mode`: `extension` or `date` (default: extension)
- `--dry-run`: do not move files, only print actions

## Notes
- Skips directories and hidden `.`/`..` entries.
- Creates destination folders as needed.
- Uses file *last write time* for date mode.
