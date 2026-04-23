#include <stdio.h>
#include "rfc_parser.h"
#include "min_heap.h"

int main() {
    printf("--- Moduler API Gateway Istek Zamanlayicisi Baslatildi ---\n\n");

    // Başlangıç kapasitesi 2 olan bir heap oluşturuyoruz. 
    // 3. eleman eklendiğinde realloc çalışarak kapasiteyi 4 yapacak.
    MinHeap *scheduler = create_heap(2);

    // Gelen ham HTTP İstekleri (Demo Senaryosu)
    struct {
        int id;
        char path[256];
        char header[256];
    } raw_requests[] = {
        {1, "/api/arka_plan_yedekleme", "Priority: u=7, i=?1"},   // Düşük öncelik
        {2, "/api/kullanici_girisi", "Priority: u=0, i=?0"},      // En yüksek öncelik
        {3, "/api/veri_cekme", "Priority: u=3, i=?1"},            // Orta öncelik
        {4, "/api/sistem_raporu", "Priority: u=5, i=?1"},         // Düşük-Orta öncelik
        {5, "/api/odeme_onayi", "Priority: u=1, i=?0"}            // Yüksek öncelik
    };

    int num_requests = sizeof(raw_requests) / sizeof(raw_requests[0]);

    printf("[+] Istekler kuyruga ekleniyor...\n");
    for (int i = 0; i < num_requests; i++) {
        Request req;
        req.request_id = raw_requests[i].id;
        snprintf(req.path, sizeof(req.path), "%s", raw_requests[i].path);
        
        // Header'ı parse et
        parse_rfc9213(raw_requests[i].header, &req);
        
        // Heap'e ekle
        insert(scheduler, req);
        printf("  -> Eklendi: ID: %d | Path: %-25s | Urgency: %d\n", req.request_id, req.path, req.urgency);
    }

    printf("\n[!] Kuyruk kapasitesi asildigi icin REALLOC basariyla calisti!\n");
    printf("\n[+] API Gateway Istekleri Islemeye Basliyor (Isleme Sirasi)...\n");
    printf("----------------------------------------------------------------\n");

    // Kuyruk boşalana kadar elemanları çıkar
    while (!is_empty(scheduler)) {
        Request next_req = extract_min(scheduler);
        printf("ISLENIYOR -> ID: %d | Urgency: %d | Incremental: %-5s | Path: %s\n", 
                next_req.request_id, 
                next_req.urgency, 
                next_req.incremental ? "true" : "false", 
                next_req.path);
    }

    // İşlem bittikten sonra belleği serbest bırak
    free_heap(scheduler);
    printf("\n[+] Sistem bellegi basariyla temizlendi. Kapaniliyor...\n");

    return 0;
}