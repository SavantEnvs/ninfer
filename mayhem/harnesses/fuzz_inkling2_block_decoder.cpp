// Generated token stream -> inkling2::create_output_session, whose structured decoder is
// inkling2::InklingBlockDecoder (token-framed thinking / text / JSON tool-call blocks), the path
// Frontend::make_output_session takes for every Inkling2 generation.
// Resources: the self-contained byte-level Inkling2 tokenizer fixture of upstream's
// tests/models/inkling2/test_frontend.cpp (256 byte tokens + the 15 Inkling special tokens), parsed
// once with inkling2::parse_resources (read-only afterwards). OutputResources, which owns the
// grammar cache, is rebuilt for every input so no compiled grammar outlives one input.
// Input: byte 0 = flags (bits0-1 initial block, bit2 thinking enabled, bit3 preserve special
// tokens, bit4 tools declared, bit5 ToolConstraintMode::Basic, bit6 tool_choice required,
// bit7 thinking budget), byte 1 = chunk size seed, then little-endian u16 token ids (mod vocab).
#include "models/inkling2/frontend/output.h"
#include "models/inkling2/frontend/resources.h"
#include "models/inkling2/frontend/tool_contract.h"
#include "text/tokenizer.h"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace inkling = ninfer::models::inkling2;
using Json = nlohmann::json;

namespace {

struct Fixture {
    std::string tokenizer_json, tokenizer_config_json, generation_config_json;
    inkling::FrontendResources resources;
    std::shared_ptr<const inkling::ToolCallOutputContract> tools;

