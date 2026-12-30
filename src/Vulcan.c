// Not to be confused with the popular graphics API 'Vulkan'
#include "../include/Vulcan.h"

#include <stdlib.h>
#include <string.h>

char *Vulcan_StringDup(const char* Target){
    if (!Target) return null;

    size_t Len = strlen(Target) + 1;
    char *Copy = malloc(Len);

    // potential undefined behavior if Copy is null
    if (!Copy) return null;

    memcpy(Copy, Target, Len);
    return Copy;
}

typedef struct Vulcan {
    const char *Name;

    bool Debug;
    bool Initialized;
} Vulcan;

Vulcan *Vulcan_Create(const VulcanConfig *config){
    Vulcan *NewState = calloc(1, sizeof(Vulcan));
    if (!NewState) return null;
    if (!config) {
        NewState->Debug = false;
        NewState->Name = Vulcan_StringDup("Vulcan");
        if (!NewState->Name){
            free(NewState);
            return null;
        }
        NewState->Initialized = true;
        return NewState;
    };
    NewState->Name = Vulcan_StringDup(config->name ? config->name : "Vulcan");
    NewState->Debug = config->debug;
    if (!NewState->Name){
        free(NewState);
        return null;
    }
    NewState->Initialized = true;
    return NewState;
}
void Vulcan_Kill(Vulcan *State){
    if (!State) return;

    free((void*)State->Name);
    State->Name = null;
    free(State);
}

const char* Vulcan_GetName(const Vulcan *State){
    if (!State) return null;
    return State->Name;
}

bool Vulcan_IsInit(const Vulcan *State){
    return State ? State->Initialized : false;
}

Vulcan_ReturnState Vulcan_Invoke(Vulcan *State, const char* InvokeRequest){
    Vulcan_ReturnState Result = {0};
    if (!State){
        Result.Status = VULCAN_ERROR_NULL;
        return Result;
    }
    if (!State->Initialized){
        Result.Status = VULCAN_ERROR_INIT;
        return Result;
    }
    if (!InvokeRequest || strlen(InvokeRequest) == 0){
        Result.Status = VULCAN_ERROR_NULL;
        return Result;
    }

    return Result;
}
// Result must be NULL or a valid Vulcan_ReturnState.
// Result->Response must be NULL or allocated by Vulcan.
void Vulcan_ClearResponse(Vulcan_ReturnState *Result){
    if (!Result) return;

    free(Result->Response);
    Result->Response = null;

    Result->LengthOfResponse = 0;
    Result->Status = VULCAN_SUCCESS;
}