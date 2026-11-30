/*
 * HOSPITAL EMERGENCY ROOM PRIORITY QUEUE
 * DSA Project: Max Heap + Hash Table + Aging
 *
 * Compile: gcc hospital_er.c -o hospital_er
 * Run:     ./hospital_er
 *
 * Severity: 1 (least urgent) to 10 (most urgent).
 * Aging: each AGING_INTERVAL minutes waiting increases effective
 * priority by one, capped at 10. This is a classroom simulation,
 * not a clinical triage tool.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PATIENTS 10000
#define HASH_SIZE 32771
#define AGING_INTERVAL 5

typedef struct {
    int id;
    int severity;       /* original severity, 1..10 */
    int arrival_time;   /* simulated minutes */
    int order;          /* FIFO tie-breaker */
} Patient;

typedef struct {
    Patient data[MAX_PATIENTS];
    int size;
} MaxHeap;

typedef struct {
    int key;            /* patient ID */
    int index;          /* current heap index */
    int state;          /* 0 empty, 1 occupied, 2 deleted */
} HashEntry;

static MaxHeap heap;
static HashEntry id_map[HASH_SIZE];
static int current_time = 0;
static int next_id = 1001;
static int next_order = 0;

/* ---------- Hash table: patient ID -> heap index ---------- */
static unsigned hash_id(int id) {
    return ((unsigned)id * 2654435761u) % HASH_SIZE;
}

static int hash_find_slot(int id, int inserting) {
    unsigned start = hash_id(id);
    int first_deleted = -1;
    for (int step = 0; step < HASH_SIZE; step++) {
        int p = (start + (unsigned)step) % HASH_SIZE;
        if (id_map[p].state == 0)
            return (inserting && first_deleted >= 0) ? first_deleted : p;
        if (id_map[p].state == 2) {
            if (first_deleted < 0) first_deleted = p;
        } else if (id_map[p].key == id) {
            return p;
        }
    }
    return first_deleted;
}

static void map_set(int id, int index) {
    int p = hash_find_slot(id, 1);
    if (p >= 0) {
        id_map[p].key = id;
        id_map[p].index = index;
        id_map[p].state = 1;
    }
}

static int map_get(int id) {
    int p = hash_find_slot(id, 0);
    if (p < 0 || id_map[p].state != 1 || id_map[p].key != id) return -1;
    return id_map[p].index;
}

static void map_remove(int id) {
    int p = hash_find_slot(id, 0);
    if (p >= 0 && id_map[p].state == 1 && id_map[p].key == id)
        id_map[p].state = 2;
}

/* ---------- Heap priority and maintenance ---------- */
static int effective_priority(Patient p) {
    int waited = current_time - p.arrival_time;
    if (waited < 0) waited = 0;
    int value = p.severity + waited / AGING_INTERVAL;
    return value > 10 ? 10 : value;
}

/* Higher effective severity wins; earlier arrival/order breaks ties. */
static int higher(Patient a, Patient b) {
    int pa = effective_priority(a), pb = effective_priority(b);
    if (pa != pb) return pa > pb;
    if (a.arrival_time != b.arrival_time)
        return a.arrival_time < b.arrival_time;
    return a.order < b.order;
}

static void swap_nodes(int i, int j) {
    Patient temp = heap.data[i];
    heap.data[i] = heap.data[j];
    heap.data[j] = temp;
    map_set(heap.data[i].id, i);
    map_set(heap.data[j].id, j);
}

static void sift_up(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (!higher(heap.data[i], heap.data[parent])) break;
        swap_nodes(i, parent);
        i = parent;
    }
}

static void sift_down(int i) {
    while (1) {
        int left = 2 * i + 1, right = 2 * i + 2, best = i;
        if (left < heap.size && higher(heap.data[left], heap.data[best]))
            best = left;
        if (right < heap.size && higher(heap.data[right], heap.data[best]))
            best = right;
        if (best == i) break;
        swap_nodes(i, best);
        i = best;
    }
}

static void rebuild_heap(void) {
    /* Aging changes effective priorities as time passes.
       Rebuild restores the heap property before each menu operation. */
    for (int i = heap.size / 2 - 1; i >= 0; i--) sift_down(i);
}

static int insert_patient(Patient p) {
    if (heap.size >= MAX_PATIENTS) return 0;
    int i = heap.size++;
    heap.data[i] = p;
    map_set(p.id, i);
    sift_up(i);
    return 1;
}

static int remove_highest(Patient *out) {
    if (heap.size == 0) return 0;
    *out = heap.data[0];
    map_remove(out->id);
    heap.size--;
    if (heap.size > 0) {
        heap.data[0] = heap.data[heap.size];
        map_set(heap.data[0].id, 0);
        sift_down(0);
    }
    return 1;
}

static int update_severity(int id, int new_severity) {
    int i = map_get(id);
    if (i < 0 || new_severity < 1 || new_severity > 10) return 0;
    heap.data[i].severity = new_severity;
    sift_up(i);
    sift_down(i);
    return 1;
}

