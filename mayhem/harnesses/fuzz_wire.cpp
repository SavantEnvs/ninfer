// Distributed worker control-plane frames: wire::decode_header over the first kHeaderBytes, then
// the message body through decode_rank_identity and decode_topology.
#include "distributed/wire.h"

#include <cstddef>
#include <cstdint>
#include <exception>
#include <span>

namespace wire = ninfer::distributed::wire;

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    std::span<const std::byte> bytes(reinterpret_cast<const std::byte*>(data), size);
    try {
        (void)wire::decode_header(bytes.first(std::min(size, wire::kHeaderBytes)));
    } catch (const std::exception&) {}
    auto body = size > wire::kHeaderBytes ? bytes.subspan(wire::kHeaderBytes) : bytes.subspan(size);
    try {
        wire::Decoder decoder(body);
        (void)wire::decode_rank_identity(decoder);
        decoder.finish();
    } catch (const std::exception&) {}
    try {
        wire::Decoder decoder(body);
        (void)wire::decode_topology(decoder);
        decoder.finish();
    } catch (const std::exception&) {}
    return 0;
}
