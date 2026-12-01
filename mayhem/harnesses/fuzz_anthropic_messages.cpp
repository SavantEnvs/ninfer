// Anthropic /v1/messages and /v1/messages/count_tokens request bodies.
#include "fuzz_serve_common.h"
#include "serve/anthropic_messages.h"

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    auto body = fuzz::parse_body(data, size);
    if (!body) return 0;
    try {
        auto request = ninfer::serve::parse_anthropic_messages_request(*body, ninfer::serve::RequestLimits{});
        (void)request;
    } catch (const std::exception&) {}
    try {
        auto request = ninfer::serve::parse_anthropic_count_tokens_request(*body);
        (void)request;
    } catch (const std::exception&) {}
    return 0;
}
