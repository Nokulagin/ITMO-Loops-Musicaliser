#include <cstdint>
#include <cstring>
#include <fstream>
#include <ios>
#include <optional>
#include <string>
#include <vector>

#include "WavEditor.h"

namespace {

int32_t ReadUint32t(char buffer[4]) {
  return static_cast<uint32_t>((static_cast<uint8_t>(buffer[0]) << 0) |
                               (static_cast<uint8_t>(buffer[1]) << 8) |
                               (static_cast<uint8_t>(buffer[2]) << 16) |
                               (static_cast<uint8_t>(buffer[3]) << 24));
}

int16_t ReadUint16t(char buffer[2]) {
  return static_cast<uint16_t>((static_cast<uint8_t>(buffer[0]) << 0) |
                               (static_cast<uint8_t>(buffer[1]) << 8));
}

void WriteUint32t(char buffer[4], uint32_t value) {
  buffer[0] = static_cast<char>(value & 0xFF);
  buffer[1] = static_cast<char>((value >> 8) & 0xFF);
  buffer[2] = static_cast<char>((value >> 16) & 0xFF);
  buffer[3] = static_cast<char>((value >> 24) & 0xFF);
}

void WriteUint16t(char buffer[2], uint16_t value) {
  buffer[0] = static_cast<char>(value & 0xFF);
  buffer[1] = static_cast<char>((value >> 8) & 0xFF);
}

void WriteInt16t(char buffer[2], int16_t value) {
  buffer[0] = static_cast<char>(value & 0xFF);
  buffer[1] = static_cast<char>((value >> 8) & 0xFF);
}

bool Validate4ByteLabel(std::ifstream& wav_file, const char label[]) {
  char buffer[4];
  wav_file.read(buffer, 4);
  if (wav_file.gcount() < 4) {
    return false;
  }
  if (strncmp(buffer, label, 4) != 0) {
    return false;
  }

  return true;
}

bool ValidateUint16_t(std::ifstream& wav_file, uint16_t num) {
  char buffer[sizeof(uint16_t)];
  wav_file.read(buffer, sizeof(uint16_t));
  if (wav_file.gcount() < sizeof(uint16_t)) {
    return false;
  }
  uint16_t audio_format = ReadUint16t(buffer);
  if (audio_format != num) {
    return false;
  }

  return true;
}

bool ValidateUint32_t(std::ifstream& wav_file, uint32_t num) {
  char buffer[sizeof(uint32_t)];
  wav_file.read(buffer, sizeof(uint32_t));
  if (wav_file.gcount() < sizeof(uint32_t)) {
    return false;
  }
  uint32_t audio_format = ReadUint32t(buffer);
  if (audio_format != num) {
    return false;
  }

  return true;
}

bool ReadFileSize(std::ifstream& wav_file) {
  char buffer[sizeof(uint32_t)];
  wav_file.read(buffer, sizeof(uint32_t));
  if (wav_file.gcount() < sizeof(uint32_t)) {
    return {};
  }
  uint32_t file_size = ReadUint32t(buffer);
  if (file_size <= 0) {
    return {};
  }

  return true;
}

std::optional<uint32_t> ReadSubChunk2Size(std::ifstream& wav_file) {
  char buffer[sizeof(uint32_t)];
  wav_file.read(buffer, sizeof(uint32_t));
  if (wav_file.gcount() < sizeof(uint32_t)) {
    return {};
  }
  uint32_t subchunk_size = ReadUint32t(buffer);
  if (subchunk_size <= 0) {
    return {};
  }

  return subchunk_size;
}

}  // namespace

