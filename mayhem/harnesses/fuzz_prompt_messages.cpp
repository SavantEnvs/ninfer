// CLI --messages JSON file -> product::prompt_from_messages (roles, content parts, tool calls,
// thinking flags). Vision stays off so no media is fetched (that path is network I/O via libcurl).
#include "fuzz_common.h"
#include "product/prompt_input/prompt_input.h"

#include <cstddef>
#include <cstdint>
#include <exception>
#include <optional>

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    fuzz::TempFile file(data, size, ".json");
    const std::optional<bool> thinking =
        size == 0 ? std::nullopt : std::optional<bool>((data[size - 1] & 1) != 0);
    try {
        (void)ninfer::product::prompt_from_messages(file.path(), thinking, false);
    } catch (const std::exception&) {}
    return 0;
}
