#include "VTA.h"

VTA_Tensor *VTA_TensorCreate(size_t Dimensions, const size_t *PerDimension){
    if (Dimensions == 0) return null;
    if (!PerDimension) return null;

    size_t Elements = 1;
    for (size_t i=0; i<Dimensions; i++){
        if (PerDimension[i] == 0) return null;
        if (Elements > SIZE_MAX / PerDimension[i]) return null;
        Elements *= PerDimension[i];
    }

    if (Dimensions > SIZE_MAX / sizeof(size_t)) return null;

    VTA_Float *Data = calloc(Elements, sizeof(VTA_Float));

    if (!Data) return null;

    VTA_Tensor *Tensor = calloc(1, sizeof(VTA_Tensor));

    if (!Tensor) {
        free(Data);
        return null;
    }

    size_t *DimensionArray = malloc(Dimensions * sizeof(size_t));
    if (!DimensionArray){
        free(Tensor);
        free(Data);
        return null;
    }
    // very pissed that memcpy is in string.h and not
    // some fuckass lib called stdmem.h IT WAS RIGHT
    // THEREEEEEE
    memcpy(DimensionArray, PerDimension, Dimensions * sizeof(size_t));

    Tensor->Data = Data;
    Tensor->Dimensions = Dimensions;
    Tensor->PerDimension = DimensionArray;

    return Tensor;
}

void VTA_TensorKill(VTA_Tensor *Tensor){
    if (!Tensor) return;

    free(Tensor->Data);
    free(Tensor->PerDimension);
    free(Tensor);
}

size_t VTA_TensorGetElementCount(const VTA_Tensor *Tensor){
    if (!Tensor) return 0;

    size_t Elements = 1;
    for (size_t i=0; i<Tensor->Dimensions; i++){
        Elements *= Tensor->PerDimension[i];
    }

    return Elements;
}

static size_t Helper_GetIndex(const VTA_Tensor *Tensor, const size_t *Coords){
    if ((!Tensor) || (!Coords)) return SIZE_MAX;

    // calculate stride
    // i literally just figured this out.
    size_t Stride = 1;
    size_t Index = 0;
    
    for (size_t i=Tensor->Dimensions; i>0; i--){
        size_t Dimension = i - 1;
        if (Coords[Dimension] >= Tensor->PerDimension[Dimension]) return SIZE_MAX;
        Index += Coords[Dimension] * Stride;
        Stride *= Tensor->PerDimension[Dimension];
    }

    return Index;
}

bool VTA_TensorGet(const VTA_Tensor *Tensor, const size_t *Coords, VTA_Float *OutVal){
    if (!Tensor) return false;
    if (!Coords) return false;
    if (!OutVal) return false;

    size_t JumpVal = Helper_GetIndex(Tensor, Coords);
    if (JumpVal == SIZE_MAX) return false;

    *OutVal = Tensor->Data[JumpVal];
    return true;
}

bool VTA_TensorSet(VTA_Tensor *Tensor, const size_t *Coords, VTA_Float Value){
    if (!Tensor) return false;
    if (!Coords) return false;

    size_t JumpVal = Helper_GetIndex(Tensor, Coords);
    if (JumpVal == SIZE_MAX) return false;

    Tensor->Data[JumpVal] = Value;
    return true;
}

VTA_Tensor *VTA_TensorDupe(const VTA_Tensor *Tensor){
    if (!Tensor) return null;

    VTA_Tensor *Dupe = VTA_TensorCreate(Tensor->Dimensions, Tensor->PerDimension);
    if (!Dupe) return null;

    memcpy(Dupe->Data, Tensor->Data, VTA_TensorGetElementCount(Tensor) * sizeof(VTA_Float));
    return Dupe;
}

static bool Helper_TensorCheckSimilarities(const VTA_Tensor *A, const VTA_Tensor *B){
    if (!A || !B) return false;
    size_t ALen = VTA_TensorGetElementCount(A);
    size_t BLen = VTA_TensorGetElementCount(B);
    if (ALen != BLen) return false;
    if (A->Dimensions != B->Dimensions) return false;
    for (size_t i=0; i < A->Dimensions; i++) {
        if (A->PerDimension[i] != B->PerDimension[i])
            return false;
    }
    return true;
}

// my life is calculation.