namespace wav {

bool ValidateWav(const std::string& wav_name) {
  std::ifstream wav_file(wav_name, std::ios::binary);

  if (!wav_file.is_open()) {
    return false;
  }

  if (!Validate4ByteLabel(wav_file, wav::kChunkId)) {
    return false;
  }

  if (!ReadFileSize(wav_file)) {
    return false;
  }

  if (!Validate4ByteLabel(wav_file, wav::kFormat)) {
    return false;
  }

  if (!Validate4ByteLabel(wav_file, wav::kSubChunk1Id)) {
    return false;
  }

  if (!ValidateUint32_t(wav_file, wav::kSubChunk1Size)) {
    return false;
  }

  if (!ValidateUint16_t(wav_file, wav::kAudioFormat)) {
    return false;
  }

  if (!ValidateUint16_t(wav_file, wav::kNumChannels)) {
    return false;
  }

  if (!ValidateUint32_t(wav_file, wav::kSampleRate)) {
    return false;
  }

  if (!ValidateUint32_t(wav_file, wav::kByteRate)) {
    return false;
  }

  if (!ValidateUint16_t(wav_file, wav::kBlockAlign)) {
    return false;
  }

  if (!ValidateUint16_t(wav_file, wav::kBitsPerSample)) {
    return false;
  }

  if (!Validate4ByteLabel(wav_file, wav::kSubChunk2Id)) {
    return false;
  }

  if (!ReadSubChunk2Size(wav_file)) {
    return false;
  }

  return true;
};

void WriteWavHeader(std::ofstream& out) {
  out.write(kChunkId, sizeof(kChunkId) - 1);
  out.seekp(4, std::ios::cur);
  out.write(kFormat, sizeof(kFormat) - 1);
  out.write(kSubChunk1Id, sizeof(kSubChunk1Id) - 1);
  char buffer[4];
  WriteUint32t(buffer, kSubChunk1Size);
  out.write(buffer, sizeof(kSubChunk1Size));
  WriteUint16t(buffer, kAudioFormat);
  out.write(buffer, sizeof(kAudioFormat));
  WriteUint16t(buffer, kNumChannels);
  out.write(buffer, sizeof(kNumChannels));
  WriteUint32t(buffer, kSampleRate);
  out.write(buffer, sizeof(kSampleRate));
  WriteUint32t(buffer, kByteRate);
  out.write(buffer, sizeof(kByteRate));
  WriteUint16t(buffer, kBlockAlign);
  out.write(buffer, sizeof(kBlockAlign));
  WriteUint16t(buffer, kBitsPerSample);
  out.write(buffer, sizeof(kBitsPerSample));
  out.write(kSubChunk2Id, sizeof(kSubChunk2Id) - 1);
  out.seekp(4, std::ios::cur);
}

void WriteWavData(std::ofstream& out, std::vector<float>& data) {
  std::vector<char> samples(data.size() * 2, 0);
  for (int i = 0; i < data.size(); i++) {
    int32_t data_part = static_cast<int32_t>(data[i] * INT16_MAX);
    int16_t sample;
    if (data_part > INT16_MAX) {
      sample = INT16_MAX;
    } else if (data_part < INT16_MIN) {
      sample = INT16_MIN;
    } else {
      sample = static_cast<int16_t>(data_part);
    }

    char buffer[2];
    WriteInt16t(buffer, sample);

    samples[i * 2] = buffer[0];
    samples[i * 2 + 1] = buffer[1];
  }

  out.write(samples.data(), samples.size());
}

uint32_t ReadWavSize(std::ifstream& in) {
  in.seekg(40, std::ios::beg);
  return ReadSubChunk2Size(in).value();
}

std::vector<float> ReadSample(std::ifstream& in) {
  uint32_t size = ReadWavSize(in);
  std::vector<float> sample(size / 2, 0);
  in.seekg(44, std::ios::beg);
  std::vector<char> buffer(size);
  in.read(buffer.data(), size);
  for (int i = 0; i < size / 2; i++) {
    int16_t signal = ReadUint16t(buffer.data() + i * 2);
    sample[i] = static_cast<float>(signal) / INT16_MAX;
  }

  return sample;
}

void WriteWavSizes(std::ofstream& out, uint32_t file_size, uint32_t data_size) {
  char buffer[4];
  WriteUint32t(buffer, file_size);
  out.seekp(4, std::ios::beg);
  out.write(buffer, 4);

  WriteUint32t(buffer, data_size);
  out.seekp(40, std::ios::beg);
  out.write(buffer, 4);
}

}  // namespace wav
