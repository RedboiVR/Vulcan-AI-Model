#include "VTA.h"

VTA_Embed *VTA_EmbedCreate(const VTA_Conf *Configuration){
    if (!Configuration) return null;
    if (Configuration->VocabularySize == 0) return null;
    if (Configuration->EmbedSize == 0) return null;

    size_t Shape[] = {
        Configuration->VocabularySize,
        Configuration->EmbedSize
    };
    VTA_Tensor *Weights = VTA_TensorCreate(2, Shape);
    if (!Weights) return null;
    VTA_Embed *Embed = calloc(1, sizeof(VTA_Embed));
    if (!Embed) {
        VTA_TensorKill(Weights);
        return null;
    }
    Embed->Weights = Weights;
    return Embed;
}

void VTA_EmbedKill(VTA_Embed *Embed){
    if (!Embed) return;
    VTA_TensorKill(Embed->Weights);
    free(Embed);
}

bool VTA_EmbedReset(VTA_Embed *Embed){
    if (!Embed) return false;
    if (!Embed->Weights) return false;

    return VTA_TensorFill(Embed->Weights, 0.0f);
}

// this shit so fucking easy i wrote it in a one liner.
// take that chatgpt
VTA_Tensor *VTA_EmbedGet(VTA_Embed *Embed) {return Embed && Embed->Weights ? Embed->Weights : null;}

bool VTA_EmbedSet(VTA_Embed *Embed, const VTA_Tensor *Weights){
    if ((!Embed) || (!Embed->Weights)) return false;
    if (!Weights) return false;
    return VTA_TensorCopyOver(Embed->Weights, Weights);
}

bool VTA_EmbedInit(VTA_Embed *Embed){
    if ((!Embed) || (!Embed->Weights)) return false;
    if (
        (!Embed->Weights->Data) ||
        (!Embed->Weights->Dimensions) ||
        (!Embed->Weights->PerDimension)
    ) return false;
    if (
        (!Embed->Weights->PerDimension[0]) ||
        (!Embed->Weights->PerDimension[1])
    ) return false;
    if (Embed->Weights->Dimensions != 2) return false;

    size_t EmbedSize = Embed->Weights->PerDimension[1];
    VTA_Float Limit = sqrtf(3.0f / (VTA_Float)EmbedSize);
    for (size_t i=0; i<VTA_TensorGetElementCount(Embed->Weights); i++){
        Embed->Weights->Data[i] = Vulcan_RandF(-Limit, Limit);
    }
    return true;
}

bool VTA_EmbedLookup(
    const VTA_Embed *Embed,
    const size_t *TokenIDs,
    size_t TokenCount,
    VTA_Tensor *Output
){
    if ((!Embed) || (!Embed->Weights)) return false;
    if (!TokenIDs) return false;
    if (!TokenCount) return false;
    if (!Output) return false;
    if (!Output->Data) return false;
    if ((!Output->PerDimension) || (Output->Dimensions != 2)) return false;
    if (
        (!Embed->Weights->Data) ||
        (!Embed->Weights->PerDimension) ||
        (Embed->Weights->Dimensions != 2)
    ) return false;
    size_t VocabSize = Embed->Weights->PerDimension[0];
    size_t EmbedSize = Embed->Weights->PerDimension[1];
    if ((!VocabSize) || (!EmbedSize)) return false;
    size_t ExpectedShape[] = {
        TokenCount,
        EmbedSize
    };
    if (
        (Output->PerDimension[0] != ExpectedShape[0]) ||
        (Output->PerDimension[1] != ExpectedShape[1])
    ) return false;
    for (size_t i=0; i<TokenCount; i++){
        if (TokenIDs[i] >= VocabSize) return false;
    }
    for (size_t i=0; i<TokenCount; i++){
        memcpy(
            Output->Data + i * EmbedSize,
            Embed->Weights->Data + TokenIDs[i] * EmbedSize,
            EmbedSize * sizeof(VTA_Float)
        );
    }
    return true;
}