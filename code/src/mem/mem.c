#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mem.h"

static void vider(void) { int c; while ((c = getchar()) != '\n' && c != EOF) {} }
static int lire_i(const char *q) { int v; printf("%s", q); while (scanf("%d", &v) != 1) { vider(); printf("Invalide: "); } vider(); return v; }
static double lire_d(const char *q) { double v; printf("%s", q); while (scanf("%lf", &v) != 1) { vider(); printf("Invalide: "); } vider(); return v; }

void mem_pagination_init(MemPaginationCtx *ctx, int ps, int nf, int te, double t_tlb, double t_mem) {
    memset(ctx, 0, sizeof(*ctx));
    ctx->page_size = ps > 0 ? ps : 64;
    ctx->num_frames = (nf > 0 && nf <= MEM_MAX_FRAMES) ? nf : 4;
    ctx->tlb_size = (te > 0 && te <= MEM_TLB_SIZE) ? te : 4;
    ctx->tlb_access_ns = t_tlb >= 0 ? t_tlb : 10.0;
    ctx->mem_access_ns = t_mem > 0 ? t_mem : 100.0;
    for (int i = 0; i < MEM_MAX_FRAMES; i++) { ctx->page_table[i] = -1; ctx->frame_page[i] = -1; ctx->frame_load_order[i] = -1; ctx->frame_last_used[i] = -1; }
    for (int i = 0; i < MEM_TLB_SIZE; i++) { ctx->tlb[i].page = -1; ctx->tlb[i].frame = -1; ctx->tlb[i].valid = false; }
}

bool mem_translate_address(MemPaginationCtx *ctx, int addr, int *p, int *o, int *f, int *pa, bool *hit, bool *fault) {
    if (!ctx || addr < 0) return false;
    int page = addr / ctx->page_size, off = addr % ctx->page_size, frame = -1;
    *hit = *fault = false; ctx->time_tick++;
    for (int i = 0; i < ctx->tlb_size; i++) if (ctx->tlb[i].valid && ctx->tlb[i].page == page) { frame = ctx->tlb[i].frame; *hit = true; ctx->tlb_hits++; break; }
    if (!*hit) {
        ctx->tlb_misses++;
        if (page < MEM_MAX_FRAMES && ctx->page_table[page] != -1) { frame = ctx->page_table[page]; }
        else {
            *fault = true; ctx->page_faults++; int slot = 0;
            for (int i = 0; i < ctx->num_frames; i++) if (ctx->frame_page[i] == -1) { slot = i; break; }
            if (ctx->frame_page[slot] != -1) {
                int old = ctx->frame_page[slot]; if (old < MEM_MAX_FRAMES) ctx->page_table[old] = -1;
                for (int i = 0; i < ctx->tlb_size; i++) if (ctx->tlb[i].page == old) ctx->tlb[i].valid = false;
            }
            frame = slot; ctx->frame_page[slot] = page; ctx->frame_load_order[slot] = ctx->next_order++;
            if (page < MEM_MAX_FRAMES) ctx->page_table[page] = frame;
        }
        int t = ctx->time_tick % ctx->tlb_size;
        ctx->tlb[t].page = page; ctx->tlb[t].frame = frame; ctx->tlb[t].valid = true;
    }
    if (p) *p = page; if (o) *o = off; if (f) *f = frame; if (pa) *pa = frame * ctx->page_size + off;
    return true;
}

double mem_compute_eat(const MemPaginationCtx *ctx) {
    int tot = ctx->tlb_hits + ctx->tlb_misses;
    double hr = tot > 0 ? (double)ctx->tlb_hits / tot : 0.0;
    return ctx->tlb_access_ns + hr * ctx->mem_access_ns + (1.0 - hr) * (2.0 * ctx->mem_access_ns);
}

static void sim_remp(const int *refs, int n, int nf, int mode) {
    int fr[MEM_MAX_FRAMES], ord[MEM_MAX_FRAMES], faults = 0;
    for (int i = 0; i < nf; i++) { fr[i] = -1; ord[i] = 0; }
    for (int i = 0; i < n; i++) {
        int p = refs[i], hit = 0;
        for (int f = 0; f < nf; f++) if (fr[f] == p) { hit = 1; if (mode == 2) ord[f] = i; break; }
        if (!hit) {
            faults++; int s = -1;
            for (int f = 0; f < nf; f++) if (fr[f] == -1) { s = f; break; }
            if (s == -1) {
                s = 0;
                if (mode == 3) {
                    int far = -1;
                    for (int f = 0; f < nf; f++) {
                        int nxt = n + 1; for (int k = i + 1; k < n; k++) if (refs[k] == fr[f]) { nxt = k; break; }
                        if (nxt > far) { far = nxt; s = f; }
                    }
                } else { for (int f = 1; f < nf; f++) if (ord[f] < ord[s]) s = f; }
            }
            fr[s] = p; ord[s] = i;
        }
        printf("Etape %d (ref=%d) -> %s\n", i + 1, p, hit ? "HIT" : "DEFAUT");
    }
    printf("Defauts: %d/%d\n", faults, n);
}

void menu_memoire(void) {
    MemPaginationCtx ctx; mem_pagination_init(&ctx, 64, 4, 4, 10.0, 100.0);
    int c = -1;
    while (c != 0) {
        printf("\n1.Traduction  2.FIFO  3.LRU  4.Optimal  5.TLB/EAT  0.Retour\nChoix: ");
        c = lire_i("");
        if (c == 1) {
            int p, o, f, pa; bool h, fl;
            if (mem_translate_address(&ctx, lire_i("Adresse: "), &p, &o, &f, &pa, &h, &fl))
                printf("page=%d off=%d cadre=%d phys=%d TLB=%s %s\n", p, o, f, pa, h ? "HIT" : "MISS", fl ? "DEFAUT" : "OK");
        } else if (c >= 2 && c <= 4) {
            int n = lire_i("Nb refs: "), refs[MEM_MAX_REFS];
            if (n > MEM_MAX_REFS) n = MEM_MAX_REFS;
            for (int i = 0; i < n; i++) refs[i] = lire_i("Page: ");
            sim_remp(refs, n, lire_i("Cadres: "), c);
        } else if (c == 5) {
            ctx.tlb_access_ns = lire_d("TLB (ns): "); ctx.mem_access_ns = lire_d("MEM (ns): ");
            printf("EAT = %.2f ns\n", mem_compute_eat(&ctx));
        }
    }
}
