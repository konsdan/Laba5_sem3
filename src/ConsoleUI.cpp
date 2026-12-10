#include "ConsoleUI.hpp"

#include <array>
#include <limits>
#include <string>

#include "Biome.hpp"

namespace {

// очищает поток ввода после ошибки разбора
void reset_stream(std::istream& in);

// считает количество ячеек каждого биома на карте
std::array<std::size_t, static_cast<std::size_t>(Biome::Count)>
count_biomes(const WorldMap& map);

}  // namespace

namespace {

void reset_stream(std::istream& in) {
  // сбрасывает флаги ошибки и отбрасывает остаток строки
  in.clear();
  in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::array<std::size_t, static_cast<std::size_t>(Biome::Count)>
count_biomes(const WorldMap& map) {
  // возвращает массив с числом ячеек каждого биома
  std::array<std::size_t, static_cast<std::size_t>(Biome::Count)> counts{};
  counts.fill(0);
  for (std::size_t y = 0; y < map.height(); ++y) {
    for (std::size_t x = 0; x < map.width(); ++x) {
      const auto index = static_cast<std::size_t>(map.at(x, y).biome);
      ++counts[index];
    }
  }
  return counts;
}

}  // namespace

ConsoleUI::ConsoleUI(std::istream& in, std::ostream& out)
    : in_(in), out_(out) {
  // сохраняет ссылки на потоки ввода и вывода
}

MapGenerationParams ConsoleUI::read_params() const {
  // читает у пользователя все параметры генерации и валидирует их
  MapGenerationParams params{};

  params.width = static_cast<std::size_t>(read_long("width  (1..1000): ", 1, 1000));
  params.height = static_cast<std::size_t>(read_long("height (1..1000): ", 1, 1000));

  const long seed_value = read_long("seed   (0..2147483647): ", 0, 2147483647);
  params.moisture_seed = static_cast<std::uint32_t>(seed_value) ^ 0x9E3779B9u;

  params.scale = read_double("scale        (0.5..50): ", 0.5, 50.0);
  params.octaves = static_cast<int>(read_long("octaves      (1..10): ", 1, 10));
  params.persistence = read_double("persistence  (0.1..1): ", 0.1, 1.0);
  params.lacunarity = read_double("lacunarity   (1..4): ", 1.0, 4.0);

  const long moisture_flag = read_long("use moisture (0 or 1): ", 0, 1);
  params.use_moisture = (moisture_flag != 0);

  return params;
}

void ConsoleUI::print_stats(const WorldMap& map) const {
  // печатает размер карты и долю каждого биома
  const auto counts = count_biomes(map);
  const auto total = static_cast<double>(map.size());

  out_ << "\nmap size: " << map.width() << " x " << map.height() << '\n';
  out_ << "biome stats:\n";

  for (std::size_t i = 0; i < counts.size(); ++i) {
    const Biome biome = static_cast<Biome>(i);
    const double share = (total > 0.0)
                             ? 100.0 * static_cast<double>(counts[i]) / total
                             : 0.0;
    out_ << "  " << BiomeUtils::name(biome)
         << ": " << counts[i]
         << " (" << share << " %)\n";
  }
}

long ConsoleUI::read_long(const char* prompt, long min_value, long max_value) const {
  // читает целое число в заданном диапазоне, повторяет при ошибке
  for (;;) {
    out_ << prompt;
    long value = 0;
    if (in_ >> value && value >= min_value && value <= max_value) {
      return value;
    }
    out_ << "invalid input, try again\n";
    reset_stream(in_);
  }
}

double ConsoleUI::read_double(const char* prompt, double min_value, double max_value) const {
  // читает вещественное число в заданном диапазоне, повторяет при ошибке
  for (;;) {
    out_ << prompt;
    double value = 0.0;
    if (in_ >> value && value >= min_value && value <= max_value) {
      return value;
    }
    out_ << "invalid input, try again\n";
    reset_stream(in_);
  }
}

std::uint32_t ConsoleUI::read_seed(const char* prompt) const {
  // читает seed как беззнаковое 32-битное число
  const long value = read_long(prompt, 0, 2147483647);
  return static_cast<std::uint32_t>(value);
}