    Fixture() {
        std::array<int, 256> byte_to_cp{};
        int extra = 0;
        for (int b = 0; b < 256; ++b) {
            if ((b >= 33 && b <= 126) || (b >= 161 && b <= 172) || (b >= 174 && b <= 255)) byte_to_cp[b] = b;
            else byte_to_cp[b] = 256 + extra++;
        }
        auto utf8_cp = [](int cp) {
            std::string s;
            if (cp < 0x80) s.push_back(static_cast<char>(cp));
            else {
                s.push_back(static_cast<char>(0xc0 | (cp >> 6)));
                s.push_back(static_cast<char>(0x80 | (cp & 0x3f)));
            }
            return s;
        };
        Json vocab = Json::object();
        for (int b = 0; b < 256; ++b) vocab[utf8_cp(byte_to_cp[b])] = b;
        const std::vector<std::string> specials = {
            "<|endoftext|>", "<|message_user|>", "<|message_model|>", "<|message_system|>",
            "<|message_tool|>", "<|content_text|>", "<|content_image|>",
            "<|content_model_end_sampling|>", "<|content_thinking|>", "<|end_message|>",
            "<|content_tool_error|>", "<|content_xml|>", "<|content_invoke_tool_json|>",
            "<|unused_200054|>", "<|content_invoke_tool_text|>"};
        Json added = Json::array(), added_decoder = Json::object();
        int next_id = 256, eos_id = -1;
        for (const auto& sp : specials) {
            if (sp == "<|content_model_end_sampling|>") eos_id = next_id;
            const Json entry = {{"content", sp}, {"single_word", false}, {"lstrip", false},
                                {"rstrip", false}, {"normalized", false}, {"special", true}};
            Json with_id = entry;
            with_id["id"] = next_id;
            added.push_back(with_id);
            added_decoder[std::to_string(next_id)] = entry;
            ++next_id;
        }
        const Json byte_level = {{"type", "ByteLevel"}, {"add_prefix_space", false},
                                 {"trim_offsets", false}, {"use_regex", false}};
        const Json tok = {
            {"version", "1.0"},
            {"added_tokens", added},
            {"normalizer", nullptr},
            {"pre_tokenizer",
             {{"type", "Sequence"},
              {"pretokenizers",
               Json::array({{{"type", "Split"},
                             {"pattern", {{"Regex",
                                           "[^\\r\\n\\p{L}\\p{N}]?[\\p{Lu}\\p{Lt}\\p{Lm}\\p{Lo}\\p{M}]*[\\p{Ll}\\p{Lm}\\p{Lo}\\p{M}]+(?i:'s|'t|'re|'ve|'m|'ll|'d)?|[^\\r\\n\\p{L}\\p{N}]?[\\p{Lu}\\p{Lt}\\p{Lm}\\p{Lo}\\p{M}]+[\\p{Ll}\\p{Lm}\\p{Lo}\\p{M}]*(?i:'s|'t|'re|'ve|'m|'ll|'d)?|\\p{N}{1,3}| ?[^\\s\\p{L}\\p{N}]+[\\r\\n/]*|\\s*[\\r\\n]+|\\s+(?!\\S)|\\s+"}}},
                             {"behavior", "Isolated"},
                             {"invert", false}},
                            byte_level})}}},
            {"post_processor", nullptr},
            {"decoder", byte_level},
            {"model", {{"type", "BPE"}, {"vocab", vocab}, {"merges", Json::array()}}},
        };
        tokenizer_json = tok.dump();
        tokenizer_config_json = Json{{"added_tokens_decoder", added_decoder},
                                     {"eos_token", "<|content_model_end_sampling|>"},
                                     {"pad_token", "<|endoftext|>"}}.dump();
        generation_config_json =
            Json{{"do_sample", true}, {"temperature", 1.0}, {"eos_token_id", eos_id}}.dump();
        resources.text.tokenizer_json         = tokenizer_json;
        resources.text.tokenizer_config_json  = tokenizer_config_json;
        resources.text.generation_config_json = generation_config_json;
        inkling::parse_resources(resources, static_cast<std::uint32_t>(next_id));

        const std::vector<std::string> defs{
            R"({"type":"function","function":{"name":"get_weather","parameters":{"type":"object","properties":{"city":{"type":"string"},"days":{"type":"integer"}},"required":["city"],"additionalProperties":false}}})",
            R"({"type":"function","function":{"name":"add","parameters":{"type":"object","properties":{"a":{"type":"number"},"b":{"type":"number"}}}}})"};
        tools = inkling::build_tool_call_output_contract(defs);
    }
};

const Fixture& fixture() {
    static const Fixture f;
    return f;
}

} // namespace

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    if (size < 2) return -1;
    const std::uint8_t flags = data[0];
    const std::size_t chunk = 1 + data[1] % 16;
    const Fixture& fx = fixture();
    const auto vocab = static_cast<std::uint32_t>(fx.resources.text.tokenizer->vocab_size());
    std::vector<ninfer::TokenId> ids;
    for (std::size_t i = 2; i + 1 < size; i += 2)
        ids.push_back(static_cast<ninfer::TokenId>((data[i] | (data[i + 1] << 8)) % vocab));
    try {
        const inkling::OutputResources resources(fx.resources, 1u << 20);
        inkling::PreparedOutput prompt;
        prompt.initial_block    = static_cast<inkling::InitialBlock>(flags & 3);
        prompt.thinking_enabled = (flags & 4) != 0;
        if (flags & 16) prompt.tools = fx.tools;
        ninfer::OutputOptions output;
        output.preserve_special_tokens = (flags & 8) != 0;
        ninfer::ThinkingControlOptions thinking;
        if (flags & 128) thinking.budget = 1 + data[1] / 16;
        ninfer::ToolChoice choice;
        choice.constraints = (flags & 32) ? ninfer::ToolConstraintMode::Basic
                                          : ninfer::ToolConstraintMode::Automatic;
        if (flags & 64) choice.mode = ninfer::ToolChoiceMode::Required;
        auto session = inkling::create_output_session(resources, prompt, {}, output, thinking,
                                                      std::nullopt, choice);
        bool finished = false;
        for (std::size_t off = 0; off < ids.size() && !finished; off += chunk) {
            const std::span<const ninfer::TokenId> part(ids.data() + off,
                                                        std::min(chunk, ids.size() - off));
            const auto decision =
                session.preview_model(part, 1u << 20, ninfer::FinishReason::OutputLimit);
            (void)session.commit_preview();
            finished = decision.finished();
            if (!finished && !session.pending_control_tokens().empty()) {
                const std::vector<ninfer::TokenId> ctrl(session.pending_control_tokens().begin(),
                                                        session.pending_control_tokens().end());
                finished = session.preview_control(ctrl, 1u << 20).finished();
                (void)session.commit_preview();
            }
        }
        if (!finished) {
            (void)session.preview_terminal(ninfer::FinishReason::StopToken);
            (void)session.commit_preview();
        }
        (void)session.take_tool_calls();
        (void)session.output_error();
    } catch (const std::exception&) {}
    return 0;
}
