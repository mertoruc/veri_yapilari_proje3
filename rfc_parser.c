#include <stdio.h>
#include <string.h>
#include "rfc_parser.h"

void parse_rfc9213(const char *header, Request *req) {
    // RFC 9213 varsayılan değerleri (Eğer parametreler eksikse)
    req->urgency = 3; 
    req->incremental = false;

    if (header == NULL) return;

    // "u=" parametresini ara ve değerini çıkar
    const char *u_pos = strstr(header, "u=");
    if (u_pos != NULL) {
        sscanf(u_pos, "u=%d", &req->urgency);
        // Güvenlik kontrolü: Sınırların dışındaysa varsayılana çek
        if (req->urgency < 0 || req->urgency > 7) {
            req->urgency = 3;
        }
    }

    // "i=" parametresini ara
    const char *i_pos = strstr(header, "i=");
    if (i_pos != NULL) {
        if (strstr(i_pos, "?1") != NULL) {
            req->incremental = true;
        } else if (strstr(i_pos, "?0") != NULL) {
            req->incremental = false;
        }
    }
}