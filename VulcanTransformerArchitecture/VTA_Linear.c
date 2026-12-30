#include "VTA.h"

VTA_Linear *VTA_LinearCreate(size_t Inputs, size_t Outputs){
    size_t WeightShape[] = {Inputs, Outputs};
    size_t BiasShape[] = {Outputs};

    VTA_Tensor *Weight = VTA_TensorCreate(2, WeightShape);
    if (!Weight) return null;
    VTA_Tensor *Bias = VTA_TensorCreate(1, BiasShape);
    if (!Bias){
        VTA_TensorKill(Weight);
        return null;
    }

    VTA_Linear *Linear = calloc(1, sizeof(VTA_Linear));
    if (!Linear){
        VTA_TensorKill(Weight);
        VTA_TensorKill(Bias);
        return null;
    }
    Linear->Weights = Weight;
    Linear->Bias = Bias;
    return Linear;
}
void VTA_LinearKill(VTA_Linear *Linear){
    if (!Linear) return;
    VTA_TensorKill(Linear->Bias);
    VTA_TensorKill(Linear->Weights);
    free(Linear);
}

bool VTA_LinearReset(VTA_Linear *Linear){
    if (!Linear) return false;
    if (!Linear->Bias || !Linear->Weights) return false;

    bool BiasSuccess = VTA_TensorFill(Linear->Bias, 0.0f);
    if (!BiasSuccess) return false;
    bool WeightSuccess = VTA_TensorFill(Linear->Weights, 0.0f);
    if (!WeightSuccess) return false;
    return true;
}

bool VTA_LinearInit(VTA_Linear *Linear){
    if (!Linear) return false;
    if ((!Linear->Weights) || (!Linear->Bias)) return false;
    if (!Linear->Weights->Data || !Linear->Bias->Data) return false;

    size_t Inputs = Linear->Weights->PerDimension[0];
    size_t Outputs = Linear->Bias->PerDimension[0];

    size_t Elements = VTA_TensorGetElementCount(Linear->Weights);
    float Limit = sqrtf(6.0f / (Inputs + Outputs));
    for (size_t i=0; i<Elements; i++){
        Linear->Weights->Data[i] = Vulcan_RandF(-Limit, Limit);
    }
    Elements = VTA_TensorGetElementCount(Linear->Bias);
    for (size_t i=0; i<Elements; i++){
        Linear->Bias->Data[i] = 0.0f;
    }

    return true;
}

size_t VTA_LinearGetInputSize(const VTA_Linear *Linear){
    if (!Linear) return 0;
    if (!Linear->Weights) return 0;
    if (!Linear->Weights->PerDimension) return 0;
    return Linear->Weights->PerDimension[0];
}
size_t VTA_LinearGetOutputSize(const VTA_Linear *Linear){
    if (!Linear) return 0;
    if (!Linear->Bias) return 0;
    if (!Linear->Bias->PerDimension) return 0;
    return Linear->Bias->PerDimension[0];
}

bool VTA_LinearForward(VTA_Linear *Linear, const VTA_Tensor *Inputs, VTA_Tensor *Outputs);

/*
typedef enum {
    VTA_Linear_Bias,
    VTA_Linear_Weights
} VTA_LinearType;
*/
const VTA_Tensor *VTA_LinearGet(VTA_Linear *Linear, VTA_LinearType Type){
    if (!Linear) return null;
    if ((!Linear->Bias) || (!Linear->Weights)) return null;
    
    if (Type == VTA_Linear_Bias) return Linear->Bias; else
    if (Type == VTA_Linear_Weights) return Linear->Weights; else
    return null;
}
bool VTA_LinearSet(VTA_Linear *Linear, VTA_LinearType Type, const VTA_Tensor *Tensor){
    if (!Linear) return false;
    if ((!Linear->Bias) || (!Linear->Weights)) return false;
    if (!Tensor) return false;
    if (Type == VTA_Linear_Bias) return VTA_TensorCopyOver(Linear->Bias, Tensor); else
    if (Type == VTA_Linear_Weights) return VTA_TensorCopyOver(Linear->Weights, Tensor); else
    return false;
}