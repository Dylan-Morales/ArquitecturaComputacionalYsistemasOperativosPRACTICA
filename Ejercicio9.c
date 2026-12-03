#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#define RESET    "\033[0m"
#define BOLD     "\033[1m"
#define DIM      "\033[2m"
#define ROJO     "\033[31m"
#define VERDE    "\033[32m"
#define AMARILLO "\033[33m"
#define AZUL     "\033[34m"
#define MAGENTA  "\033[35m"
#define CIAN     "\033[36m"
#define BG_VERDE "\033[42m"
#define BG_ROJO  "\033[41m"
#define BG_GRIS  "\033[100m"
#define SM_NONE 0xFFFFFFFFu        

typedef struct {
    uint32_t index;            
    uint32_t generation;            
} SlotKey;

typedef struct {
    uint32_t generation;           
    uint32_t dense_index;            
    uint32_t next_free;             
    bool     occupied;
} Slot;

typedef struct {
    size_t         elem_size;       
    Slot          *slots;         
    unsigned char *data;             
    uint32_t      *data_to_slot;     
    uint32_t       size;            
    uint32_t       capacity;        
    uint32_t       free_head;       
} SlotMap;
typedef void (*SlotmapPrinter)(const void *elem);
static const SlotKey SLOTKEY_INVALIDA = { SM_NONE, 0 };
static bool sm_grow(SlotMap *sm) {
    uint32_t old_cap = sm->capacity;
    uint32_t new_cap = old_cap ? old_cap * 2 : 4;

    Slot *s = realloc(sm->slots, (size_t)new_cap * sizeof(Slot));
    if (!s) return false;
    sm->slots = s;

    unsigned char *d = realloc(sm->data, (size_t)new_cap * sm->elem_size);
    if (!d) return false;
    sm->data = d;

    uint32_t *m = realloc(sm->data_to_slot, (size_t)new_cap * sizeof(uint32_t));
    if (!m) return false;
    sm->data_to_slot = m;

    for (uint32_t i = old_cap; i < new_cap; i++) {
        sm->slots[i].generation  = 0;
        sm->slots[i].dense_index = SM_NONE;
        sm->slots[i].occupied    = false;
        sm->slots[i].next_free   = (i + 1 < new_cap) ? i + 1 : SM_NONE;
    }
    sm->free_head = old_cap;
    sm->capacity  = new_cap;
    return true;
}

static bool sm_clave_valida(const SlotMap *sm, SlotKey k) {
    if (!sm || k.index == SM_NONE || k.index >= sm->capacity) return false;
    const Slot *s = &sm->slots[k.index];
    return s->occupied && s->generation == k.generation;
}

SlotMap *slotmap_create(size_t elem_size, uint32_t capacidad_inicial) {
    if (elem_size == 0) return NULL;
    SlotMap *sm = calloc(1, sizeof(SlotMap));
    if (!sm) return NULL;
    sm->elem_size = elem_size;
    sm->free_head = SM_NONE;
    while (sm->capacity < capacidad_inicial || sm->capacity == 0) {
        if (!sm_grow(sm)) {
            free(sm->slots); free(sm->data); free(sm->data_to_slot); free(sm);
            return NULL;
        }
        if (capacidad_inicial == 0) break;
    }
    return sm;
}
SlotKey slotmap_insert(SlotMap *sm, const void *elem) {
    if (!sm || !elem) return SLOTKEY_INVALIDA;
    if (sm->free_head == SM_NONE && !sm_grow(sm)) return SLOTKEY_INVALIDA;

    uint32_t idx = sm->free_head;          
    Slot *s = &sm->slots[idx];
    sm->free_head = s->next_free;

    s->occupied    = true;
    s->dense_index = sm->size;                 
    s->next_free   = SM_NONE;

    memcpy(sm->data + (size_t)sm->size * sm->elem_size, elem, sm->elem_size);
    sm->data_to_slot[sm->size] = idx;
    sm->size++;

    SlotKey k = { idx, s->generation };
    return k;
}

bool slotmap_erase(SlotMap *sm, SlotKey k) {
    if (!sm_clave_valida(sm, k)) return false;

    Slot *s = &sm->slots[k.index];
    uint32_t hueco = s->dense_index;
    uint32_t ultimo = sm->size - 1;

    if (hueco != ultimo) {
        memcpy(sm->data + (size_t)hueco * sm->elem_size,
               sm->data + (size_t)ultimo * sm->elem_size, sm->elem_size);
        uint32_t slot_movido = sm->data_to_slot[ultimo];
        sm->data_to_slot[hueco] = slot_movido;
        sm->slots[slot_movido].dense_index = hueco; 
    }
    sm->size--;
    s->occupied    = false;
    s->generation++;
    s->dense_index = SM_NONE;
    s->next_free   = sm->free_head;
    sm->free_head  = k.index;
    return true;
}
void *slotmap_get(const SlotMap *sm, SlotKey k) {
    if (!sm_clave_valida(sm, k)) return NULL;
    return sm->data + (size_t)sm->slots[k.index].dense_index * sm->elem_size;
}