VTA_Tensor *VTA_TensorAdd(const VTA_Tensor *A, const VTA_Tensor *B){
    // validate
    if (!Helper_TensorCheckSimilarities(A, B)) return null;
    // allocate
    VTA_Tensor *Result = VTA_TensorCreate(A->Dimensions, A->PerDimension);
    if (!Result) return null;
    // calculate
    size_t Length = VTA_TensorGetElementCount(A);
    for (size_t i=0; i<Length; i++){
        Result->Data[i] = A->Data[i] + B->Data[i];
    }
    return Result;
}
VTA_Tensor *VTA_TensorSub(const VTA_Tensor *A, const VTA_Tensor *B){
    // validate
    if (!Helper_TensorCheckSimilarities(A, B)) return null;
    // allocate
    VTA_Tensor *Result = VTA_TensorCreate(A->Dimensions, A->PerDimension);
    if (!Result) return null;
    // calculate
    size_t Length = VTA_TensorGetElementCount(A);
    for (size_t i=0; i<Length; i++){
        Result->Data[i] = A->Data[i] - B->Data[i];
    }
    return Result;
}
VTA_Tensor *VTA_TensorMul(const VTA_Tensor *A, const VTA_Tensor *B){
    // validate
    if (!Helper_TensorCheckSimilarities(A, B)) return null;
    // allocate
    VTA_Tensor *Result = VTA_TensorCreate(A->Dimensions, A->PerDimension);
    if (!Result) return null;
    // calculate
    size_t Length = VTA_TensorGetElementCount(A);
    for (size_t i=0; i<Length; i++){
        Result->Data[i] = A->Data[i] * B->Data[i];
    }
    return Result;
}
VTA_Tensor *VTA_TensorDiv(const VTA_Tensor *A, const VTA_Tensor *B){
    // validate
    if (!Helper_TensorCheckSimilarities(A, B)) return null;
    size_t BLen = VTA_TensorGetElementCount(B);
    for (size_t i=0; i<BLen; i++){
        if (B->Data[i] == 0.0f){
            return null;
        }
    }
    // allocate
    VTA_Tensor *Result = VTA_TensorCreate(A->Dimensions, A->PerDimension);
    if (!Result) return null;
    // calculate
    size_t Length = VTA_TensorGetElementCount(A);
    for (size_t i=0; i<Length; i++){
        Result->Data[i] = A->Data[i] / B->Data[i];
    }
    return Result;
}
VTA_Tensor *VTA_TensorScl(const VTA_Tensor *Tensor, VTA_Float Scalar){
    if (!Tensor) return null;
    if (!Tensor->Data) return null;
    if (!Tensor->Dimensions) return null;
    if (!Tensor->PerDimension) return null;
    
    VTA_Tensor *Result = VTA_TensorCreate(Tensor->Dimensions, Tensor->PerDimension);
    if (!Result) return null;
    size_t Length = VTA_TensorGetElementCount(Tensor);
    for (size_t i=0; i<Length; i++){
        Result->Data[i] = Tensor->Data[i] * Scalar;
    }
    return Result;
}
bool VTA_TensorSum(const VTA_Tensor *Tensor, VTA_Float *Out){
    if (!Tensor) return false;
    if (!Tensor->Data) return false;
    if (!Tensor->Dimensions) return false;
    if (!Tensor->PerDimension) return false;
    if (!Out) return false;
    *Out = 0.0f;
    size_t Len = VTA_TensorGetElementCount(Tensor);
    for (size_t i=0; i<Len; i++){
        *Out += Tensor->Data[i];
    }
    return true;
}
bool VTA_TensorReshape(VTA_Tensor *Tensor, size_t Dimensions, const size_t *PerDimension){
    if (!Tensor) return false;
    if ((!Tensor->Data) || (!Tensor->Dimensions) ||(!Tensor->PerDimension)) return false;
    if (Dimensions == 0) return false;
    if (!PerDimension) return false;

    size_t NewElementCount = 1;
    for (size_t i=0; i<Dimensions; i++){
        if (PerDimension[i] == 0) return false;
        if (NewElementCount > SIZE_MAX / PerDimension[i]) return false;
        NewElementCount *= PerDimension[i];
    }
    if (VTA_TensorGetElementCount(Tensor) != NewElementCount) return false;

    if (Dimensions > SIZE_MAX / sizeof(size_t)) return false;
    size_t *NewPerDimension = malloc(Dimensions * sizeof(size_t));
    if (!NewPerDimension) return false;
    
    memcpy(NewPerDimension, PerDimension, Dimensions * sizeof(size_t));

    free(Tensor->PerDimension);
    Tensor->PerDimension = NewPerDimension;
    Tensor->Dimensions = Dimensions;
    return true;
}

bool VTA_TensorFill(VTA_Tensor *Tensor, VTA_Float Value){
    if (!Tensor) return false;
    if (!Tensor->Data) return false;
    if (!Tensor->Dimensions) return false;
    if (!Tensor->PerDimension) return false;

    size_t ElementCount = VTA_TensorGetElementCount(Tensor);
    for (size_t i=0; i<ElementCount; i++){
        Tensor->Data[i] = Value;
    }
    return true;
}

