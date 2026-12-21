#include "Engine/Source/SoundEngine/AudioBackend.h"
#include "Engine/Source/SoundEngine/SoundEngine.h"
#include "Engine/Source/SoundEngine/fmodex/src/fmod.hpp"
#include "Engine/Source/SoundEngine/fmodex/src/fmod_errors.h"

#ifndef WOWDECOMP_AUDIO_OPENAL
// Adaptador AudioBackend -> FMOD Ex.
//
// Este adaptador implementa a interface AudioBackend usando o FMOD Ex já existente
// no projeto. Ele serve como ponte para a migração futura para OpenAL Soft/miniaudio.
// Enquanto o backend alternativo não estiver pronto, o FMOD continua como backend
// principal (padrao no CMake).

class AudioSoundFmod : public AudioSound {
    public:
        FMOD::Sound* m_fmodSound;
        FMOD_MODE m_mode;
        bool m_is3d;

        AudioSoundFmod() : m_fmodSound(nullptr), m_is3d(false) {}
        ~AudioSoundFmod() {
            if (m_fmodSound) {
                m_fmodSound->release();
            }
        }
};

class AudioChannelFmod : public AudioChannel {
    public:
        FMOD::Channel* m_fmodChannel;

        AudioChannelFmod() : m_fmodChannel(nullptr) {}
        ~AudioChannelFmod() {
            if (m_fmodChannel) {
                m_fmodChannel->stop();
                // FMOD::Channel não tem release em esta versão
            }
        }
};

class AudioBackendFmod : public AudioBackend {
    private:
        AudioSoundFmod* m_captureSound;
        bool m_initialized;
        uint32_t m_maxChannels;

        FMOD::System* m_system;

    public:
        AudioBackendFmod() : m_initialized(false), m_captureSound(nullptr), 
                            m_maxChannels(128), m_system(nullptr) {}

        bool Initialize(uint32_t maxChannels) override {
            m_maxChannels = maxChannels;
            int32_t numChannels = static_cast<int32_t>(maxChannels);
            int32_t outputDriverIndex = 0;

            int32_t result = SE2::Init(
                numChannels,
                nullptr,  // positionCallback
                1,        // enableReverb (default on)
                0,        // enableSoftwareHRTF
                &numChannels,
                &outputDriverIndex,
                nullptr,  // outputDriverName
                nullptr,  // volumeCallback
                0         // restart
            );

            m_initialized = (result != 0);
            m_system = SE2::GetSystem();
            return m_initialized;
        }

        void Shutdown() override {
            int32_t restart = 1;
            SE2::ShutDown(restart);
            SE2::HeartBeat(nullptr, nullptr);
            m_initialized = false;
        }

        bool IsInitialized() const override {
            return m_initialized && SE2::IsInitialized();
        }

        void SetMemoryCallbacks(void* (*alloc)(uint32_t, uint32_t),
                                void* (*realloc)(void*, uint32_t, uint32_t),
                                void (*free)(void*, uint32_t)) override {
            // O FMOD já usa os callbacks registrados em SE2::Init via
            // FMOD_Memory_Initialize com FSoundAllocCallback, etc.
            (void)alloc;
            (void)realloc;
            (void)free;
        }

        AudioSound* CreateSound(const void* data, uint32_t size, bool is3d, bool stream) override {
            if (!m_system || !m_initialized) {
                return nullptr;
            }

            AudioSoundFmod* sound = new AudioSoundFmod();
            sound->m_is3d = is3d;

            FMOD_MODE mode = FMOD_2D | FMOD_SOFTWARE;
            if (is3d) {
                mode = FMOD_3D | FMOD_SOFTWARE;
            }

            // Para streaming, adicionamos FMOD_CREATESTREAM
            if (stream) {
                mode |= FMOD_CREATESTREAM;
            }

            FMOD_CREATESOUNDEXINFO exinfo;
            memset(&exinfo, 0, sizeof(exinfo));
            exinfo.cbsize = sizeof(exinfo);
            exinfo.length = size;
            exinfo.suggestedsoundtype = FMOD_SOUND_TYPE_UNKNOWN;

            FMOD_RESULT result = m_system->createSound(
                static_cast<const char*>(data),
                mode,
                &exinfo,
                &sound->m_fmodSound
            );

            if (result != FMOD_OK) {
                SE2::Log_Write(__LINE__, __FILE__, result, "CreateSound failed");
                delete sound;
                return nullptr;
            }

            return sound;
        }

        void DestroySound(AudioSound* sound) override {
            delete sound;
        }

