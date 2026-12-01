// OpenAI /v1/chat/completions request body -> serve::parse_chat_completion_request.
#include "fuzz_serve_common.h"
#include "serve/openai_chat.h"

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    auto body = fuzz::parse_body(data, size);
    if (!body) return 0;
    try {
        auto request = ninfer::serve::parse_chat_completion_request(*body, ninfer::serve::RequestLimits{});
        (void)request;
    } catch (const std::exception&) {}
    return 0;
}
