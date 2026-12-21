# Substituicao das DLLs/bibliotecas proprietarias

Objetivo: permitir build e execucao do cliente fora do Windows, trocando
dependencias proprietarias por alternativas open-source (ou implementacao
propria reconstruida quando nao existir equivalente).

## Inventario medido

| DLL/lib | Origem | Uso no fonte | Destino |
|---|---|---|---|
| fmodex (FMOD Ex) | proprietaria | motor de som (wrappers SE2) | OpenAL Soft / miniaudio / SoLoud |
| DivxDecoder | proprietaria (DivX) | 6 arquivos | xvidcore (ja vendored, GPL) ou FFmpeg/libavcodec |
| dbghelp.dll | Microsoft | 9 arquivos (crash handler) | backward-cpp / libbacktrace |
| lgLcd | SDK Logitech | 12 arquivos | stub fora do Windows; libg15 no Linux |
| nvapi | NVIDIA | 6 arquivos | stub fora de Windows/NVIDIA |
| unicows.dll | Microsoft (Win9x) | 1 arquivo | remover (obsoleto) |
| Scan.dll | Blizzard (hack scan) | 1 arquivo | Warden ja portado no fonte |
| Battle.net.dll | Blizzard | 0 arquivos | ja substituida pelo port BSN |
| ijl15.dll | Intel JPEG (descontinuada) | 0 arquivos | libjpeg-turbo se necessario |
| msvcr80.dll | CRT VS2005 | - | irrelevante (toolchain moderna) |
| Repair.exe / WowError.exe | ferramentas Blizzard | - | fora do escopo do cliente |

## Codigo do cliente que toca FMOD (medido)

Apenas 5 arquivos usam FMOD fora do SDK:
- client/Engine/Source/SoundEngine/SoundEngine.cpp/.h
- client/WoW/Source/SoundInterface/SoundInterface2DSP.cpp
- client/WoW/Source/SoundInterface/SoundInterface2Reverb.cpp
- client/WoW/Source/SoundInterface/SoundInterface2_CVar.cpp

Simbolos usados diretamente: `FMOD_Memory_Initialize`, estruturas de DSP
(`FMOD_DSP_DESCRIPTION`, `FMOD_DSP_STATE`, `FMOD_DSP_TYPE_*`,
`FMOD_DSP_RESAMPLER_*`), alem de tipos (`FMOD_VECTOR`, `FMOD_REVERB_PROPERTIES`).

## Plano por prioridade

1. **fmodex -> engine aberta**
   - Mapear a superficie usada pelos wrappers SE2 (System/Sound/Channel/DSP).
   - Criar uma camada `AudioBackend` (interface) com implementacao OpenAL Soft
     (3D, reverb via EAX/EFX) e fallback miniaudio para build sem audio.
   - Manter comportamento igual ao original (posicoes, canais, DSP chain).
2. **DivxDecoder -> xvidcore** (ja no projeto) ou FFmpeg.
3. **dbghelp -> backward-cpp** no crash handler.
4. **lgLcd/nvapi**: camada de stub por plataforma (`#ifdef _WIN32`).
5. **unicows/Scan.dll**: remover / ja coberto.

## Criterios de aceite

- Build x64 e Win32 continuam passando (327/327 testes).
- Nenhum include/link de DLL proprietaria fora de `ThirdParty/` ou stubs.
- Backend de audio selecionavel por opcao de CMake.
