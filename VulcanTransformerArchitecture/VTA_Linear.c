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

// todo
/*
    pointer validation
    dimension validation
    element overflow validation
*/
bool VTA_LinearForward(VTA_Linear *Linear, const VTA_Tensor *Input, VTA_Tensor *Output){
    // THERES SO MANY BOOLEAN CHECKS WHAT THE FUCK
    if (!Linear) return false;
    if (!Input) return false;
    if (!Output) return false;
    if ((!Linear->Weights) || (!Linear->Bias)) return false;
    if (!(Input->Data && Input->PerDimension)) return false;
    if (!(Output->Data && Output->PerDimension)) return false;
    if (!
        ((Linear->Bias->Data && Linear->Bias->PerDimension) &&
        (Linear->Weights->Data && Linear->Weights->PerDimension))
    ) return false;
    if (Output->Dimensions == 0) return false;
    if (Input->Dimensions == 0) return false;
    if (Linear->Weights->Dimensions != 2) return false; 
    if (Linear->Bias->Dimensions != 1) return false;
    for (size_t i=0; i<Input->Dimensions; i++) {
        if (Input->PerDimension[i] == 0) return false;
    }
    for (size_t i=0; i<Output->Dimensions; i++) {
        if (Output->PerDimension[i] == 0) return false;
    }
    for (size_t i=0; i<Linear->Weights->Dimensions; i++) {
        if (Linear->Weights->PerDimension[i] == 0) return false;
    }
    for (size_t i=0; i<Linear->Bias->Dimensions; i++) {
        if (Linear->Bias->PerDimension[i] == 0) return false;
    }
    if (Input->PerDimension[Input->Dimensions-1] != Linear->Weights->PerDimension[0]) return false;
    if (Linear->Bias->PerDimension[0] != Linear->Weights->PerDimension[1]) return false;
    if (!(
        Output->Dimensions == Input->Dimensions &&
        Output->PerDimension[Output->Dimensions-1] == Linear->Weights->PerDimension[1]
    )) return false;
    for (size_t i = 0; i < Input->Dimensions - 1; i++){
        if (Output->PerDimension[i] != Input->PerDimension[i])
            return false;
    }
    size_t Positions = 1;
    for (size_t i=0; i<Input->Dimensions-1; i++){
        if (Positions > SIZE_MAX / Input->PerDimension[i]) return false;
        Positions *= Input->PerDimension[i];
    }
    size_t Ins = Linear->Weights->PerDimension[0];
    if (Positions > SIZE_MAX / Ins) return false;
    size_t Outs = Linear->Weights->PerDimension[1];
    if (Positions > SIZE_MAX / Outs) return false;
    if (Ins > SIZE_MAX / Outs) return false;
    for (size_t p=0; p<Positions; p++){
        for (size_t j = 0; j < Outs; j++){
            VTA_Float Sum = 0.0f;
            for (size_t k=0; k<Ins; k++){
                Sum += Input->Data[p * Ins + k] *
                       Linear->Weights->Data[k * Outs + j];
            } // holy fuck.
            Sum += Linear->Bias->Data[j];
            Output->Data[p * Outs + j] = Sum;
        } // oh my god its still going
    } // almost... there...
    return true;
} // i don't wanna do that again.