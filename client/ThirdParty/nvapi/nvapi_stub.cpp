// NevidiGPU API stub implementation.
// 
// Este arquivo implementa stubs para as funções NvAPI usadas pelo cliente Wow 3.3.5a.
// As funções são chamadas pelo CGxDeviceD3d9 e CGxDeviceD3d9Ex para suporte stereo 3D.
// Em sistemas sem GPU NVIDIA, as chamadas simplesmente retornam NVAPI_NOT_SUPPORTED.
//
// Build: ativado quando WOWDECOMP_NO_NVAPI=1 (ou automaticamente em sistemas não-NVIDIA).

#include "nvapi.h"
#include <cstring>

extern "C" {

// Inicialização da API NvAPI
NVAPI_INTERFACE NvAPI_Initialize() {
    return NVAPI_NOT_SUPPORTED;
}

// Destruição da API NvAPI
NVAPI_INTERFACE NvAPI_Unload() {
    return NVAPI_OK;
}

// Obtém a versão do driver e branch
NVAPI_INTERFACE NvAPI_SYS_GetDriverAndBranchVersion(NvU32* pDriverVersion, NvAPI_ShortString szBuildBranchString) {
    if (pDriverVersion) {
        *pDriverVersion = 0;
    }
    if (szBuildBranchString) {
        memset(szBuildBranchString, 0, sizeof(NvAPI_ShortString));
    }
    return NVAPI_NOT_SUPPORTED;
}

// Enumera GPUs físicas
NVAPI_INTERFACE NvAPI_EnumPhysicalGPUs(NvPhysicalGpuHandle nvGPUHandle[NVAPI_MAX_PHYSICAL_GPUS], NvU32 *pGpuCount) {
    if (pGpuCount) {
        *pGpuCount = 0;
    }
    return NVAPI_NO_IMPLEMENTATION;
}

// Obtém memória da GPU
NVAPI_INTERFACE NvAPI_GPU_GetMemoryInfo(NvPhysicalGpuHandle hPhysicalGpu, NV_DISPLAY_DRIVER_MEMORY_INFO *pMemoryInfo) {
    (void)hPhysicalGpu;
    if (pMemoryInfo) {
        memset(pMemoryInfo, 0, sizeof(NV_DISPLAY_DRIVER_MEMORY_INFO));
    }
    return NVAPI_NOT_SUPPORTED;
}

// Obtém informações de memória da GPU (versão extendida)
NVAPI_INTERFACE NvAPI_GPU_GetMemoryInfoEx(NvPhysicalGpuHandle hPhysicalGpu, NV_GPU_MEMORY_INFO_EX *pMemoryInfo) {
    (void)hPhysicalGpu;
    if (pMemoryInfo) {
        memset(pMemoryInfo, 0, sizeof(NV_GPU_MEMORY_INFO_EX));
    }
    return NVAPI_NOT_SUPPORTED;
}

// Obtém objeto D3D handle (para integração com Direct3D)
NVAPI_INTERFACE NvAPI_D3D_GetObjectHandleForResource(IUnknown *pResource, NVDX_ObjectHandle *pObjectHandle) {
    (void)pResource;
    if (pObjectHandle) {
        *pObjectHandle = 0;
    }
    return NVAPI_INVALID_HANDLE;
}

// Obtém informações de memória da GPU via D3D
NVAPI_INTERFACE NvAPI_D3D_GetMaxShadowMemory(NvPhysicalGpuHandle hPhysicalGpu, NvU32* pMemory) {
    (void)hPhysicalGpu;
    if (pMemory) {
        *pMemory = 0;
    }
    return NVAPI_NOT_SUPPORTED;
}

// Obtém informações do dispositivo
NVAPI_INTERFACE NvAPI_GetDisplayDriverInfo(NvPhysicalGpuHandle hPhysicalGpu, NvDisplayDriverInfo* pDisplayDriverInfo) {
    (void)hPhysicalGpu;
    if (pDisplayDriverInfo) {
        memset(pDisplayDriverInfo, 0, sizeof(NvDisplayDriverInfo));
    }
    return NVAPI_NOT_SUPPORTED;
}

// Obtém nome do driver
NVAPI_INTERFACE NvAPI_GetDisplayDriverVersion(NvU32* pDisplayDriverVersion) {
    if (pDisplayDriverVersion) {
        *pDisplayDriverVersion = 0;
    }
    return NVAPI_NOT_SUPPORTED;
}

// Stereo API - verifica se stereo está habilitado
NVAPI_INTERFACE NvAPI_Stereo_IsEnabled(NvU8 *pIsStereoEnabled) {
    if (pIsStereoEnabled) {
        *pIsStereoEnabled = 0;
    }
    return NVAPI_NOT_SUPPORTED;
}

// Stereo API - habilita stereo
NVAPI_INTERFACE NvAPI_Stereo_Enable(void) {
    return NVAPI_NOT_SUPPORTED;
}

// Stereo API - desabilita stereo
NVAPI_INTERFACE NvAPI_Stereo_Disable(void) {
    return NVAPI_OK;
}

// Stereo API - cria handle a partir de IUnknown (Direct3D device)
NVAPI_INTERFACE NvAPI_Stereo_CreateHandleFromIUnknown(IUnknown *pDevice, StereoHandle *pStereoHandle) {
    (void)pDevice;
    if (pStereoHandle) {
        *pStereoHandle = 0;
    }
    return NVAPI_NOT_SUPPORTED;
}

// Stereo API - destrói handle
NVAPI_INTERFACE NvAPI_Stereo_DestroyHandle(StereoHandle stereoHandle) {
    (void)stereoHandle;
    return NVAPI_OK;
}

// Stereo API - ativa stereo
NVAPI_INTERFACE NvAPI_Stereo_Activate(StereoHandle stereoHandle) {
    (void)stereoHandle;
    return NVAPI_NOT_SUPPORTED;
}

// Stereo API - desativa
NVAPI_INTERFACE NvAPI_Stereo_Deactivate(StereoHandle stereoHandle) {
    (void)stereoHandle;
    return NVAPI_OK;
}

// Stereo API - verifica se está ativado
NVAPI_INTERFACE NvAPI_Stereo_IsActivated(StereoHandle stereoHandle, NvU8 *pIsStereoOn) {
    (void)stereoHandle;
    if (pIsStereoOn) {
        *pIsStereoOn = 0;
    }
    return NVAPI_NOT_SUPPORTED;
}

// Stereo API - define convergência
NVAPI_INTERFACE NvAPI_Stereo_SetConvergence(StereoHandle stereoHandle, float newConvergence) {
    (void)stereoHandle;
    (void)newConvergence;
    return NVAPI_NOT_SUPPORTED;
}

// Stereo API - obtém convergência
NVAPI_INTERFACE NvAPI_Stereo_GetConvergence(StereoHandle stereoHandle, float *pConvergence) {
    (void)stereoHandle;
    if (pConvergence) {
        *pConvergence = 0.0f;
    }
    return NVAPI_NOT_SUPPORTED;
}

// Stereo API - define separação
NVAPI_INTERFACE NvAPI_Stereo_SetSeparation(StereoHandle stereoHandle, float newSeparationPercentage) {
    (void)stereoHandle;
    (void)newSeparationPercentage;
    return NVAPI_NOT_SUPPORTED;
}

// Stereo API - obtém separação
NVAPI_INTERFACE NvAPI_Stereo_GetSeparation(StereoHandle stereoHandle, float *pSeparation) {
    (void)stereoHandle;
    if (pSeparation) {
        *pSeparation = 0.0f;
    }
    return NVAPI_NOT_SUPPORTED;
}

// Stereo API - define eye ativo
NVAPI_INTERFACE NvAPI_Stereo_SetActiveEye(StereoHandle hStereoHandle, NV_STEREO_ACTIVE_EYE StereoEye) {
    (void)hStereoHandle;
    (void)StereoEye;
    return NVAPI_NOT_SUPPORTED;
}

// Stereo API - cria perfil de configuração
NVAPI_INTERFACE NvAPI_Stereo_CreateConfigurationProfileRegistryKey(const char* szProfileName) {
    (void)szProfileName;
    return NVAPI_NOT_SUPPORTED;
}

// Obtém mensagem de erro
NVAPI_INTERFACE NvAPI_GetErrorMessage(NvAPI_Status status, NvAPI_ShortString message) {
    if (message) {
        const char* errMsg = "NvAPI not supported";
        switch (status) {
            case NVAPI_OK:                          errMsg = "NVAPI_OK"; break;
            case NVAPI_NOT_SUPPORTED:               errMsg = "NVAPI_NOT_SUPPORTED"; break;
            case NVAPI_NO_IMPLEMENTATION:          errMsg = "NVAPI_NO_IMPLEMENTATION"; break;
            case NVAPI_INVALID_HANDLE:              errMsg = "NVAPI_INVALID_HANDLE"; break;
            case NVAPI_ERROR:                       errMsg = "NVAPI_ERROR"; break;
            default:                              errMsg = "NVAPI_UNKNOWN_ERROR"; break;
        }
        strncpy_s(message, sizeof(NvAPI_ShortString), errMsg, _TRUNCATE);
    }
    return status;
}

// SLI API - obtém estado SLI
NVAPI_INTERFACE NvAPI_D3D_GetCurrentSLIState(IUnknown *pDevice, NV_GET_CURRENT_SLI_STATE *pSliState) {
    if (pSliState) {
        memset(pSliState, 0, sizeof(NV_GET_CURRENT_SLI_STATE));
        pSliState->SLIEnabled = 0;
    }
    return NVAPI_NOT_SUPPORTED;
}

// SLI API - define hint de recurso
NVAPI_INTERFACE NvAPI_D3D_SetResourceHint(IUnknown *pDev, NVDX_ObjectHandle obj, NVDX_RESOURCEHINTTYPE hintType, void *pHintData) {
    (void)pDev;
    (void)obj;
    (void)hintType;
    (void)pHintData;
    return NVAPI_NOT_SUPPORTED;
}

// SLI API - inicia renderização de recurso
NVAPI_INTERFACE NvAPI_D3D_BeginResourceRendering(IUnknown *pDeviceOrContext, NVDX_ObjectHandle obj, NvU32 Flags) {
    (void)pDeviceOrContext;
    (void)obj;
    (void)Flags;
    return NVAPI_NOT_SUPPORTED;
}

// SLI API - termina renderização de recurso
NVAPI_INTERFACE NvAPI_D3D_EndResourceRendering(IUnknown *pDeviceOrContext, NVDX_ObjectHandle obj, NvU32 Flags) {
    (void)pDeviceOrContext;
    (void)obj;
    (void)Flags;
    return NVAPI_OK;
}

// Display API - obtém display GDI primário
NVAPI_INTERFACE NvAPI_DISP_GetGDIPrimaryDisplayId(NvU32* displayId) {
    if (displayId) {
        *displayId = 0;
    }
    return NVAPI_NOT_SUPPORTED;
}

// Mosaic API - obtém viewports por resolução
NVAPI_INTERFACE NvAPI_Mosaic_GetDisplayViewportsByResolution(NvU32 displayId, NvU32 srcWidth, NvU32 srcHeight, NV_RECT viewports[NV_MOSAIC_MAX_DISPLAYS], NvU8* bezelCorrected) {
    (void)displayId;
    (void)srcWidth;
    (void)srcHeight;
    if (viewports) {
        memset(viewports, 0, NV_MOSAIC_MAX_DISPLAYS * sizeof(NV_RECT));
    }
    if (bezelCorrected) {
        *bezelCorrected = 0;
    }
    return NVAPI_NOT_SUPPORTED;
}

// GPU Memory Info
NVAPI_INTERFACE NvAPI_GPU_GetMemoryInfo(NvPhysicalGpuHandle hPhysicalGpu, NV_MEMORY_INFO* pMemoryInfo) {
    (void)hPhysicalGpu;
    if (pMemoryInfo) {
        memset(pMemoryInfo, 0, sizeof(NV_MEMORY_INFO));
    }
    return NVAPI_NOT_SUPPORTED;
}

// GPU Info
NVAPI_INTERFACE NvAPI_GPU_GetBusAttributes(NvPhysicalGpuHandle hPhysicalGpu, NV_GPU_BUS_ATTRIBUTES* pBusAttributes) {
    (void)hPhysicalGpu;
    if (pBusAttributes) {
        memset(pBusAttributes, 0, sizeof(NV_GPU_BUS_ATTRIBUTES));
    }
    return NVAPI_NOT_SUPPORTED;
}

// GPU description
NVAPI_INTERFACE NvAPI_GPU_GetDescription(NvPhysicalGpuHandle hPhysicalGpu, NV_GPU_DESCRIPTION* pGpuDescription) {
    (void)hPhysicalGpu;
    if (pGpuDescription) {
        memset(pGpuDescription, 0, sizeof(NV_GPU_DESCRIPTION));
    }
    return NVAPI_NOT_SUPPORTED;
}

// Get thermal settings
NVAPI_INTERFACE NvAPI_GPU_GetThermalSettings(NvPhysicalGpuHandle hPhysicalGpu, NvU32 sensorType, NV_GPU_THERMAL_SETTINGS *pThermalSettings) {
    (void)hPhysicalGpu;
    (void)sensorType;
    if (pThermalSettings) {
        memset(pThermalSettings, 0, sizeof(NV_GPU_THERMAL_SETTINGS));
    }
    return NVAPI_NOT_SUPPORTED;
}

// Get voltage/frequency curve
NVAPI_INTERFACE NvAPI_GPU_GetVbiosClockInfo(NvPhysicalGpuHandle hPhysicalGpu, NV_GPU_THERMAL_SETTINGS *pThermalSettings) {
    (void)hPhysicalGpu;
    if (pThermalSettings) {
        memset(pThermalSettings, 0, sizeof(NV_GPU_THERMAL_SETTINGS));
    }
    return NVAPI_NOT_SUPPORTED;
}

// Get power state
NVAPI_INTERFACE NvAPI_GPU_GetPowerStates(NvPhysicalGpuHandle hPhysicalGpu, NV_GPU_POWERSTATES *pPowerStates) {
    (void)hPhysicalGpu;
    if (pPowerStates) {
        memset(pPowerStates, 0, sizeof(NV_GPU_POWERSTATES));
    }
    return NVAPI_NOT_SUPPORTED;
}

// Get performance state
NVAPI_INTERFACE NvAPI_GPU_GetPerformanceStateConditions(NvPhysicalGpuHandle hPhysicalGpu, NV_GPU_PERFORMANCE_STATE_CONDITIONS *pPerfStateConditions) {
    (void)hPhysicalGpu;
    if (pPerfStateConditions) {
        memset(pPerfStateConditions, 0, sizeof(NV_GPU_PERFORMANCE_STATE_CONDITIONS));
    }
    return NVAPI_NOT_SUPPORTED;
}

// Get performance state conditions limit
NVAPI_INTERFACE NvAPI_GPU_GetPerformanceStateConditionsLimit(NvPhysicalGpuHandle hPhysicalGpu, NV_GPU_PERFORMANCE_STATE_CONDITIONS_LIMIT *pPerfStateConditionsLimit) {
    (void)hPhysicalGpu;
    if (pPerfStateConditionsLimit) {
        memset(pPerfStateConditionsLimit, 0, sizeof(NV_GPU_PERFORMANCE_STATE_CONDITIONS_LIMIT));
    }
    return NVAPI_NOT_SUPPORTED;
}

} // extern "C"