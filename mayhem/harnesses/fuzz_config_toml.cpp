// ninfer.toml launch configuration and deployment files (toml++ + ninfer's schema layer).
#include "fuzz_common.h"
#include "product/config/options.h"
#include "product/config/schema.h"

#include <cstddef>
#include <cstdint>
#include <exception>

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    fuzz::TempFile file(data, size, ".toml");
    try {
        (void)ninfer::product::config_detail::read_config_file(file.path());
    } catch (const std::exception&) {}
    try {
        (void)ninfer::product::read_deployment_file(file.path());
    } catch (const std::exception&) {}
    return 0;
}
