#include <iostream>
#include <filesystem>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace fs = std::filesystem;

struct Options {
    fs::path src;
    fs::path dest;
    std::string mode = "extension"; // or "date"
    bool dry_run = false;
};

Options parse(int argc, char** argv) {
    Options o;
    for (int i=1; i<argc; ++i) {
        std::string a = argv[i];
        if (a == "--src" && i+1<argc) o.src = fs::path(argv[++i]);
        else if (a == "--dest" && i+1<argc) o.dest = fs::path(argv[++i]);
        else if (a == "--mode" && i+1<argc) o.mode = argv[++i];
        else if (a == "--dry-run") o.dry_run = true;
        else if (a == "-h" || a == "--help") {
            std::cout << "Usage: " << argv[0] << " --src <dir> [--dest <dir>] [--mode extension|date] [--dry-run]\n";
            std::exit(0);
        }
    }
    if (o.src.empty()) { std::cerr << "Error: --src required\n"; std::exit(1); }
    if (o.dest.empty()) o.dest = o.src;
    return o;
}

std::string year_month_from_filetime(const fs::file_time_type& ftime) {
    auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
        ftime - fs::file_time_type::clock::now() + std::chrono::system_clock::now());
    std::time_t ctime = std::chrono::system_clock::to_time_t(sctp);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &ctime);
#else
    localtime_r(&ctime, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m");
    return oss.str();
}

int main(int argc, char** argv) {
    Options opt = parse(argc, argv);
    if (!fs::exists(opt.src) || !fs::is_directory(opt.src)) {
        std::cerr << "Error: source path not a directory\n"; return 1;
    }
    size_t moved = 0;
    for (auto& entry : fs::directory_iterator(opt.src)) {
        if (entry.is_directory()) continue;
        fs::path p = entry.path();
        std::string folder;
        if (opt.mode == "date") {
            auto ftime = fs::last_write_time(p);
            folder = year_month_from_filetime(ftime);
        } else {
            std::string ext = p.extension().string();
            if (ext.empty()) ext = "noext";
            if (ext[0]=='.') ext = ext.substr(1);
            folder = ext;
        }
        fs::path dest_folder = opt.dest / folder;
        fs::path dest_file = dest_folder / p.filename();
        std::cout << (opt.dry_run ? "[DRY] " : "") << p << " -> " << dest_file << "\n";
        if (!opt.dry_run) {
            fs::create_directories(dest_folder);
            std::error_code ec;
            fs::rename(p, dest_file, ec);
            if (ec) {
                // cross-device move fallback
                fs::copy_file(p, dest_file, fs::copy_options::overwrite_existing, ec);
                if (!ec) fs::remove(p);
            }
            moved++;
        }
    }
    std::cout << "Done. Files processed: " << moved << "\n";
    return 0;
}
