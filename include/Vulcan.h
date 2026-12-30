#ifndef VULCAN_H
#define VULCAN_H

#include <stdbool.h>
#include <stddef.h>

#define null NULL // NULL is too loud :(

int Vulcan_RandI(int min, int max);
float Vulcan_RandF(float min, float max);
double Vulcan_RandD(double min, double max);

#define VULCAN_MAJOR 0
#define VULCAN_MINOR 1
#define VULCAN_PATCH 0

typedef struct Vulcan Vulcan;

char *Vulcan_StringDup(const char* Target);

typedef enum {
    VULCAN_SUCCESS = 0,
    VULCAN_ERROR_NULL,
    VULCAN_ERROR_MEM,
    VULCAN_ERROR_INIT
} Vulcan_Status;

typedef struct {
    const char* name;
    bool debug;
} VulcanConfig;

Vulcan *Vulcan_Create(const VulcanConfig *config);
void Vulcan_Kill(Vulcan *State);

const char* Vulcan_GetName(const Vulcan *State);

bool Vulcan_IsInit(const Vulcan *State);

typedef struct {
    Vulcan_Status Status;
    char* Response;
    size_t LengthOfResponse;
} Vulcan_ReturnState;

Vulcan_ReturnState Vulcan_Invoke(Vulcan *State, const char* InvokeRequest);
void Vulcan_ClearResponse(Vulcan_ReturnState *Result);

#endif