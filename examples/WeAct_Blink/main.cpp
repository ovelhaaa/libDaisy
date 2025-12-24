#include "daisy_weact.h"

using namespace daisy;

DaisyWeAct hw;

// Variáveis para o efeito Lo-Fi
uint8_t bit_depth = 12; // Começa com 12 bits (crunchy mas audível)
float sample_rate_reduction = 0.0f; // 0.0 a 1.0

void AudioCallback(AudioHandle::InterleavingInputBuffer  in,
                   AudioHandle::InterleavingOutputBuffer out,
                   size_t                                size)
{
    float sample;
    
    // Processamento de Áudio
    for(size_t i = 0; i < size; i += 2)
    {
        // 1. Pega o input do PCM1808 (Canal Esquerdo)
        // Nota: Se não tiver nada ligado no input, isso será ruído ou silêncio.
        sample = in[i];

        // --- EFEITO LO-FI SIMPLES (Bitcrusher) ---
        // Simula redução de bits multiplicando e dividindo por potências de 2
        float crusher = powf(2.0f, (float)bit_depth);
        sample = (int32_t)(sample * crusher) / crusher;
        // -----------------------------------------

        // 2. Envia para o PCM5102 (Saída Stereo)
        out[i]     = sample; // Left
        out[i + 1] = sample; // Right
    }
}

int main(void)
{
    // Initialize Hardware
    hw.Init();
    
    // Configurações de Áudio
    hw.SetAudioBlockSize(4); // Baixa latência
    hw.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);

    // INICIA O ÁUDIO
    // O pino PE3 agora pertence exclusivamente ao PCM1808 (Input)
    hw.StartAudio(AudioCallback);

    // Loop Infinito
    // NÃO PISCAR O LED (PE3) AQUI!
    while(1)
    {
        // Apenas aguarda. O processamento acontece na interrupção do áudio.
        // Futuramente, você pode ler botões em outros pinos aqui
        // para mudar o 'bit_depth'.
        hw.DelayMs(100);
    }
}
