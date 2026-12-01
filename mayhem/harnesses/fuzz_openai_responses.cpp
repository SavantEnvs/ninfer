// OpenAI /v1/responses and /v1/responses/input_tokens request bodies.
#include "fuzz_serve_common.h"
#include "serve/openai_responses.h"

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    auto body = fuzz::parse_body(data, size);
    if (!body) return 0;
    try {
        auto request = ninfer::serve::parse_openai_responses_create_request(*body, ninfer::serve::RequestLimits{});
        (void)request;
    } catch (const std::exception&) {}
    try {
        auto request = ninfer::serve::parse_openai_responses_input_tokens_request(*body, ninfer::serve::RequestLimits{});
        (void)request;
    } catch (const std::exception&) {}
    return 0;
}