static void display_waiting(void) {
    if (heap.size == 0) {
        printf("\nNo patients are waiting.\n");
        return;
    }
    printf("\nID       Severity  Effective  Arrival(min)\n");
    printf("-------------------------------------------\n");
    for (int i = 0; i < heap.size; i++) {
        Patient p = heap.data[i];
        printf("%-8d %-9d %-10d %d\n", p.id, p.severity,
               effective_priority(p), p.arrival_time);
    }
    printf("(Heap-array order; root is treated first.)\n");
}

/* ---------- 10,000-patient simulation ---------- */
static void run_simulation(void) {
    /* Use an independent local heap state, then restore the menu heap. */
    MaxHeap saved_heap = heap;
    HashEntry saved_map[HASH_SIZE];
    memcpy(saved_map, id_map, sizeof(id_map));
    int saved_time = current_time, saved_id = next_id, saved_order = next_order;

    memset(&heap, 0, sizeof(heap));
    memset(id_map, 0, sizeof(id_map));
    current_time = 0;
    next_id = 1;
    next_order = 0;

    long long total_wait[11] = {0};
    int count[11] = {0};
    int max_wait[11] = {0};
    const int arrivals = 10000;
    const int service_interval = 2; /* one patient treated every 2 minutes */
    int next_arrival = 0, treated = 0;
    Patient p;

    while (treated < arrivals) {
        current_time++;
        /* One new patient arrives each minute until all 10,000 arrive. */
        if (next_arrival < arrivals) {
            Patient incoming;
            incoming.id = next_id++;
            incoming.severity = 1 + rand() % 10;
            incoming.arrival_time = current_time;
            incoming.order = next_order++;
            insert_patient(incoming);
            next_arrival++;
        }
        rebuild_heap();
        if (current_time % service_interval == 0 &&
            remove_highest(&p)) {
            int wait = current_time - p.arrival_time;
            int s = p.severity;
            total_wait[s] += wait;
            count[s]++;
            if (wait > max_wait[s]) max_wait[s] = wait;
            treated++;
        }
    }

    printf("\nSIMULATION: 10,000 patients; 1 arrival/minute; "
           "1 treatment/2 minutes; aging every %d minutes.\n", AGING_INTERVAL);
    printf("Severity  Patients  Average wait(min)  Maximum wait(min)\n");
    printf("-------------------------------------------------------\n");
    for (int s = 1; s <= 10; s++) {
        if (count[s] > 0)
            printf("%-9d %-9d %-18.2f %d\n", s, count[s],
                   (double)total_wait[s] / count[s], max_wait[s]);
        else
            printf("%-9d 0         No patients         No patients\n", s);
    }

    heap = saved_heap;
    memcpy(id_map, saved_map, sizeof(id_map));
    current_time = saved_time;
    next_id = saved_id;
    next_order = saved_order;
}

int main(void) {
    int choice;
    srand(42); /* fixed seed makes the demonstration reproducible */

    printf("==============================================\n");
    printf("     HOSPITAL EMERGENCY ROOM SYSTEM\n");
    printf("        MAX-HEAP + HASHING + AGING\n");
    printf("==============================================\n");

    do {
        printf("\nCurrent simulated time: %d minute(s)\n", current_time);
        printf("\n1. Register patient\n");
        printf("2. Treat most critical patient\n");
        printf("3. Update patient severity\n");
        printf("4. Display waiting patients\n");
        printf("5. Advance time by 5 minutes (apply aging)\n");
        printf("6. Run 10,000-patient simulation\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Invalid input.\n");
            continue;
        }

        if (choice == 1) {
            int severity;
            printf("Enter severity (1-10): ");
            if (scanf("%d", &severity) != 1 || severity < 1 || severity > 10) {
                int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}
                printf("Invalid severity. Please enter 1 to 10.\n");
                continue;
            }
            Patient p = {next_id++, severity, current_time, next_order++};
            if (insert_patient(p))
                printf("Patient registered. Patient ID: %d\n", p.id);
            else
                printf("Queue is full. Registration not possible.\n");
        } else if (choice == 2) {
            Patient treated;
            rebuild_heap();
            if (remove_highest(&treated))
                printf("Treat patient ID %d (severity %d, effective priority %d).\n",
                       treated.id, treated.severity, effective_priority(treated));
            else
                printf("No waiting patients.\n");
        } else if (choice == 3) {
            int id, severity;
            printf("Enter patient ID: ");
            if (scanf("%d", &id) != 1) { printf("Invalid ID.\n"); continue; }
            printf("Enter new severity (1-10): ");
            if (scanf("%d", &severity) != 1 || severity < 1 || severity > 10) {
                printf("Invalid severity.\n"); continue;
            }
            rebuild_heap();
            if (update_severity(id, severity))
                printf("Severity updated successfully.\n");
            else
                printf("Patient not found or invalid severity.\n");
        } else if (choice == 4) {
            rebuild_heap();
            display_waiting();
        } else if (choice == 5) {
            current_time += 5;
            rebuild_heap();
            printf("Time advanced. Waiting patients received aging priority.\n");
        } else if (choice == 6) {
            run_simulation();
        } else if (choice != 0) {
            printf("Please select a valid option.\n");
        }
    } while (choice != 0);

    printf("Thank you. Program terminated.\n");
    return 0;
}