/* Libera toda la memoria del slotmap */
void slotmap_destroy(SlotMap *sm) {
    if (!sm) return;
    free(sm->slots);
    free(sm->data);
    free(sm->data_to_slot);
    free(sm);
}
#define SM_GET(T, sm, k) ((T *)slotmap_get((sm), (k)))
static void imprimir_hex(const unsigned char *p, size_t n) {
    size_t mostrar = n > 12 ? 12 : n;
    for (size_t i = 0; i < mostrar; i++) printf("%02X ", p[i]);
    if (n > mostrar) printf("...");
}

void slotmap_visualizar(const SlotMap *sm, const char *titulo, SlotmapPrinter pr) {
    printf("\n" BOLD CIAN "==================== %s ====================" RESET "\n", titulo);

    /* ---- Resumen ---- */
    size_t bytes_slots = (size_t)sm->capacity * sizeof(Slot);
    size_t bytes_data  = (size_t)sm->capacity * sm->elem_size;
    size_t bytes_map   = (size_t)sm->capacity * sizeof(uint32_t);
    printf(BOLD "Elementos: " RESET VERDE "%u" RESET "   " BOLD "Capacidad: " RESET AMARILLO "%u" RESET
           "   " BOLD "Libres: " RESET ROJO "%u" RESET "   " BOLD "Tam. elemento: " RESET "%zu bytes\n",
           sm->size, sm->capacity, sm->capacity - sm->size, sm->elem_size);
    printf(BOLD "Memoria reservada: " RESET "slots=%zu B + data=%zu B + data_to_slot=%zu B = " BOLD "%zu B" RESET "\n",
           bytes_slots, bytes_data, bytes_map, bytes_slots + bytes_data + bytes_map);

    /* ---- Mapa de bloques ---- */
    printf("\n" BOLD "Mapa de SLOTS" RESET "  (" BG_VERDE "  " RESET " ocupado  " BG_ROJO "  " RESET " libre)\n  ");
    for (uint32_t i = 0; i < sm->capacity; i++)
        printf("%s %u " RESET " ", sm->slots[i].occupied ? BG_VERDE : BG_ROJO, i);
    printf("\n");

    printf(BOLD "Mapa de DATOS" RESET "  (" BG_VERDE "  " RESET " en uso  " BG_GRIS "  " RESET " reservado sin usar)\n  ");
    for (uint32_t i = 0; i < sm->capacity; i++)
        printf("%s %u " RESET " ", i < sm->size ? BG_VERDE : BG_GRIS, i);
    printf("\n");

    /* ---- Tabla de slots ---- */
    printf("\n" BOLD AMARILLO "Tabla de SLOTS" RESET " (indireccion)\n");
    printf(DIM "  slot | generacion | estado   | detalle\n" RESET);
    for (uint32_t i = 0; i < sm->capacity; i++) {
        const Slot *s = &sm->slots[i];
        if (s->occupied) {
            printf("  %4u | %10u | " VERDE "OCUPADO" RESET  "  | -> data[%u]\n",
                   i, s->generation, s->dense_index);
        } else {
            printf("  %4u | %10u | " ROJO "LIBRE  " RESET "  | siguiente libre: ", i, s->generation);
            if (s->next_free == SM_NONE) printf(DIM "NINGUNO" RESET "\n");
            else                         printf("%u\n", s->next_free);
        }
    }

    /* ---- Arreglo denso ---- */
    printf("\n" BOLD AZUL "Arreglo DENSO 'data'" RESET " (elementos contiguos)\n");
    printf(DIM "  pos  | slot | contenido\n" RESET);
    for (uint32_t i = 0; i < sm->size; i++) {
        const void *elem = sm->data + (size_t)i * sm->elem_size;
        printf("  %4u | %4u | ", i, sm->data_to_slot[i]);
        if (pr) pr(elem);
        else    imprimir_hex(elem, sm->elem_size);
        printf("\n");
    }
    if (sm->size == 0) printf(DIM "  (vacio)\n" RESET);
    if (sm->size < sm->capacity)
        printf(DIM "  pos %u..%u: reservado, sin usar\n" RESET, sm->size, sm->capacity - 1);

    /* ---- Lista libre ---- */
    printf("\n" BOLD MAGENTA "Lista libre" RESET ": ");
    uint32_t f = sm->free_head;
    if (f == SM_NONE) printf(ROJO "(sin slots libres)" RESET);
    while (f != SM_NONE) {
        printf(MAGENTA "[%u]" RESET " -> ", f);
        f = sm->slots[f].next_free;
        if (f == SM_NONE) printf(DIM "NINGUNO" RESET);
    }
    printf("\n");
}
typedef struct {
    char  nombre[16];
    int   vida;
    float x, y;
} Jugador;

