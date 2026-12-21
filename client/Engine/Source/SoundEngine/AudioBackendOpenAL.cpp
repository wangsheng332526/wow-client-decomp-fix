#include "Engine/Source/SoundEngine/AudioBackend.h"

// Backend OpenAL Soft.
//
// Ativacao: compilar com WOWDECOMP_AUDIO_OPENAL=1 e linkar a OpenAL
// (openal32 / libopenal). Os headers AL vivem em
// Engine/Source/SoundEngine/fmodex/lib/openal/include (vendored).
//
// Enquanto a opcao nao estiver habilitada no CMake, este arquivo compila vazio para
// manter o build verde em todas as plataformas.

#if defined(WOWDECOMP_AUDIO_OPENAL)

#include "fmodex/lib/openal/include/al/al.h"
#include "fmodex/lib/openal/include/al/alc.h"

#include <cstring>

namespace {

class AudioSoundOpenAL : public AudioSound {
    public:
    ALuint buffer;
    bool is3d;

    AudioSoundOpenAL() : buffer(0), is3d(false) {}
    ~AudioSoundOpenAL() {
        if (buffer) {
            alDeleteBuffers(1, &buffer);
        }
    }
};

class AudioChannelOpenAL : public AudioChannel {
    public:
    ALuint source;

    AudioChannelOpenAL() : source(0) {}
    ~AudioChannelOpenAL() {
        if (source) {
            alSourceStop(source);
            alDeleteSources(1, &source);
        }
    }
};

class AudioBackendOpenAL : public AudioBackend {
    public:
    ALCdevice* m_device;
    ALCcontext* m_context;
    bool m_initialized;

    AudioBackendOpenAL() : m_device(nullptr), m_context(nullptr), m_initialized(false) {}

    bool Initialize(uint32_t maxChannels) override {
        (void)maxChannels;

        // Tentar abrir o dispositivo OpenAL default
        m_device = alcOpenDevice(nullptr);
        if (!m_device) {
            return false;
        }

        // Criar contexto OpenAL
        m_context = alcCreateContext(m_device, nullptr);
        if (!m_context || !alcMakeContextCurrent(m_context)) {
            if (m_device) {
                alcCloseDevice(m_device);
                m_device = nullptr;
            }
            return false;
        }

        // Habilitar efetos 3D
        alDistanceModel(AL_INVERSE_DISTANCE_CLAMPED);
        alDopplerFactor(1.0f);
        alSpeedOfSound(343.3f);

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
        // OpenAL gerencia sua propria memoria
        (void)alloc;
        (void)realloc;
        (void)free;
    }

    AudioSound* CreateSound(const void* data, uint32_t size, bool is3d, bool stream) override {
        if (!m_initialized) {
            return nullptr;
        }

        AudioSoundOpenAL* sound = new AudioSoundOpenAL();
        sound->is3d = is3d;

        // Para sons em memoria, criamos um buffer
        alGenBuffers(1, &sound->buffer);

        // Adicionar flag de stream se necessario
        if (stream) {
            // Para streaming completo, precisariamos de uma classe de stream
            // Aqui criamos um buffer estatico simples
            alBufferData(sound->buffer, AL_FORMAT_MONO16, data, static_cast<ALsizei>(size), 44100);
        } else {
            alBufferData(sound->buffer, AL_FORMAT_MONO16, data, static_cast<ALsizei>(size), 44100);
        }

        return sound;
    }

    void DestroySound(AudioSound* sound) override {
        delete sound;
    }

    AudioChannel* PlaySound(AudioSound* sound, bool paused) override {
        if (!m_initialized) {
            return nullptr;
        }

        AudioSoundOpenAL* s = static_cast<AudioSoundOpenAL*>(sound);
        AudioChannelOpenAL* channel = new AudioChannelOpenAL();

        alGenSources(1, &channel->source);
        alSourcei(channel->source, AL_BUFFER, static_cast<ALint>(s->buffer));
        alSourcef(channel->source, AL_GAIN, 1.0f);
        alSourcef(channel->source, AL_REFERENCE_DISTANCE, 1.0f);
        alSourcef(channel->source, AL_MAX_DISTANCE, 10000.0f);
        alSourcef(channel->source, AL_ROLLOFF_FACTOR, 1.0f);

        if (s->is3d) {
            alSourcei(channel->source, AL_SOURCE_MODE, AL_MODE_3D);
        }

        if (paused) {
            alSourcePause(channel->source);
        } else {
            alSourcePlay(channel->source);
        }

        return channel;
    }

    void StopChannel(AudioChannel* channel) override {
        AudioChannelOpenAL* c = static_cast<AudioChannelOpenAL*>(channel);
        if (c->source) {
            alSourceStop(c->source);
        }
    }

    void SetChannelPaused(AudioChannel* channel, bool paused) override {
        AudioChannelOpenAL* c = static_cast<AudioChannelOpenAL*>(channel);
        if (c->source) {
            if (paused) {
                alSourcePause(c->source);
            } else {
                alSourcePlay(c->source);
            }
        }
    }

    AudioChannelState GetChannelState(AudioChannel* channel) override {
        AudioChannelOpenAL* c = static_cast<AudioChannelOpenAL*>(channel);
        if (!c->source) {
            return AudioChannel_Stopped;
        }

        ALint state = 0;
        alGetSourcei(c->source, AL_SOURCE_STATE, &state);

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
        if (c->source) {
            alSource3f(c->source, AL_POSITION, position.x, position.y, position.z);
        }
    }

    void SetChannelVolume(AudioChannel* channel, float volume) override {
        AudioChannelOpenAL* c = static_cast<AudioChannelOpenAL*>(channel);
        if (c->source) {
            alSourcef(c->source, AL_GAIN, volume);
        }
    }

    void SetListener(const AudioVector3& position,
                     const AudioVector3& forward,
                     const AudioVector3& up) override {
        if (!m_initialized) {
            return;
        }

        // Posicao do listener
        alListener3f(AL_POSITION, position.x, position.y, position.z);

        // Orientacao: forward + up
        ALfloat orientation[6] = { forward.x, forward.y, forward.z, up.x, up.y, up.z };
        alListenerfv(AL_ORIENTATION, orientation);
    }

    bool AddDsp(AudioChannel* channel, int32_t dspType) override {
        // OpenAL Soft tem EFX para efeitos DSP
        // Para implementacao mais completa, usar ALC_EXT_EFX
        (void)channel;
        (void)dspType;
        return false;
    }

    bool SetReverb(AudioChannel* channel, const AudioReverbProperties& properties) override {
        // EFX Reverb - requer ALCFX_EXT ou similar
        (void)channel;
        (void)properties;
        return false;
    }
};

} // namespace

// Instancia global do backend OpenAL
static AudioBackendOpenAL* s_openalBackend = nullptr;

AudioBackend* AudioBackend::Get() {
    if (!s_openalBackend) {
        s_openalBackend = new AudioBackendOpenAL();
    }
    return s_openalBackend;
}

#endif // WOWDECOMP_AUDIO_OPENAL