VTA_Float VTA_TensorMean(const VTA_Tensor *Tensor){
    VTA_Float Sum;
    bool Success = VTA_TensorSum(Tensor, &Sum);
    if (Success) {
        size_t ElementCount = VTA_TensorGetElementCount(Tensor);
        return Sum / (VTA_Float)ElementCount;
    }else{
        return NAN;
    }
}

bool VTA_TensorCopyOver(VTA_Tensor *Target, const VTA_Tensor *Source){
    if (!Target) return false;
    if (!Source) return false;

    if (!Target->Data) return false;
    if (!Target->PerDimension) return false;
    if (!Source->Data) return false;
    if (!Source->PerDimension) return false;

    bool Similar = Helper_TensorCheckSimilarities(Target, Source);
    if (!Similar) return false;

    size_t TargetLen = VTA_TensorGetElementCount(Target);

    memcpy(Target->Data, Source->Data, TargetLen * sizeof(VTA_Float));
    return true;
}

VTA_Tensor *VTA_TensorSoftmax(const VTA_Tensor *Tensor){
    if (!Tensor) return null;
    if (!Tensor->Data) return null;
    if (!Tensor->Dimensions) return null;
    if (!Tensor->PerDimension) return null;

    VTA_Float LargestValueFound = Tensor->Data[0];
    size_t Elements = VTA_TensorGetElementCount(Tensor);
    for (size_t i=0; i<Elements; i++){
        if (Tensor->Data[i] > LargestValueFound){
            LargestValueFound = Tensor->Data[i];
        }
    }

    // result should stay the same so we good
    VTA_Tensor *Result = VTA_TensorCreate(Tensor->Dimensions, Tensor->PerDimension);
    if (!Result) return null;
    
    Elements = VTA_TensorGetElementCount(Result);
    for (size_t i=0; i<Elements; i++){
        Result->Data[i] = expf(Tensor->Data[i] - LargestValueFound);
    }
    VTA_Float Sum;
    bool Success = VTA_TensorSum(Result, &Sum);
    if (!Success) {
        VTA_TensorKill(Result);
        return null;
    }

    for (size_t i=0; i<Elements; i++){
        Result->Data[i] /= Sum;
    }

    return Result;
}

VTA_Tensor *VTA_TensorTranspose(const VTA_Tensor *Tensor, const size_t *Axes){
    if (!Tensor) return null;
    if (!Tensor->Dimensions) return null;
    if (!Tensor->PerDimension) return null;
    if (!Axes) return null;

    size_t AxesCount = Tensor->Dimensions;
    for (size_t i=0; i<AxesCount; i++){
        if (Axes[i] >= Tensor->Dimensions) return null;
    }
    bool *Seen = calloc(AxesCount, sizeof(bool));
    if (!Seen) return null;
    for (size_t i=0; i<AxesCount; i++){
        if (Seen[Axes[i]] == true){
            free(Seen);
            return null;
        }
        Seen[Axes[i]] = true;
    }
    free(Seen);
    size_t *NewPerDimension = malloc(AxesCount * sizeof(size_t));
    if (!NewPerDimension) return null;
    for (size_t i=0; i<AxesCount; i++){
        NewPerDimension[i] = Tensor->PerDimension[Axes[i]];
    }
    VTA_Tensor *Result = VTA_TensorCreate(Tensor->Dimensions, NewPerDimension);
    free(NewPerDimension);
    if (!Result) return null; 
    
    size_t *Coords = malloc(Tensor->Dimensions * sizeof(size_t));
    size_t *NewCoords = malloc(Tensor->Dimensions * sizeof(size_t));
    if (!Coords){
        VTA_TensorKill(Result);
        return null;
    }
    if (!NewCoords){
        free(Coords);
        VTA_TensorKill(Result);
        return null;
    }
    size_t Elements = VTA_TensorGetElementCount(Tensor);
    for (size_t i=0; i<Elements; i++){
        size_t Remaining = i;    
        for (size_t x=Tensor->Dimensions; x-->0;){
            Coords[x] = Remaining % Tensor->PerDimension[x];
            Remaining /= Tensor->PerDimension[x];
        }
        for (size_t y=0; y<Tensor->Dimensions; y++){
            NewCoords[y] = Coords[Axes[y]];
        }
        size_t NewIndex = Helper_GetIndex(Result, NewCoords);
        if (NewIndex == SIZE_MAX) {
            free(Coords);
            free(NewCoords);
            VTA_TensorKill(Result);
            return null;
        }
        Result->Data[NewIndex] = Tensor->Data[i];
    }

    free(Coords);
    free(NewCoords);
    return Result;
}

