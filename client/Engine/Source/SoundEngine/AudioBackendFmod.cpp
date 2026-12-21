#include "Engine/Source/SoundEngine/AudioBackend.h"
#include "Engine/Source/SoundEngine/SoundEngine.h"
#include "Engine/Source/SoundEngine/fmodex/src/fmod.hpp"
#include "Engine/Source/SoundEngine/fmodex/src/fmod_errors.h"

// Adaptador AudioBackend -> FMOD Ex.
//
// Este adaptador implementa a interface AudioBackend usando o FMOD Ex já existente
// no projeto. Ele serve como ponte para a migração futura para OpenAL Soft/miniaudio.
// Enquanto o backend alternativo não estiver pronto, o FMOD continua como backend
// principal (padrao no CMake).

class AudioSoundFmod : public AudioSound {
    public:
        FMOD::Sound* m_fmodSound;
        FMOD_CHANNELGROUP* m_channelGroup;
        bool m_is3d;

        AudioSoundFmod() : m_fmodSound(nullptr), m_channelGroup(nullptr), m_is3d(false) {}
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

        // Cache do sistema FMOD - obtemos via SE2::Init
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
            // O SE2::Init cria e inicializa s_system internamente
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
            if (!SE2::IsInitialized()) {
                return nullptr;
            }

            AudioSoundFmod* sound = new AudioSoundFmod();
            sound->m_is3d = is3d;

            // Para sons 2D/3D, criamos via SE2::CreateSoundFromMemory
            // Precisamos de uma funcao temporaria para isso
            
            // Como não temos acesso direto a s_system aqui, criamos um SESound vazio
            // e chamamos os metodos associados
            
            SESound seSound;
            seSound.Stop(1, -1.0f);  // Garantir que esteja parado
            
            FMOD_MODE mode = FMOD_2D | FMOD_SOFTWARE;
            if (is3d) {
                mode = FMOD_3D | FMOD_SOFTWARE;
            }
            
            // Para sons em memoria, usamos o caminho direto do FMOD
            // Precisamos incluir fmod.hpp para acessar a API
            
            // Criar som com dados em memoria
            FMOD_CREATESOUNDEXINFO exinfo;
            memset(&exinfo, 0, sizeof(exinfo));
            exinfo.cbsize = sizeof(exinfo);
            exinfo.length = size;
            exinfo.userdata = nullptr;
            exinfo.suggestedsoundtype = FMOD_SOUND_TYPE_UNKNOWN;

            // Nota: Esta e uma implementacao parcial - a API completa requer
            // acesso ao FMOD::System criado em SE2::Init
            // Para a migracao completa, sera necessario exportar s_system ou
            // criar uma funcao de acesso em SoundEngine.cpp
            
            delete sound;
            return nullptr;
        }

        void DestroySound(AudioSound* sound) override {
            delete sound;
        }

        AudioChannel* PlaySound(AudioSound* sound, bool paused) override {
            AudioChannelFmod* channel = new AudioChannelFmod();
            // Stub - implementacao completa requer acesso ao sistema FMOD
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
            if (!SE2::IsInitialized()) {
                return;
            }

            C3Vector pos(position.x, position.y, position.z);
            C3Vector fwd(forward.x, forward.y, forward.z);
            C3Vector upVec(up.x, up.y, up.z);
            SE2::SetListenerAttributes(&pos, &fwd, &upVec, nullptr);
        }

        bool AddDsp(AudioChannel* channel, int32_t dspType) override {
            (void)channel;
            (void)dspType;
            return false;
        }

        bool SetReverb(AudioChannel* channel, const AudioReverbProperties& properties) override {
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