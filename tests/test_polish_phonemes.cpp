#define PROGMEM
#include "FileSystems.h"
#include "data/intonations.h"
#include "data/lang/zlw/pl.h"
#include "data/phondata.h"
#include "data/phonindex.h"
#include "data/phontab.h"
#include "data/pl_dict.h"
#include "speak_lib.h"
#include "test_util.h"

#include <clocale>
#include <string>

static std::string phonemes(const char *text) {
  const void *input = text;
  const char *result = espeak_TextToPhonemes(&input, espeakCHARS_UTF8, 0);
  CHECK(result && *result, text);
  return result ? result : "";
}

int main() {
  file_systems::FileSystemMemory fsm("/mem");
  fsm.add("/mem/data/phontab", espeak_ng_data_phontab, espeak_ng_data_phontab_len);
  fsm.add("/mem/data/phonindex", espeak_ng_data_phonindex, espeak_ng_data_phonindex_len);
  fsm.add("/mem/data/phondata", espeak_ng_data_phondata, espeak_ng_data_phondata_len);
  fsm.add("/mem/data/intonations", espeak_ng_data_intonations, espeak_ng_data_intonations_len);
  fsm.add("/mem/data/pl_dict", espeak_ng_data_pl_dict, espeak_ng_data_pl_dict_len);
  fsm.add("/mem/data/lang/pl", espeak_ng_data_lang_zlw_pl, espeak_ng_data_lang_zlw_pl_len);

  CHECK(espeak_Initialize(AUDIO_OUTPUT_SYNCH_PLAYBACK, 500, "/mem/data", 0) > 0,
        "eSpeak should initialise");
  // Reset the locale after initialisation to simulate embedded libc.
  CHECK(std::setlocale(LC_CTYPE, "C"), "C locale should be available");
  CHECK(espeak_SetVoiceByName("pl") == EE_OK, "Polish voice should load");

  CHECK(phonemes(u8"Łączność i zegar") == phonemes(u8"łączność i zegar"),
        "capital Ł keeps its Polish pronunciation");
  CHECK(phonemes(u8"Średnie fale") == phonemes(u8"średnie fale"),
        "capital Ś keeps its Polish pronunciation");
  CHECK(phonemes(u8"Ćwiczenie") == phonemes(u8"ćwiczenie"),
        "capital Ć keeps its Polish pronunciation");

  TEST_EXIT();
}
