# Tests for github.com/pschatzmann/arduino-espeak-ng/issues/34 and its fix
# ("fix broken ISAlpha()"): IsAlpha()/IsDigit()/IsSpace() in common.c must
# classify non-ASCII letters (Vietnamese, etc.) correctly both on desktop
# (where libc's iswalpha() etc. work once espeak_Initialize() sets a UTF-8
# locale) and on embedded targets (where that locale setup is unavailable,
# so the ARDUINO build uses the self-contained ucd_isalpha() Unicode tables
# instead of libc).

add_executable(test_ctype_desktop test_ctype_desktop.c)
target_link_libraries(test_ctype_desktop arduino-espeak-ng)
add_test(NAME test_ctype_desktop COMMAND test_ctype_desktop)

add_executable(test_ctype_arduino_sim test_ctype_arduino_sim.c)
target_link_libraries(test_ctype_arduino_sim arduino-espeak-ng-arduinosim)
add_test(NAME test_ctype_arduino_sim COMMAND test_ctype_arduino_sim)

add_executable(test_vietnamese_phonemes test_vietnamese_phonemes.cpp)
target_link_libraries(test_vietnamese_phonemes arduino-espeak-ng-arduinosim arduino-posix-fs arduino_emulator)
add_test(NAME test_vietnamese_phonemes COMMAND test_vietnamese_phonemes)

# Regression test for github.com/pschatzmann/arduino-espeak-ng/issues/35
# ("When I change voice in runtime, it causes exception on ESP32-C6"):
# switching between voices at runtime must not crash.
add_executable(test_voice_switch test_voice_switch.cpp)
target_link_libraries(test_voice_switch arduino-espeak-ng-arduinosim arduino-posix-fs arduino_emulator)
add_test(NAME test_voice_switch COMMAND test_voice_switch)

# Regression test for github.com/pschatzmann/arduino-espeak-ng/issues/36
# ("Setup failed on ESP32-S3 N16R8"): open() must not store a dangling
# pointer to a caller's stack-local path buffer.
add_executable(test_dangling_open_path test_dangling_open_path.cpp)
target_link_libraries(test_dangling_open_path arduino-posix-fs arduino_emulator)
add_test(NAME test_dangling_open_path COMMAND test_dangling_open_path)

# Regression test for github.com/pschatzmann/arduino-espeak-ng/issues/37
# ('Words containing "fi"/"st"/"ff"/"fl" are spoken as "letter FB0x" on
# ESP32'): the .replace table must be found regardless of the alignment of
# the memory-mapped dictionary data.
add_executable(test_dict_alignment test_dict_alignment.cpp)
target_link_libraries(test_dict_alignment arduino-espeak-ng-arduinosim arduino-posix-fs arduino_emulator)
add_test(NAME test_dict_alignment COMMAND test_dict_alignment)

# Capitalised Polish labels must survive an ASCII-only embedded locale.
add_executable(test_polish_phonemes test_polish_phonemes.cpp)
target_link_libraries(test_polish_phonemes arduino-espeak-ng-arduinosim arduino-posix-fs arduino_emulator)
add_test(NAME test_polish_phonemes COMMAND test_polish_phonemes)
