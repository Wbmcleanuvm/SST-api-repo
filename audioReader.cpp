#define MINIAUDIO_IMPLEMENTATION
#include "api/miniaudio.h"
#include <cstdio>
#include <cstring>
#include <atomic>
#include <csignal>
#include <cmath>

// ── Config ────────────────────────────────────────────────────────────────────
static constexpr ma_uint32 SAMPLE_RATE   = 44100;
static constexpr ma_uint32 CHANNELS      = 1;           // mono mic
static constexpr ma_format SAMPLE_FORMAT = ma_format_f32;
static constexpr const char* OUTPUT_FILE = "recording.wav";
// ─────────────────────────────────────────────────────────────────────────────

static std::atomic<bool> g_running{true};
static ma_encoder         g_encoder;

// Called by miniaudio on a background thread whenever new mic frames arrive.
void data_callback(ma_device* pDevice, void* pOutput, const void* pInput,
                   ma_uint32 frameCount)
{
    (void)pDevice;
    (void)pOutput; // capture device: output buffer is unused

    const float* samples = static_cast<const float*>(pInput);

    // ── Write frames to WAV file ──────────────────────────────────────────────
    ma_uint64 framesWritten = 0;
    ma_encoder_write_pcm_frames(&g_encoder, samples, frameCount, &framesWritten);
    // ─────────────────────────────────────────────────────────────────────────

    // ── Live VU meter ─────────────────────────────────────────────────────────
    float sum = 0.0f;
    for (ma_uint32 i = 0; i < frameCount * CHANNELS; ++i)
        sum += samples[i] * samples[i];

    float rms = std::sqrt(sum / static_cast<float>(frameCount * CHANNELS));
    int   bar = static_cast<int>(rms * 200.0f);
    if (bar > 50) bar = 50;

    char meter[52] = {};
    std::memset(meter, '=', static_cast<size_t>(bar));
    meter[bar] = '\0';

    std::printf("\r[%-50s] %.4f  ", meter, rms);
    std::fflush(stdout);
    // ─────────────────────────────────────────────────────────────────────────
}

// Ctrl-C handler so we can shut down cleanly.
void signal_handler(int) { g_running = false; }

int main()
{
    std::signal(SIGINT, signal_handler);

    // 1. Encoder (WAV writer) ──────────────────────────────────────────────────
    ma_encoder_config encConfig = ma_encoder_config_init(
        ma_encoding_format_wav, SAMPLE_FORMAT, CHANNELS, SAMPLE_RATE);

    if (ma_encoder_init_file(OUTPUT_FILE, &encConfig, &g_encoder) != MA_SUCCESS) {
        std::fprintf(stderr, "Failed to open output file: %s\n", OUTPUT_FILE);
        return 1;
    }

    // 2. Device config ─────────────────────────────────────────────────────────
    ma_device_config config = ma_device_config_init(ma_device_type_capture);
    config.capture.format   = SAMPLE_FORMAT;
    config.capture.channels = CHANNELS;
    config.sampleRate        = SAMPLE_RATE;
    config.dataCallback      = data_callback;
    config.pUserData         = nullptr;

    // 3. Initialise device ─────────────────────────────────────────────────────
    ma_device device;
    if (ma_device_init(nullptr, &config, &device) != MA_SUCCESS) {
        std::fprintf(stderr, "Failed to open capture device.\n");
        ma_encoder_uninit(&g_encoder);
        return 1;
    }

    std::printf("Capturing from : %s\n", device.capture.name);
    std::printf("Sample rate    : %u Hz\n", device.sampleRate);
    std::printf("Channels       : %u\n",    device.capture.channels);
    std::printf("Saving to      : %s\n",    OUTPUT_FILE);
    std::printf("Press Ctrl-C to stop.\n\n");

    // 4. Start capture ─────────────────────────────────────────────────────────
    if (ma_device_start(&device) != MA_SUCCESS) {
        std::fprintf(stderr, "Failed to start capture device.\n");
        ma_device_uninit(&device);
        ma_encoder_uninit(&g_encoder);
        return 1;
    }

    // 5. Keep running until Ctrl-C ─────────────────────────────────────────────
    while (g_running)
        ma_sleep(100);

    // 6. Clean up — encoder must be uninit'd BEFORE the device ─────────────────
    std::printf("\nStopping...\n");
    ma_device_uninit(&device);
    ma_encoder_uninit(&g_encoder); // flushes + writes WAV header

    std::printf("Saved to: %s\n", OUTPUT_FILE);
    return 0;
}