#include "Biome.hpp"

#include <array>

namespace {

struct BiomeInfo {
  char symbol;
  std::string_view name;
  bool is_water;
};

// таблица описания биомов, индексируется значением Biome
const std::array<BiomeInfo, static_cast<std::size_t>(Biome::Count)>& biome_table() noexcept;

// пороги высоты для перехода между биомами
constexpr double k_threshold_deep_ocean = -0.35;
constexpr double k_threshold_sea = -0.15;
constexpr double k_threshold_beach = -0.05;
constexpr double k_threshold_plains = 0.20;
constexpr double k_threshold_forest = 0.40;
constexpr double k_threshold_hills = 0.60;
constexpr double k_threshold_mountains = 0.78;

// порог влажности для разделения пустыни и леса на равнинах
constexpr double k_moisture_desert_max = -0.15;

}  // namespace

namespace {

const std::array<BiomeInfo, static_cast<std::size_t>(Biome::Count)>& biome_table() noexcept {
  static const std::array<BiomeInfo, static_cast<std::size_t>(Biome::Count)> table = {{
      {'~', "ocean", true},
      {'~', "sea", true},
      {'.', "beach", false},
      {':', "desert", false},
      {'"', "plains", false},
      {'T', "forest", false},
      {'n', "hills", false},
      {'^', "mountains", false},
      {'*', "snow", false},
  }};
  return table;
}

}  // namespace

char BiomeUtils::symbol(Biome biome) noexcept {
  // возвращает символ для отрисовки биома в консоли
  return biome_table()[static_cast<std::size_t>(biome)].symbol;
}

std::string_view BiomeUtils::name(Biome biome) noexcept {
  // возвращает строковое имя биома для отчётов и легенды
  return biome_table()[static_cast<std::size_t>(biome)].name;
}

bool BiomeUtils::is_water(Biome biome) noexcept {
  // сообщает, является ли биом водой
  return biome_table()[static_cast<std::size_t>(biome)].is_water;
}

Biome BiomeUtils::from_elevation(double elevation) noexcept {
  // отображает высоту в биом без учёта влажности
  // пустыня и лес различаются только расширенной версией
  if (elevation < k_threshold_deep_ocean) return Biome::Ocean;
  if (elevation < k_threshold_sea) return Biome::Sea;
  if (elevation < k_threshold_beach) return Biome::Beach;
  if (elevation < k_threshold_plains) return Biome::Plains;
  if (elevation < k_threshold_forest) return Biome::Forest;
  if (elevation < k_threshold_hills) return Biome::Hills;
  if (elevation < k_threshold_mountains) return Biome::Mountains;
  return Biome::Snow;
}

Biome BiomeUtils::from_elevation_and_moisture(double elevation,
                                              double moisture) noexcept {
  // отображает высоту и влажность в биом
  // на низких высотах различает пустыню и лес по влажности
  if (elevation < k_threshold_beach) {
    return from_elevation(elevation);
  }

  if (elevation < k_threshold_plains) {
    return (moisture < k_moisture_desert_max) ? Biome::Desert : Biome::Plains;
  }

  if (elevation < k_threshold_forest) {
    return (moisture < k_moisture_desert_max) ? Biome::Desert : Biome::Forest;
  }

  return from_elevation(elevation);
}