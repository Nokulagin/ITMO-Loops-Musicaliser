add_executable(itmoloops
    main.cpp
)

target_include_directories(itmoloops
    PRIVATE
    ${CMAKE_SOURCE_DIR}/lib/AudioMixer
)

target_link_libraries(itmoloops
    PRIVATE
    audio_mixer
)

