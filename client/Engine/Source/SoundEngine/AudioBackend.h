
#ifndef ENGINE_SOURCE_SOUNDENGINE_AUDIOBACKEND_H
#define ENGINE_SOURCE_SOUNDENGINE_AUDIOBACKEND_H

#include <cstdint>

// Contrato do backend de audio do cliente.
//
// Objetivo: desacoplar o SE2/SoundInterface da FMOD Ex (proprietaria) para
// permitir build/execucao fora do Windows. A implementacao de referencia
// planejada e OpenAL Soft (open-source); miniaudio serve de fallback sem audio.
//
// A superficie abaixo espelha o que o cliente usa hoje da FMOD (mapeado em
// docs/12-substituicao-dlls-proprietarias.md): inicializacao, sons 2D/3D,
// canais, cadeia de DSP e reverb.

struct AudioVector3 {
    float x;
    float y;
    float z;
};

struct AudioReverbProperties {
    float decayTime;
    float earlyDelay;
    float lateDelay;
    float roomSize;
    float damping;
    float diffusion;
    float density;
    float wet;
    float dry;
};

enum AudioChannelState {
    AudioChannel_Playing = 0,
    AudioChannel_Paused = 1,
    AudioChannel_Stopped = 2,
};

class AudioSound {
    public:
    virtual ~AudioSound() {}
};

class AudioChannel {
    public:
    virtual ~AudioChannel() {}
};

class AudioBackend {
    public:
    virtual ~AudioBackend() {}

    // Ciclo de vida.
    virtual bool Initialize(uint32_t maxChannels) = 0;
    virtual void Shutdown() = 0;
    virtual bool IsInitialized() const = 0;

    // Memoria (equivale a FMOD_Memory_Initialize).
    virtual void SetMemoryCallbacks(void* (*alloc)(uint32_t, uint32_t),
                                    void* (*realloc)(void*, uint32_t, uint32_t),
                                    void (*free)(void*, uint32_t)) = 0;

    // Sons 2D/3D.
    virtual AudioSound* CreateSound(const void* data, uint32_t size, bool is3d,
                                    bool stream) = 0;
    virtual void DestroySound(AudioSound* sound) = 0;

    // Reproducao e canais.
    virtual AudioChannel* PlaySound(AudioSound* sound, bool paused) = 0;
    virtual void StopChannel(AudioChannel* channel) = 0;
    virtual void SetChannelPaused(AudioChannel* channel, bool paused) = 0;
    virtual AudioChannelState GetChannelState(AudioChannel* channel) = 0;

    // Posicao/volume (3D).
    virtual void SetChannelPosition(AudioChannel* channel,
                                    const AudioVector3& position) = 0;
    virtual void SetChannelVolume(AudioChannel* channel, float volume) = 0;
    virtual void SetListener(const AudioVector3& position,
                             const AudioVector3& forward,
                             const AudioVector3& up) = 0;

    // DSP e reverb.
    virtual bool AddDsp(AudioChannel* channel, int32_t dspType) = 0;
    virtual bool SetReverb(AudioChannel* channel,
                          const AudioReverbProperties& properties) = 0;

    // Backend ativo (selecionavel por CMake: WOWDECOMP_AUDIO_BACKEND).
    static AudioBackend* Get();
};

#endif
