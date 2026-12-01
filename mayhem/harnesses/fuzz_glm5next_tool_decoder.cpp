// Model-generated text for GLM-5 tool calls -> glm5next::ToolCallOutputDecoder, fed in chunks.
// Input: byte 0 = chunk size seed, byte 1 bit0 = constrained contract, rest = generated text.
#include "models/glm5next/frontend/tool_contract.h"
#include "models/glm5next/frontend/tool_decoder.h"

#include <cstddef>
#include <cstdint>
#include <exception>
#include <memory>
#include <string>
#include <vector>

namespace g = ninfer::models::glm5next;

static std::shared_ptr<const g::ToolCallOutputContract> contract(bool constrained) {
    static const auto base = [] {
        const std::vector<std::string> defs{
            R"({"type":"function","function":{"name":"write","strict":true,"parameters":{"type":"object","properties":{"path":{"type":"string"},"count":{"type":"integer"},"flag":{"type":"boolean"},"payload":{"type":"object","properties":{"text":{"type":"string"}},"required":["text"]}},"required":["path"],"additionalProperties":false}}})",
            R"({"type":"function","function":{"name":"search","parameters":{"type":"object","properties":{"query":{"type":"string"}}}}})"};
        return g::build_tool_call_output_contract(defs);
    }();
    static const auto selected = g::select_tool_call_contract(base, {});
    return constrained ? selected : base;
}

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    if (size < 2) return -1;
    const std::size_t chunk = 1 + data[0] % 32;
    const bool constrained = (data[1] & 1) != 0;
    const std::string_view text(reinterpret_cast<const char*>(data + 2), size - 2);
    try {
        g::ToolCallOutputDecoder decoder(contract(constrained), 64);
        for (std::size_t off = 0; off < text.size(); off += chunk) {
            (void)decoder.feed(text.substr(off, chunk));
        }
        (void)decoder.finish(ninfer::FinishReason::StopToken);
        (void)decoder.take_tool_calls();
        (void)decoder.error();
    } catch (const std::exception&) {}
    return 0;
}
