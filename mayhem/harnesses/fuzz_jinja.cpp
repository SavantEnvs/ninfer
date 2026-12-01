// chat_template.jinja from a model directory -> text::JinjaTemplate compile + render over a fixed
// chat context. The render timestamp is pinned so each input's result depends only on the input.
#include "text/jinja.h"

#include <nlohmann/json.hpp>

#include <cstddef>
#include <cstdint>
#include <exception>
#include <string>

static const nlohmann::ordered_json& context() {
    static const nlohmann::ordered_json ctx = nlohmann::ordered_json::parse(R"({
      "messages": [
        {"role": "system", "content": "You are helpful."},
        {"role": "user", "content": [{"type": "text", "text": "hi"}, {"type": "image"}]},
        {"role": "assistant", "content": "", "reasoning_content": "think",
         "tool_calls": [{"type": "function", "function": {"name": "get", "arguments": {"x": 1}}}]},
        {"role": "tool", "content": "42"}
      ],
      "tools": [{"type": "function", "function": {"name": "get", "description": "d",
                 "parameters": {"type": "object", "properties": {"x": {"type": "integer"}}}}}],
      "add_generation_prompt": true,
      "enable_thinking": true,
      "bos_token": "<s>",
      "eos_token": "</s>"
    })");
    return ctx;
}

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    std::string source(reinterpret_cast<const char*>(data), size);
    try {
        ninfer::text::JinjaTemplate tmpl(std::move(source), "fuzz");
        ninfer::text::TemplateRenderOptions options;
        options.timestamp = 0;
        (void)tmpl.render(context(), options);
    } catch (const std::exception&) {}
    return 0;
}