static void imprimir_jugador(const void *p) {
    const Jugador *j = (const Jugador *)p;
    printf(AMARILLO "%-8s" RESET " vida=%3d  pos=(%.1f, %.1f)", j->nombre, j->vida, j->x, j->y);
}

static void imprimir_int(const void *p) {
    printf(CIAN "%d" RESET, *(const int *)p);
}

static void pausar(void) {
    printf(DIM "\n[Enter para continuar]" RESET);
    fflush(stdout);
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

static Jugador nuevo_jugador(const char *nombre, int vida, float x, float y) {
    Jugador j;
    memset(&j, 0, sizeof(j));
    strncpy(j.nombre, nombre, sizeof(j.nombre) - 1);
    j.vida = vida; j.x = x; j.y = y;
    return j;
}
int main(void) {
    printf(BOLD "=== DEMOSTRACION DE SLOTMAP GENERICO ===" RESET "\n");
    SlotMap *sm = slotmap_create(sizeof(Jugador), 4);
    if (!sm) { fprintf(stderr, "Sin memoria\n"); return 1; }

    const char *nombres[5] = { "Ana", "Luis", "Marta", "Pedro", "Sofia" };
    SlotKey claves[5];

    printf("\n" BOLD "1) Insertamos 5 jugadores (capacidad inicial 4 -> crece a 8)" RESET "\n");
    for (int i = 0; i < 5; i++) {
        Jugador j = nuevo_jugador(nombres[i], 100 - i * 10, (float)i, (float)i * 2);
        claves[i] = slotmap_insert(sm, &j);
        printf("  insert(%s) -> clave (slot=%u, gen=%u)\n",
               nombres[i], claves[i].index, claves[i].generation);
    }
    slotmap_visualizar(sm, "DESPUES DE 5 INSERT", imprimir_jugador);
    pausar();

    printf("\n" BOLD "2) Borramos a Luis y a Ana" RESET " (el ultimo dato ocupa el hueco)\n");
    printf("  erase(Luis) -> %s\n", slotmap_erase(sm, claves[1]) ? VERDE "ok" RESET : ROJO "fallo" RESET);
    printf("  erase(Ana)  -> %s\n", slotmap_erase(sm, claves[0]) ? VERDE "ok" RESET : ROJO "fallo" RESET);
    slotmap_visualizar(sm, "DESPUES DE 2 ERASE", imprimir_jugador);
    pausar();
    printf("\n" BOLD "3) Probamos get()" RESET "\n");
    Jugador *p = SM_GET(Jugador, sm, claves[2]);
    printf("  get(Marta) -> %s\n", p ? p->nombre : "NULL");
    p = SM_GET(Jugador, sm, claves[1]);
    printf("  get(Luis, clave vieja) -> %s " DIM "(la clave ya no es valida)" RESET "\n",
           p ? p->nombre : ROJO "NULL" RESET);
    printf("  erase(Luis otra vez) -> %s\n",
           slotmap_erase(sm, claves[1]) ? "ok" : ROJO "fallo (clave obsoleta)" RESET);
    printf("\n" BOLD "4) Insertamos 2 jugadores nuevos: reutilizan slots libres con generacion + 1" RESET "\n");
    Jugador n1 = nuevo_jugador("Diego", 80, 9.0f, 9.0f);
    Jugador n2 = nuevo_jugador("Elena", 70, 7.5f, 3.5f);
    SlotKey k1 = slotmap_insert(sm, &n1);
    SlotKey k2 = slotmap_insert(sm, &n2);
    printf("  insert(Diego) -> clave (slot=%u, gen=%u)\n", k1.index, k1.generation);
    printf("  insert(Elena) -> clave (slot=%u, gen=%u)\n", k2.index, k2.generation);
    p = SM_GET(Jugador, sm, claves[1]);
    printf("  get(Luis, clave vieja) -> %s " DIM "(sigue invalida aunque el slot se reutilizo)" RESET "\n",
           p ? p->nombre : ROJO "NULL" RESET);
    slotmap_visualizar(sm, "DESPUES DE REUTILIZAR SLOTS", imprimir_jugador);
    pausar();
    printf("\n" BOLD "5) destroy()" RESET "\n");
    slotmap_destroy(sm);
    printf("  Memoria liberada.\n");
    printf("\n" BOLD "6) Mismo slotmap, otro tipo: int (sin printer -> se podria ver en hexadecimal)" RESET "\n");
    SlotMap *si = slotmap_create(sizeof(int), 0);
    int valores[3] = { 10, 20, 30 };
    SlotKey ki[3];
    for (int i = 0; i < 3; i++) ki[i] = slotmap_insert(si, &valores[i]);
    slotmap_erase(si, ki[0]);
    slotmap_visualizar(si, "SLOTMAP DE ENTEROS", imprimir_int);
    slotmap_visualizar(si, "SLOTMAP DE ENTEROS (en hexadecimal)", NULL);
    slotmap_destroy(si);
    return 0;
}