VTA_Tensor *VTA_TensorMatMul2D(const VTA_Tensor *A, const VTA_Tensor *B){
    if ((!A) || (!B)) return null;
    if ((!A->Data) || (!A->Dimensions) || (!A->PerDimension)) return null;
    if ((!B->Data) || (!B->Dimensions) || (!B->PerDimension)) return null;
    if ((A->Dimensions != 2) || (B->Dimensions != 2)) return null;
    if (A->PerDimension[1] != B->PerDimension[0]) return null;

    size_t ResultShape[] = {
        A->PerDimension[0],
        B->PerDimension[1]
    };
    VTA_Tensor *Result = VTA_TensorCreate(2, ResultShape);
    if (!Result) return null;
    for (size_t i=0; i<A->PerDimension[1]; i++){
        for (size_t j=0; j<B->PerDimension[1]; j++){
            VTA_Float Sum = 0.0f;
            for (size_t k=0; k<A->PerDimension[1]; k++){
                Sum += A->Data[i * A->PerDimension[1] + k] *
                       B->Data[k * B->PerDimension[1] + j];
            }
            Result->Data[i * Result->PerDimension[1] + j] = Sum;
        }
    }
    return Result;
}

VTA_Tensor *VTA_TensorMatMul(const VTA_Tensor *A, const VTA_Tensor *B){
    if ((!A) || (!B)) return null;
    if ((!A->Data) || (!A->Dimensions) || (!A->PerDimension)) return null;
    if ((!B->Data) || (!B->Dimensions) || (!B->PerDimension)) return null;
    if (A->Dimensions < 2 || B->Dimensions < 2) return null;
    if (A->Dimensions != B->Dimensions) return null;

    for (size_t i=0; i<A->Dimensions; i++){
        if (
            A->PerDimension[i] == 0 ||
            B->PerDimension[i] == 0
        ) return null;
    }

    for (size_t i=0; i<A->Dimensions-2; i++){
        if (A->PerDimension[i] != B->PerDimension[i]) return null;
    }
    if (A->PerDimension[A->Dimensions-1] != B->PerDimension[B->Dimensions-2]) return null;
    if (A->Dimensions * sizeof(size_t) >= SIZE_MAX) return null;
    size_t *ResultShape = malloc(A->Dimensions * sizeof(size_t));
    if (!ResultShape) return null;
    memcpy(ResultShape, A->PerDimension, A->Dimensions * sizeof(size_t));
    ResultShape[A->Dimensions - 1] = B->PerDimension[B->Dimensions - 1];
    VTA_Tensor *Result = VTA_TensorCreate(A->Dimensions, ResultShape);
    free(ResultShape);
    if (!Result){
        return null;
    }
    size_t MatrixElementsA = A->PerDimension[A->Dimensions - 2] *
                            A->PerDimension[A->Dimensions - 1];
    size_t MatrixElementsB = B->PerDimension[B->Dimensions - 2] *
                            B->PerDimension[B->Dimensions - 1];
    size_t MatrixElementsResult = Result->PerDimension[Result->Dimensions - 2] *
                                  Result->PerDimension[Result->Dimensions - 1];
    size_t BatchCount = VTA_TensorGetElementCount(A) / MatrixElementsA;
    for (size_t Batch=0; Batch<BatchCount; Batch++){
        size_t AOffset = Batch * MatrixElementsA;
        size_t BOffset = Batch * MatrixElementsB;
        size_t ResOffset = Batch * MatrixElementsResult;

        size_t AShape[2] = {
            A->PerDimension[A->Dimensions - 2],
            A->PerDimension[A->Dimensions - 1]
        };
        size_t BShape[2] = {
            B->PerDimension[B->Dimensions - 2],
            B->PerDimension[B->Dimensions - 1]
        };
        VTA_Tensor AView = {
            .Data = A->Data + AOffset,
            .Dimensions = 2,
            .PerDimension = AShape
        };
        VTA_Tensor BView = {
            .Data = B->Data + BOffset,
            .Dimensions = 2,
            .PerDimension = BShape
        };
        VTA_Tensor *CTensor = VTA_TensorMatMul2D(&AView, &BView);
        if (!CTensor) {
            VTA_TensorKill(Result);
            return null;
        }
        memcpy(Result->Data + ResOffset, CTensor->Data, MatrixElementsResult * sizeof(VTA_Float));
        VTA_TensorKill(CTensor);
    } 

    return Result;
}