#include "VTA.h"

typedef struct VTAModel {
    VTA_Conf Config;
    bool Initialized;
} VTAModel;

VTAModel *VTA_Create(const VTA_Conf *Config){
    if (!Config) return null;
    // create after config is sure of existing
    VTAModel *Model = calloc(1, sizeof(VTAModel));
    if (!Model) return null;

    Model->Config = *Config;

    Model->Initialized = true;

    return Model;
}
void VTA_Kill(VTAModel *Model){
    if (!Model) return;
    free(Model);
}
bool VTA_IsInit(VTAModel *Model){
    return Model ? Model->Initialized : false;
}

bool VTA_ConfValidate(const VTA_Conf *Configuration){
    if (!Configuration) return false;

    if (!Configuration->AttentionHeads) return false;
    if (!Configuration->ContextLen) return false;
    if (!Configuration->EmbedSize) return false;
    if (!Configuration->TransformerLayers) return false;
    if (!Configuration->VocabularySize) return false;

    // if you modulo the embed size and the attention heads
    // do you get zero? if not, return false.
    if (
        Configuration->EmbedSize %
        Configuration->AttentionHeads 
        != 0
    ) return false;

    return true;
}

VTA_Conf VTA_GetConfiguration(const VTAModel *Model){
    return Model ? Model->Config : (VTA_Conf){0};
}

size_t VTA_GetConfParam(const VTA_Conf *Config, VTA_ConfParam Param){
    if (!Config) return 0;

    switch(Param){
        case VTA_CONF_VOCABULARY_SIZE:
            return Config->VocabularySize;
        case VTA_CONF_EMBED_SIZE:
            return Config->EmbedSize;
        case VTA_CONF_ATTENTION_HEADS:
            return Config->AttentionHeads;
        case VTA_CONF_TRANSFORMER_LAYERS:
            return Config->TransformerLayers;
        case VTA_CONF_CONTEXT_LEN:
            return Config->ContextLen;
        default:
            return 0;
    }
}

bool VTA_SetConfParam(VTA_Conf *Config, VTA_ConfParam Param, size_t Value){
    if (!Config) return false;
    VTA_Conf Temp = *Config; // duplicate the configs
    switch(Param){
        case VTA_CONF_VOCABULARY_SIZE:
            Temp.VocabularySize = Value;
            break;
        case VTA_CONF_EMBED_SIZE:
            Temp.EmbedSize = Value;
            break;
        case VTA_CONF_ATTENTION_HEADS:
            Temp.AttentionHeads = Value;
            break;
        case VTA_CONF_TRANSFORMER_LAYERS:
            Temp.TransformerLayers = Value;
            break;
        case VTA_CONF_CONTEXT_LEN:
            Temp.ContextLen = Value;
            break;
        default:
            return false; // nice try buddy
    }
    if (VTA_ConfValidate(&Temp) == true){
        Config->VocabularySize = Temp.VocabularySize;
        Config->EmbedSize = Temp.EmbedSize;
        Config->AttentionHeads = Temp.AttentionHeads;
        Config->TransformerLayers = Temp.TransformerLayers;
        Config->ContextLen = Temp.ContextLen;
        return true;
    }else return false;
}

VTA_Conf VTA_ConfDupe(const VTA_Conf *Target){
    if (!Target) return (VTA_Conf){0};
    VTA_Conf Dupe = *Target;
    return Dupe;
}