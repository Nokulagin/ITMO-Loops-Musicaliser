#pragma once

#include <cstdint>
#include <fstream>
#include <string>
#include <vector>
namespace wav {

const char kChunkId[] = "RIFF";
const char kFormat[] = "WAVE";

const char kSubChunk1Id[] = "fmt ";
const uint32_t kSubChunk1Size = 16;
const uint16_t kAudioFormat = 1;
const uint16_t kNumChannels = 1;
const uint32_t kSampleRate = 44100;
const uint32_t kByteRate = 88200;
const uint16_t kBlockAlign = 2;
const uint16_t kBitsPerSample = 16;

const char kSubChunk2Id[] = "data";

bool ValidateWav(const std::string& file_name);
void WriteWavHeader(std::ofstream& out);
void WriteWavSizes(std::ofstream& out, uint32_t file_size, uint32_t data_size);
uint32_t ReadWavSize(std::ifstream& in);
void WriteWavData(std::ofstream& out, std::vector<float>& data);
std::vector<float> ReadSample(std::ifstream& in);
}  // namespace wav
