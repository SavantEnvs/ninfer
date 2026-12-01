// .ninfer weight artifact container (header + JSON directory + payload) -> artifact::Reader,
// then validate and read every object the directory declares.
#include "artifact/reader.h"
#include "fuzz_common.h"

#include <cstddef>
#include <cstdint>
#include <exception>

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    fuzz::TempFile file(data, size, ".ninfer");
    try {
        ninfer::artifact::Reader reader(file.path());
        const auto& dir = reader.directory();
        for (const auto& [id, handle] : dir.object_index) {
            try {
                (void)reader.find(id);
                reader.validate_object(handle);
                auto bytes = reader.read_object(handle);
                (void)bytes;
            } catch (const std::exception&) {}
        }
    } catch (const std::exception&) {}
    return 0;
}