        AudioChannel* PlaySound(AudioSound* sound, bool paused) override {
            if (!m_system || !m_initialized) {
                return nullptr;
            }

            AudioSoundFmod* fmodSound = static_cast<AudioSoundFmod*>(sound);
            AudioChannelFmod* channel = new AudioChannelFmod();

            FMOD_RESULT result = m_system->playSound(
                FMOD_CHANNEL_FREE,
                fmodSound->m_fmodSound,
                paused,
                &channel->m_fmodChannel
            );

            if (result != FMOD_OK) {
                SE2::Log_Write(__LINE__, __FILE__, result, "PlaySound failed");
                delete channel;
                return nullptr;
            }

            // Aplicar volume padrao
            channel->m_fmodChannel->setVolume(1.0f);

            return channel;
        }

        void StopChannel(AudioChannel* channel) override {
            AudioChannelFmod* fmodChannel = static_cast<AudioChannelFmod*>(channel);
            if (fmodChannel->m_fmodChannel) {
                fmodChannel->m_fmodChannel->stop();
            }
        }

        void SetChannelPaused(AudioChannel* channel, bool paused) override {
            AudioChannelFmod* fmodChannel = static_cast<AudioChannelFmod*>(channel);
            if (fmodChannel->m_fmodChannel) {
                fmodChannel->m_fmodChannel->setPaused(paused);
            }
        }

        AudioChannelState GetChannelState(AudioChannel* channel) override {
            AudioChannelFmod* fmodChannel = static_cast<AudioChannelFmod*>(channel);
            if (!fmodChannel->m_fmodChannel) {
                return AudioChannel_Stopped;
            }

            bool isPlaying = false;
            FMOD_RESULT result = fmodChannel->m_fmodChannel->isPlaying(&isPlaying);

            if (result != FMOD_OK) {
                return AudioChannel_Stopped;
            }

            if (isPlaying) {
                return AudioChannel_Playing;
            }

            bool isPaused = false;
            if (fmodChannel->m_fmodChannel->getPaused(&isPaused) == FMOD_OK && isPaused) {
                return AudioChannel_Paused;
            }

            return AudioChannel_Stopped;
        }

        void SetChannelPosition(AudioChannel* channel, const AudioVector3& position) override {
            AudioChannelFmod* fmodChannel = static_cast<AudioChannelFmod*>(channel);
            if (!fmodChannel->m_fmodChannel) {
                return;
            }

            FMOD_VECTOR vec = { position.x, position.y, position.z };
            fmodChannel->m_fmodChannel->set3DAttributes(&vec, nullptr);
        }

        void SetChannelVolume(AudioChannel* channel, float volume) override {
            AudioChannelFmod* fmodChannel = static_cast<AudioChannelFmod*>(channel);
            if (fmodChannel->m_fmodChannel) {
                fmodChannel->m_fmodChannel->setVolume(volume);
            }
        }

        void SetListener(const AudioVector3& position,
                         const AudioVector3& forward,
                         const AudioVector3& up) override {
            if (!m_system || !m_initialized) {
                return;
            }

            FMOD_VECTOR listenerPos = { position.x, position.y, position.z };
            FMOD_VECTOR listenerVel = { 0.0f, 0.0f, 0.0f };

            // FMOD usa 2 vetores separados para forward e up
            FMOD_VECTOR orientation[2] = {
                { forward.x, forward.y, forward.z },
                { up.x, up.y, up.z }
            };

            m_system->set3DListenerAttributes(0, &listenerPos, &listenerVel,
                                               reinterpret_cast<const FMOD_VECTOR*>(&orientation[0]),
                                               reinterpret_cast<const FMOD_VECTOR*>(&orientation[1]));
        }

        bool AddDsp(AudioChannel* channel, int32_t dspType) override {
            AudioChannelFmod* fmodChannel = static_cast<AudioChannelFmod*>(channel);
            if (!fmodChannel->m_fmodChannel || !m_system) {
                return false;
            }

            FMOD_DSP_TYPE type = static_cast<FMOD_DSP_TYPE>(dspType);
            FMOD::DSP* dsp = nullptr;

            FMOD_RESULT result = m_system->createDSPByType(type, &dsp);
            if (result != FMOD_OK) {
                return false;
            }

            result = fmodChannel->m_fmodChannel->addDSP(dsp);
            if (result != FMOD_OK) {
                dsp->release();
                return false;
            }

            dsp->release();  // FMOD mantem referencia interna
            return true;
        }

        bool SetReverb(AudioChannel* channel, const AudioReverbProperties& properties) override {
            // O reverb no FMOD e manejado pelo SE2::SetReverb
            (void)channel;
            (void)properties;
            return false;
        }
};

// Instancia global do backend FMOD
static AudioBackendFmod* s_fmodBackend = nullptr;

AudioBackend* AudioBackend::Get() {
    if (!s_fmodBackend) {
        s_fmodBackend = new AudioBackendFmod();
    }
    return s_fmodBackend;
}

#endif // !WOWDECOMP_AUDIO_OPENAL