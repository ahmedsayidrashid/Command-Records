#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

void print_usage() {
    std::cerr << "Usage:\n"
              << "  cmd_records --show\n"
              << "  cmd_records --record <command>\n";
}

std::string storage_path() {
    const char* path = std::getenv("CMD_RECORDS_FILE");
    if (path == nullptr || path[0] == '\0') {
        std::cerr << "cmd_records: CMD_RECORDS_FILE is not set\n"
                  << "Source shell/zsh-hook.zsh in your zsh session.\n";
        std::exit(1);
    }
    return path;
}

bool parse_line(const std::string& line, std::time_t& epoch, std::string& command) {
    const auto tab = line.find('\t');
    if (tab == std::string::npos) {
        return false;
    }

    std::istringstream ts(line.substr(0, tab));
    long long raw = 0;
    if (!(ts >> raw)) {
        return false;
    }

    epoch = static_cast<std::time_t>(raw);
    command = line.substr(tab + 1);
    return true;
}

std::string format_timestamp(std::time_t epoch) {
    std::tm tm_buf{};
    if (localtime_r(&epoch, &tm_buf) == nullptr) {
        return "?";
    }

    std::ostringstream out;
    out << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

int record_command(const std::string& command) {
    const std::string path = storage_path();
    std::ofstream out(path, std::ios::app);
    if (!out) {
        std::cerr << "cmd_records: failed to open " << path << '\n';
        return 1;
    }

    out << std::time(nullptr) << '\t' << command << '\n';
    if (!out) {
        std::cerr << "cmd_records: failed to write to " << path << '\n';
        return 1;
    }

    return 0;
}

int show_commands() {
    const std::string path = storage_path();
    std::ifstream in(path);
    if (!in) {
        std::cout << "No commands recorded in this shell session.\n";
        return 0;
    }

    std::string line;
    int index = 0;
    bool any = false;

    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        std::time_t epoch = 0;
        std::string command;
        if (!parse_line(line, epoch, command)) {
            continue;
        }

        any = true;
        ++index;
        std::cout << std::setw(4) << index << "  "
                  << format_timestamp(epoch) << "  "
                  << command << '\n';
    }

    if (!any) {
        std::cout << "No commands recorded in this shell session.\n";
    }

    return 0;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage();
        return 1;
    }

    const std::string flag = argv[1];

    if (flag == "--show") {
        return show_commands();
    }

    if (flag == "--record") {
        if (argc < 3) {
            std::cerr << "cmd_records: --record requires a command argument\n";
            print_usage();
            return 1;
        }
        return record_command(argv[2]);
    }

    if (flag == "-h" || flag == "--help") {
        print_usage();
        return 0;
    }

    print_usage();
    return 1;
}
