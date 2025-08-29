#ifndef ASIO_C_H
#define ASIO_C_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Dummy structs
typedef struct AsioServer AsioServer;
typedef struct AsioConn AsioConn;

// Dummy function declarations
#ifdef __cplusplus
extern "C" {
#endif

AsioServer* asio_server_init(const char* address, int port);
void asio_close_server(AsioServer* server);
AsioConn* asio_server_accept(AsioServer* server);
void asio_close_conn(AsioConn* conn);
void asio_read(AsioConn* conn, char** buf, int* len, bool* err);
void asio_write(AsioConn* conn, const char* buf, size_t len, bool* err);
char* asio_get_buf(AsioConn* conn, uint32_t* capacity);

#ifdef __cplusplus
}
#endif

#endif // ASIO_C_H
