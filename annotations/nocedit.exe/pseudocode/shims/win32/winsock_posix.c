/* POSIX socket wrappers - called from winsock.cpp to avoid name collisions.
 *
 * The extern "C" guard keeps symbols unmangled even when this file is compiled
 * as C++ (which the CMake shim target does via LANGUAGE CXX). winsock.cpp
 * declares these inside its own extern "C" block, so linkage must match. */

/* Compiles to nothing on Windows, where winsock_win32.c is the backend and
 * none of these headers exist. See the note at the top of that file. */
#if !defined(_WIN32)

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif

int nocturne_socket_socket(int domain, int type, int protocol) {
    return socket(domain, type, protocol);
}

/* Addresses arrive and leave in Winsock's layout, which opens with a 16-bit
 * family. Linux's matches it; BSD's, macOS's among them, opens with a length
 * byte and an 8-bit family, so a family the host wrote reads as 0x0210 and the
 * game refuses it. Everything after the family is laid out alike. */
static const struct sockaddr *host_address(const void *win, unsigned int *len,
                                           struct sockaddr_storage *host) {
    unsigned short family;
    if (win == NULL || *len < sizeof(family))
        return (const struct sockaddr *)win;
    if (*len > sizeof(*host))
        *len = sizeof(*host);
    memcpy(host, win, *len);
    memcpy(&family, win, sizeof(family));
    host->ss_family = (sa_family_t)family;
#if defined(__APPLE__)
    host->ss_len = (unsigned char)*len;
#endif
    return (const struct sockaddr *)host;
}

/* Hands back an address the host filled in, truncated to the caller's buffer
 * as POSIX does, and reports the host's length. */
static void win32_address(const struct sockaddr_storage *host, socklen_t host_len, void *win,
                          unsigned int *win_len) {
    unsigned short family = (unsigned short)host->ss_family;
    unsigned int copied = host_len < *win_len ? (unsigned int)host_len : *win_len;
    memcpy(win, host, copied);
    if (copied >= sizeof(family))
        memcpy(win, &family, sizeof(family));
    *win_len = (unsigned int)host_len;
}

int nocturne_socket_accept(int sockfd, void *addr, unsigned int *addrlen) {
    if (addr == NULL || addrlen == NULL)
        return accept(sockfd, NULL, NULL);
    struct sockaddr_storage host;
    socklen_t host_len = sizeof(host);
    int result = accept(sockfd, (struct sockaddr *)&host, &host_len);
    if (result >= 0)
        win32_address(&host, host_len, addr, addrlen);
    return result;
}

int nocturne_socket_bind(int sockfd, const void *addr, unsigned int addrlen) {
    struct sockaddr_storage host;
    const struct sockaddr *address = host_address(addr, &addrlen, &host);
    return bind(sockfd, address, addrlen);
}

int nocturne_socket_connect(int sockfd, const void *addr, unsigned int addrlen) {
    struct sockaddr_storage host;
    const struct sockaddr *address = host_address(addr, &addrlen, &host);
    return connect(sockfd, address, addrlen);
}

int nocturne_socket_getsockname(int sockfd, void *addr, unsigned int *addrlen) {
    struct sockaddr_storage host;
    socklen_t host_len = sizeof(host);
    int result = getsockname(sockfd, (struct sockaddr *)&host, &host_len);
    if (result == 0)
        win32_address(&host, host_len, addr, addrlen);
    return result;
}

int nocturne_socket_listen(int sockfd, int backlog) {
    return listen(sockfd, backlog);
}

int nocturne_socket_recv(int sockfd, void *buf, unsigned long len, int flags) {
    return (int)recv(sockfd, buf, len, flags);
}

int nocturne_socket_recvfrom(int sockfd, void *buf, unsigned long len, int flags, void *from,
                             unsigned int *fromlen) {
    if (from == NULL || fromlen == NULL)
        return (int)recvfrom(sockfd, buf, len, flags, NULL, NULL);
    struct sockaddr_storage host;
    socklen_t host_len = sizeof(host);
    int result = (int)recvfrom(sockfd, buf, len, flags, (struct sockaddr *)&host, &host_len);
    if (result >= 0)
        win32_address(&host, host_len, from, fromlen);
    return result;
}

int nocturne_socket_send(int sockfd, const void *buf, unsigned long len, int flags) {
    return (int)send(sockfd, buf, len, flags);
}

int nocturne_socket_sendto(int sockfd, const void *buf, unsigned long len, int flags,
                           const void *to, unsigned int tolen) {
    struct sockaddr_storage host;
    const struct sockaddr *address = host_address(to, &tolen, &host);
    return (int)sendto(sockfd, buf, len, flags, address, tolen);
}

/* The game passes Winsock's numbers for the socket-level options: SOL_SOCKET is
 * 0xffff there and each option has its own value. Those with the same meaning
 * and argument here are translated; any other is passed on and refused. */
static void win32_socket_option(int *level, int *optname) {
    if (*level != 0xffff)
        return;
    *level = SOL_SOCKET;
    switch (*optname) {
    case 0x0004:
        *optname = SO_REUSEADDR;
        break;
    case 0x0008:
        *optname = SO_KEEPALIVE;
        break;
    case 0x0020:
        *optname = SO_BROADCAST;
        break;
    case 0x1001:
        *optname = SO_SNDBUF;
        break;
    case 0x1002:
        *optname = SO_RCVBUF;
        break;
    default:
        break;
    }
}

int nocturne_socket_setsockopt(int sockfd, int level, int optname, const void *optval,
                               unsigned int optlen) {
    win32_socket_option(&level, &optname);
    return setsockopt(sockfd, level, optname, optval, optlen);
}

int nocturne_socket_shutdown(int sockfd, int how) {
    return shutdown(sockfd, how);
}

int nocturne_socket_close(int fd) {
    return close(fd);
}

int nocturne_socket_ioctl(int fd, unsigned long request, void *argp) {
    if (request == 0x8004667EUL) {
        /* FIONBIO with nowhere to read the setting from is a fault, as in Winsock. */
        if (argp == NULL) {
            errno = EFAULT;
            return -1;
        }
        int flags = fcntl(fd, F_GETFL, 0);
        if (flags < 0)
            return -1;
        int nonblock = *(unsigned int *)argp != 0;
        flags = nonblock ? (flags | O_NONBLOCK) : (flags & ~O_NONBLOCK);
        return fcntl(fd, F_SETFL, flags);
    }
    return ioctl(fd, request, argp);
}

struct hostent *nocturne_socket_gethostbyname(const char *name) {
    return gethostbyname(name);
}

unsigned long nocturne_socket_inet_addr(const char *cp) {
    return (unsigned long)inet_addr(cp);
}

int nocturne_socket_gethostname(char *name, unsigned long namelen) {
    return gethostname(name, namelen);
}

struct servent *nocturne_socket_getservbyport(int port, const char *proto) {
    return getservbyport(port, proto);
}

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* !_WIN32 */
