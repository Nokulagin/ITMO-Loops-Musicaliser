add_library(instruments
    instruments/Instruments.cpp
    instruments/Effects.cpp
    instruments/Notes.h
    instruments/Effects.h
    instruments/Instruments.h
)

target_include_directories(instruments
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/instruments
    ${CMAKE_CURRENT_SOURCE_DIR}/wav
)

add_library(wav
    wav/WavEditor.cpp
    wav/WavEditor.h
)

target_include_directories(wav
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/wav
)

add_library(dsl
    dsl/DSLParsers.h
    dsl/ParserBase.cpp
    dsl/GeneralParser.cpp
    dsl/InstrumentParser.cpp
    dsl/EffectParser.cpp
)

target_include_directories(dsl
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/dsl
    ${CMAKE_CURRENT_SOURCE_DIR}/factory
)

add_library(factory
    factory/InstrumentFactories.cpp
    factory/InstrumentFactories.h
    factory/EffectFactories.cpp
    factory/EffectFactories.h
)

target_include_directories(factory
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/factory
    ${CMAKE_CURRENT_SOURCE_DIR}/instruments
)

target_link_libraries(factory PUBLIC instruments)

target_link_libraries(dsl PUBLIC instruments factory)

add_library(audio_mixer
    AudioMixer/AudioMixer.cpp
    AudioMixer/AudioMixer.h
)

target_include_directories(audio_mixer
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/AudioMixer
    ${CMAKE_CURRENT_SOURCE_DIR}/dsl
    ${CMAKE_CURRENT_SOURCE_DIR}/instruments
    ${CMAKE_CURRENT_SOURCE_DIR}/wav
    ${CMAKE_CURRENT_SOURCE_DIR}/factory
)

target_link_libraries(audio_mixer PUBLIC dsl instruments wav factory)
