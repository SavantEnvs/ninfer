// Client-supplied image bytes (chat image_url data / media files) -> media::inspect_image and
// media::decode_image: ninfer's JPEG path (libjpeg error handling, size policy) and its FFmpeg glue
// for other image formats. Small decode limits keep each execution bounded.
#include "media/decode/decode.h"

#include <cstddef>
#include <cstdint>
#include <exception>
#include <span>

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    namespace media = ninfer::media::decode;
    std::span<const std::uint8_t> bytes(data, size);
    media::Policy policy;
    policy.max_bytes = 4u << 20;
    policy.max_decoded_pixels = 4u << 20;
    try {
        (void)media::inspect_image(bytes, policy);
    } catch (const std::exception&) {}
    try {
        auto image = media::decode_image(bytes, policy);
        (void)image;
    } catch (const std::exception&) {}
    return 0;
}
