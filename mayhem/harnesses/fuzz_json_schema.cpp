// Client-supplied structured-output constraints (response_format json_schema / regex / grammar /
// choice) -> text::prepare_json_schema + text::build_json_grammar.
// Input: first byte selects the constraint kind, the rest is the constraint source.
#include "ninfer/types.h"
#include "text/json_schema.h"

#include <xgrammar/xgrammar.h>

#include <cstddef>
#include <cstdint>
#include <exception>
#include <string>

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    if (size < 1) return -1;
    const std::uint8_t mode = data[0] % 5;
    std::string source(reinterpret_cast<const char*>(data + 1), size - 1);
    using ninfer::OutputConstraint;
    using ninfer::OutputConstraintKind;
    try {
        OutputConstraint constraint;
        switch (mode) {
        case 0: constraint = OutputConstraint::json_schema(ninfer::text::prepare_json_schema(source)); break;
        case 1: constraint = {OutputConstraintKind::Regex, source, {}}; break;
        case 2: constraint = OutputConstraint::grammar(source); break;
        case 3: {
            constraint.kind = OutputConstraintKind::Choice;
            std::size_t start = 0;
            for (std::size_t i = 0; i <= source.size(); ++i) {
                if (i == source.size() || source[i] == '\n') {
                    constraint.choices.push_back(source.substr(start, i - start));
                    start = i + 1;
                }
            }
            break;
        }
        default: constraint = OutputConstraint::json_object(); break;
        }
        (void)ninfer::text::build_json_grammar(constraint);
    } catch (const std::exception&) {}
    return 0;
}
