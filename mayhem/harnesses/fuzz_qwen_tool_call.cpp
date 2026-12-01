// Model-generated text for Qwen tool calls: whole-text parse_qwen_tool_call_output, and the
// streaming ToolCallOutputDecoder fed the same bytes in input-chosen chunks.
// Input: byte 0 = chunk size seed, byte 1 bit0 = constrained contract, rest = generated text.
#include "models/common/qwen/frontend/tool_call_parser.h"
#include "models/common/qwen/frontend/tool_contract.h"

#include <cstddef>
#include <cstdint>
#include <exception>
#include <memory>
#include <string>
#include <vector>

namespace fi = ninfer::models::qwen::frontend;

static std::shared_ptr<const fi::ToolCallOutputContract> contract(bool constrained) {
    static const auto base = [] {
        const std::vector<std::string> defs{
            R"({"type":"function","function":{"name":"write","strict":true,"parameters":{"type":"object","properties":{"path":{"type":"string"},"count":{"type":"integer"},"ratio":{"type":"number"},"flag":{"type":"boolean"},"tags":{"type":"array","items":{"type":"string"}},"payload":{"type":"object","properties":{"text":{"type":"string"}},"required":["text"],"additionalProperties":false}},"required":["path"],"additionalProperties":false}}})",
            R"({"type":"function","function":{"name":"search","parameters":{"type":"object","properties":{"query":{"type":"string"},"any":{}}}}})"};
        return fi::build_tool_call_output_contract(defs);
    }();
    static const auto selected = fi::select_tool_call_contract(base, {});
    return constrained ? selected : base;
}

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    if (size < 2) return -1;
    const std::size_t chunk = 1 + data[0] % 32;
    const bool constrained = (data[1] & 1) != 0;
    const std::string text(reinterpret_cast<const char*>(data + 2), size - 2);
    try {
        (void)fi::parse_qwen_tool_call_output(text, 64, *contract(constrained));
    } catch (const std::exception&) {}
    try {
        fi::ToolCallOutputDecoder decoder(contract(constrained), 64);
        for (std::size_t off = 0; off < text.size(); off += chunk) {
            (void)decoder.feed(std::string_view(text).substr(off, chunk));
        }
        (void)decoder.finish();
        (void)decoder.take_tool_calls();
        (void)decoder.error();
    } catch (const std::exception&) {}
    return 0;
}
