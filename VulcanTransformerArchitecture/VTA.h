#ifndef VTA_H
#define VTA_H

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <math.h>
#include "../include/Vulcan.h"

/*
    This is VTA_Conf declaration.
    Implementation can be found in VTA_Conf.c
*/

typedef struct VTAModel VTAModel;

typedef float VTA_Float;

typedef struct {
    size_t VocabularySize;
    size_t EmbedSize;
    size_t AttentionHeads;
    size_t TransformerLayers;
    size_t ContextLen;
} VTA_Conf;

VTAModel *VTA_Create(const VTA_Conf *Config);
void VTA_Kill(VTAModel *Model);

bool VTA_IsInit(VTAModel *Model);

bool VTA_ConfValidate(const VTA_Conf *Configuration);

VTA_Conf VTA_GetConfiguration(const VTAModel *Model);

typedef enum VTA_ConfParam {
    VTA_CONF_VOCABULARY_SIZE,
    VTA_CONF_EMBED_SIZE,
    VTA_CONF_ATTENTION_HEADS,
    VTA_CONF_TRANSFORMER_LAYERS,
    VTA_CONF_CONTEXT_LEN
} VTA_ConfParam;
size_t VTA_GetConfParam(const VTA_Conf *Config, VTA_ConfParam Param);

bool VTA_SetConfParam(VTA_Conf *Config, VTA_ConfParam Param, size_t Value);
VTA_Conf VTA_ConfDupe(const VTA_Conf *Target);

/*
    This is VTA_Tensor declaration.
    Implementation can be found in VTA_Tensor.c
*/

typedef struct {
    VTA_Float *Data;
    size_t Dimensions;
    size_t *PerDimension;
} VTA_Tensor;

VTA_Tensor *VTA_TensorCreate(size_t Dimensions, const size_t *PerDimension);
void VTA_TensorKill(VTA_Tensor *Tensor);

size_t VTA_TensorGetElementCount(const VTA_Tensor *Tensor);

bool VTA_TensorGet(const VTA_Tensor *Tensor, const size_t *Coords, VTA_Float *OutVal);
bool VTA_TensorSet(VTA_Tensor *Tensor, const size_t *Coords, VTA_Float Value);

VTA_Tensor *VTA_TensorDupe(const VTA_Tensor *Tensor);

VTA_Tensor *VTA_TensorAdd(
    const VTA_Tensor *A,
    const VTA_Tensor *B
);
VTA_Tensor *VTA_TensorSub(
    const VTA_Tensor *A,
    const VTA_Tensor *B
);
VTA_Tensor *VTA_TensorMul(
    const VTA_Tensor *A,
    const VTA_Tensor *B
);
VTA_Tensor *VTA_TensorDiv(
    const VTA_Tensor *A,
    const VTA_Tensor *B
);
VTA_Tensor *VTA_TensorScl(const VTA_Tensor *Tensor, VTA_Float Scalar);
bool VTA_TensorSum(const VTA_Tensor *Tensor, VTA_Float *Out);
bool VTA_TensorReshape(VTA_Tensor *Tensor, size_t Dimensions, const size_t *PerDimension);

bool VTA_TensorFill(VTA_Tensor *Tensor, VTA_Float Value);
VTA_Float VTA_TensorMean(const VTA_Tensor *Tensor);

bool VTA_TensorCopyOver(VTA_Tensor *Target, const VTA_Tensor *Source);

VTA_Tensor *VTA_TensorSoftmax(const VTA_Tensor *Tensor);

VTA_Tensor *VTA_TensorTranspose(const VTA_Tensor *Tensor, const size_t *Axes);

VTA_Tensor *VTA_TensorMatMul2D(const VTA_Tensor *A, const VTA_Tensor *B);
VTA_Tensor *VTA_TensorMatMul(const VTA_Tensor *A, const VTA_Tensor *B);

/*
    This is VTA_Linear declaration.
    Implementation can be found in VTA_Linear.c
*/

// we ain't out of the VTA_Tensor water yet...
typedef struct {
    VTA_Tensor *Weights;
    VTA_Tensor *Bias;
} VTA_Linear;

VTA_Linear *VTA_LinearCreate(size_t Inputs, size_t Outputs);
void VTA_LinearKill(VTA_Linear *Linear);

bool VTA_LinearReset(VTA_Linear *Linear);
bool VTA_LinearInit(VTA_Linear *Linear);

size_t VTA_LinearGetInputSize(const VTA_Linear *Linear);
size_t VTA_LinearGetOutputSize(const VTA_Linear *Linear);

typedef enum {
    VTA_Linear_Bias,
    VTA_Linear_Weights
} VTA_LinearType;

const VTA_Tensor *VTA_LinearGet(VTA_Linear *Linear, VTA_LinearType Type);
bool VTA_LinearSet(VTA_Linear *Linear, VTA_LinearType Type, const VTA_Tensor *Tensor);

bool VTA_LinearForward(VTA_Linear *Linear, const VTA_Tensor *Input, VTA_Tensor *Output);

/*
    This is VTA_Embed declaration.
    Implementation can be found in VTA_Embed.c
*/

typedef struct {
    VTA_Tensor *Weights;
} VTA_Embed;

VTA_Embed *VTA_EmbedCreate(const VTA_Conf *Configuration);
void VTA_EmbedKill(VTA_Embed *Embed);

bool VTA_EmbedReset(VTA_Embed *Embed);

VTA_Tensor *VTA_EmbedGet(VTA_Embed *Embed);

bool VTA_EmbedSet(VTA_Embed *Embed, const VTA_Tensor *Weights);

bool VTA_EmbedInit(VTA_Embed *Embed);

bool VTA_EmbedLookup(
    const VTA_Embed *Embed,
    const size_t *TokenIDs,
    size_t TokenCount,
    VTA_Tensor *Output
);

#endif