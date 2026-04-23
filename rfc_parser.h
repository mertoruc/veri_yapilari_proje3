#ifndef RFC_PARSER_H
#define RFC_PARSER_H

#include <stdbool.h>

// İsteğin temel yapısı
typedef struct {
    int request_id;
    int urgency;        // 0 (En yüksek) - 7 (En düşük)
    bool incremental;   // true (?1) veya false (?0)
    char path[256];     // İstek atılan URL
} Request;

// Header string'ini alıp Request yapısını dolduran fonksiyon
void parse_rfc9213(const char *header, Request *req);

#endif