// tokenizer.json (+ optional tokenizer_config.json) from a model directory, then encode/decode.
// Input layout: tokenizer_json '\0' tokenizer_config_json '\0' text  (missing parts are empty).
#include "text/tokenizer.h"

#include <cstddef>
#include <cstdint>
#include <exception>
#include <string_view>
#include <vector>

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    std::string_view in(reinterpret_cast<const char*>(data), size);
    std::string_view parts[3];
    for (int i = 0; i < 2; ++i) {
        auto pos = in.find('\0');
        if (pos == std::string_view::npos) { parts[i] = in; in = {}; break; }
        parts[i] = in.substr(0, pos);
        in.remove_prefix(pos + 1);
    }
    parts[2] = in;
    try {
        ninfer::text::Tokenizer tokenizer({parts[0], parts[1]});
        auto ids = tokenizer.encode(parts[2]);
        (void)tokenizer.decode(ids);
        std::vector<std::size_t> boundaries;
        for (std::size_t i = 0; i <= parts[2].size(); i += 3) boundaries.push_back(i);
        auto bounded = tokenizer.encode_with_boundaries(parts[2], boundaries);
        (void)bounded;
        for (int id : ids) (void)tokenizer.decode_token_bytes(id);
    } catch (const std::exception&) {}
    return 0;
}
