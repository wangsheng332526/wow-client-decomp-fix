
#include "Engine/Source/SoundEngine/AudioBackend.h"

// Backend OpenAL Soft.
//
// Ativacao: compilar com WOWDECOMP_AUDIO_OPENAL=1 e linkar a OpenAL
// (openal32 / libopenal). Os headers AL vivem em
// Engine/Source/SoundEngine/fmodex/lib/openal/include (vendored).
//
// Enquanto a opcao nao e habilitada no CMake, este arquivo compila vazio para
// manter o build verde em todas as plataformas.
#if defined(WOWDECOMP_AUDIO_OPENAL)

#include "fmodex/lib/openal/include/al/al.h"
#include "fmodex/lib/openal/include/al/alc.h"

#include <cstring>

namespace {

class AudioSoundOpenAL : public AudioSound {
    public:
    ALuint m_buffer;
    bool m_3d;
};

class AudioChannelOpenAL : public AudioChannel {
    public:
    ALuint m_source;
};

class AudioBackendOpenAL : public AudioBackend {
    public:
    ALCdevice* m_device;
    ALCcontext* m_context;
    bool m_initialized;

    AudioBackendOpenAL() : m_device(nullptr), m_context(nullptr), m_initialized(false) {}

    bool Initialize(uint32_t maxChannels) override {
        (void)maxChannels;
        m_device = alcOpenDevice(nullptr);

        if (!m_device) {
            return false;
        }

        m_context = alcCreateContext(m_device, nullptr);

        if (!m_context || !alcMakeContextCurrent(m_context)) {
            return false;
        }

        m_initialized = true;
        return true;
    }

    void Shutdown() override {
        if (m_context) {
            alcMakeContextCurrent(nullptr);
            alcDestroyContext(m_context);
            m_context = nullptr;
        }

        if (m_device) {
            alcCloseDevice(m_device);
            m_device = nullptr;
        }

        m_initialized = false;
    }

    bool IsInitialized() const override {
        return m_initialized;
    }

    void SetMemoryCallbacks(void* (*alloc)(uint32_t, uint32_t),
                            void* (*realloc)(void*, uint32_t, uint32_t),
                            void (*free)(void*, uint32_t)) override {
        (void)alloc;
        (void)realloc;
        (void)free; // OpenAL gerencia a propria memoria.
    }

    AudioSound* CreateSound(const void* data, uint32_t size, bool is3d, bool stream) override {
        (void)stream;
        AudioSoundOpenAL* sound = new AudioSoundOpenAL();
        alGenBuffers(1, &sound->m_buffer);
        alBufferData(sound->m_buffer, AL_FORMAT_MONO16, data, static_cast<ALsizei>(size), 44100);
        sound->m_3d = is3d;
        return sound;
    }

    void DestroySound(AudioSound* sound) override {
        AudioSoundOpenAL* s = static_cast<AudioSoundOpenAL*>(sound);
        alDeleteBuffers(1, &s->m_buffer);
        delete s;
    }

    AudioChannel* PlaySound(AudioSound* sound, bool paused) override {
        AudioSoundOpenAL* s = static_cast<AudioSoundOpenAL*>(sound);
        AudioChannelOpenAL* channel = new AudioChannelOpenAL();
        alGenSources(1, &channel->m_source);
        alSourcei(channel->m_source, AL_BUFFER, static_cast<ALint>(s->m_buffer));
        alSourcePlay(channel->m_source);

        if (paused) {
            alSourcePause(channel->m_source);
        }

        return channel;
    }

    void StopChannel(AudioChannel* channel) override {
        AudioChannelOpenAL* c = static_cast<AudioChannelOpenAL*>(channel);
        alSourceStop(c->m_source);
    }

    void SetChannelPaused(AudioChannel* channel, bool paused) override {
        AudioChannelOpenAL* c = static_cast<AudioChannelOpenAL*>(channel);
        alSourcePause(c->m_source);
        (void)paused;
    }

    AudioChannelState GetChannelState(AudioChannel* channel) override {
        AudioChannelOpenAL* c = static_cast<AudioChannelOpenAL*>(channel);
        ALint state = 0;
        alGetSourcei(c->m_source, AL_SOURCE_STATE, &state);

        if (state == AL_PLAYING) {
            return AudioChannel_Playing;
        }

        if (state == AL_PAUSED) {
            return AudioChannel_Paused;
        }

        return AudioChannel_Stopped;
    }

    void SetChannelPosition(AudioChannel* channel, const AudioVector3& position) override {
        AudioChannelOpenAL* c = static_cast<AudioChannelOpenAL*>(channel);
        alSource3f(c->m_source, AL_POSITION, position.x, position.y, position.z);
    }

    void SetChannelVolume(AudioChannel* channel, float volume) override {
        AudioChannelOpenAL* c = static_cast<AudioChannelOpenAL*>(channel);
        alSourcef(c->m_source, AL_GAIN, volume);
    }

    void SetListener(const AudioVector3& position, const AudioVector3& forward, const AudioVector3& up) override {
        alListener3f(AL_POSITION, position.x, position.y, position.z);
        ALfloat orientation[6] = { forward.x, forward.y, forward.z, up.x, up.y, up.z };
        alListenerfv(AL_ORIENTATION, orientation);
    }

    bool AddDsp(AudioChannel* channel, int32_t dspType) override {
        (void)channel;
        (void)dspType; // DSPs da FMOD nao tem equivalente 1:1; ver efeitos EFX.
        return false;
    }

    bool SetReverb(AudioChannel* channel, const AudioReverbProperties& properties) override {
        (void)channel;
        (void)properties; // EFX (EAX) sera implementado no proximo incremento.
        return false;
    }
};

AudioBackendOpenAL* s_openalBackend;

} // namespace

AudioBackend* AudioBackend::Get() {
    if (!s_openalBackend) {
        s_openalBackend = new AudioBackendOpenAL();
    }

    return s_openalBackend;
}

#endif
