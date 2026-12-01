// HTTP request bodies enter the server exactly like serve::parse_json_body (http_transport.cpp):
// text::parse_json_numbers, then validate_schema_number_input, then the protocol parser.
#pragma once

#include "serve/request.h"
#include "serve/request_json.h"
#include "serve/request_validation.h"
#include "text/json_input.h"

#include <cstddef>
#include <cstdint>
#include <exception>
#include <optional>
#include <string>

namespace fuzz {

inline std::optional<ninfer::serve::RequestJson> parse_body(const std::uint8_t* data,
                                                            std::size_t size) {
    ninfer::text::ParsedJsonNumbers parsed;
    try {
        parsed = ninfer::text::parse_json_numbers(
            std::string(reinterpret_cast<const char*>(data), size));
    } catch (const std::exception&) { return std::nullopt; }
    try {
        ninfer::serve::validate_schema_number_input(parsed);
    } catch (const std::exception&) { return std::nullopt; }
    return std::move(parsed.value);
}

} // namespace fuzz
