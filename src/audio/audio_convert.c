#include "audio_convert_internal.h"
#include "common/string_utils.h"

bool audioConvert(PreprocessRunConfig* options, DataWin* dataWin) {
    fprintf(stderr, "cinnamon-preprocessor: processing audio\n");
    if (options->existingAudioAction == CINNAMON_AUDIO_EXISTING_ACTION_UNSET)
        options->existingAudioAction = CINNAMON_AUDIO_EXISTING_ACTION_SKIP;

    SbkEntry* streamedEntries = NULL;
    bool ok = audioBuildStreamBank(options, dataWin, &streamedEntries);
    if (ok) ok = audioBuildBank(options, dataWin, streamedEntries);
    free(streamedEntries);
    // --music-adpcm: every SOND entry forced to DSP-ADPCM
    if (ok && options->musicAdpcm) {
        for (uint32_t i = 0u; i < dataWin->sond.count; ++i) {
            char* source = audioFindSource(options, &dataWin->sond.sounds[i]);
            if (source != NULL && strEndsWithNoCase(source, ".ogg")) {
                options->encodedOggSources = safeRealloc(options->encodedOggSources,
                    (options->encodedOggSourceCount + 1u) * sizeof(*options->encodedOggSources));
                options->encodedOggSources[options->encodedOggSourceCount++] = source;
            } else {
                free(source);
            }
        }
    }
    if (ok)
        fprintf(stderr, "Packed SOND audio into %s ADPCM sound_bank.bin at %u Hz\n",
            targetInfo(options->user.target)->audioBankLabel, CINNAMON_AUDIO_SAMPLE_RATE);
    audioClearIndex();
    return ok;
}
