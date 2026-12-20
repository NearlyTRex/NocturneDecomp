#include "support/trisock/socket.h"

#include "platform/network.h"
#include "platform/udpsocket.h"

namespace nocturne::support {
namespace {

constexpr int kSocketError = -1;

} // namespace

// nocedit 0x005e1ae0
CSocket::CSocket(platform::INetwork &network) : network_(network) {}

// dropped: closeSocket, the platform socket closes when socket_ lets it go
// nocedit 0x005e1af0
CSocket::~CSocket() = default;

// dropped: closeSocket, resetting socket_ closes the open one
// nocedit 0x005e1b40
bool CSocket::createUDPSocket() {
    socket_.reset();
    socket_ = network_.createUDPSocket();
    return socket_ != nullptr;
}

// nocedit 0x005e1b70
bool CSocket::isSocketValid() const {
    return socket_ != nullptr;
}

// dropped: convertSockAddr, Winsock's sockaddr; the platform socket gives the sender as an
//   SNetworkAddr
// nocedit 0x005e1c20
int CSocket::receiveSocketData(std::span<std::byte> buffer, platform::SNetworkAddr *source_addr) {
    if (socket_ == nullptr) {
        return kSocketError;
    }
    return socket_->receiveSocketData(buffer, source_addr);
}

// dropped: buildSockaddrIn, Winsock's sockaddr; the platform socket takes the SNetworkAddr
// nocedit 0x005e1ca0
// bw1 0x0059cbc0
// bw2 0x005792e0
// bw3 0x0056fbb0
int CSocket::sendSocketData(std::span<const std::byte> data,
                            const platform::SNetworkAddr *dest_addr) {
    if (socket_ == nullptr || dest_addr == nullptr) {
        return kSocketError;
    }
    return socket_->sendSocketData(data, *dest_addr);
}

} // namespace nocturne::support
