#include "asio_c.h"
#include <stdlib.h>

#include <stdio.h>

// Dummy implementations
AsioServer* asio_server_init(const char* address, int port) {
    printf("DUMMY ASIO: Initializing server at %s:%d\n", address, port);
    return (AsioServer*)malloc(1);
}
void asio_close_server(AsioServer* server) { free(server); }
AsioConn* asio_server_accept(AsioServer* server) { return NULL; } // Return NULL to avoid infinite loop in test
void asio_close_conn(AsioConn* conn) { free(conn); }
void asio_read(AsioConn* conn, char** buf, int* len, bool* err) { *err = true; } // Return error to stop loops
void asio_write(AsioConn* conn, const char* buf, size_t len, bool* err) { *err = false; }
char* asio_get_buf(AsioConn* conn, uint32_t* capacity) { return (char*)malloc(1024); }
