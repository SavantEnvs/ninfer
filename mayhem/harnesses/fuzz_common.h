// Shared helpers for the ninfer fuzz harnesses (mayhem integration layer).
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <unistd.h>

namespace fuzz {

// Writes the input to a fresh file under $TMPDIR (fallback /tmp) so path-taking readers can
// consume it; the file is removed when the object goes out of scope.
class TempFile {
public:
    TempFile(const std::uint8_t* data, std::size_t size, const char* suffix) {
        const char* dir = std::getenv("TMPDIR");
        if (dir == nullptr || *dir == '\0') dir = "/tmp";
        path_ = std::string(dir) + "/ninfer-fuzz-XXXXXX" + suffix;
        std::string buf = path_;
        int fd = mkstemps(buf.data(), static_cast<int>(std::strlen(suffix)));
        if (fd < 0) std::abort();
        path_ = buf;
        std::size_t off = 0;
        while (off < size) {
            ssize_t n = write(fd, data + off, size - off);
            if (n <= 0) std::abort();
            off += static_cast<std::size_t>(n);
        }
        close(fd);
    }
    ~TempFile() { unlink(path_.c_str()); }
    TempFile(const TempFile&) = delete;
    TempFile& operator=(const TempFile&) = delete;
    [[nodiscard]] const std::string& path() const { return path_; }

private:
    std::string path_;
};

} // namespace fuzz
